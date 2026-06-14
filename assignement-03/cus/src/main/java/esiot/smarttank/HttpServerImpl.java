package esiot.smarttank;

import java.io.File;
import java.io.FileInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.net.InetSocketAddress;
import java.util.Map;

import com.google.gson.Gson;
import com.sun.net.httpserver.HttpServer;

import esiot.smarttank.config.SystemConfiguration;
import esiot.smarttank.state.SystemState;
import esiot.smarttank.communication.HardwareCommandSender;

/**
 * Implements the HTTP server for the Dashboard (DBS) subsystem.
 * Provides REST APIs for data retrieval and system control.
 */
public final class HttpServerImpl {

    private static final int HTTP_OK = 200;
    private static final int HTTP_NOT_FOUND = 404;
    private static final int HTTP_METHOD_NOT_ALLOWED = 405;

    private final SystemState systemState;
    private final HardwareCommandSender commandSender;

    public HttpServerImpl(final SystemState state, final HardwareCommandSender sender) {
        this.systemState = state;
        this.commandSender = sender;
    }

    /**
     * Starts the HTTP server on the specified port.
     * Configures all REST API endpoints for dashboard communication.
     * 
     * @param port the HTTP server port
     * @throws IOException if server startup fails
     */
    public void startServer(final int port) throws IOException {
        final HttpServer server = HttpServer.create(new InetSocketAddress(port), 0);

        server.createContext("/", this::handleRootRequest);
        server.createContext(SystemConfiguration.HTTP_API_DATA, this::handleDataRequest);
        server.createContext(SystemConfiguration.HTTP_API_MODE, this::handleModeRequest);
        server.createContext(SystemConfiguration.HTTP_API_VALVE, this::handleValveRequest);

        server.start();
        System.out.println("HTTP: Server running on port " + port);
    }

    /**
     * Handles root path request - serves the dashboard HTML file.
     * 
     * @param exchange the HTTP exchange
     * @throws IOException if response write fails
     */
    private void handleRootRequest(final com.sun.net.httpserver.HttpExchange exchange) 
            throws IOException {
        if (!exchange.getRequestMethod().equalsIgnoreCase("GET")) {
            sendErrorResponse(exchange, HTTP_METHOD_NOT_ALLOWED, "Method not allowed");
            return;
        }

        final File dashboardFile = findDashboardFile();
        if (dashboardFile != null && dashboardFile.exists()) {
            serveDashboardFile(exchange, dashboardFile);
        } else {
            sendErrorResponse(exchange, HTTP_NOT_FOUND, 
                            "404 - Dashboard Not Found (Check 'dbs' folder)");
        }
        exchange.close();
    }

    /**
     * Locates the dashboard HTML file with fallback paths.
     * 
     * @return File object if found, null otherwise
     */
    private File findDashboardFile() {
        final String[] possiblePaths = {
            "../dbs/index.html",
            "dbs/index.html"
        };

        for (final String path : possiblePaths) {
            final File file = new File(path);
            if (file.exists()) {
                return file;
            }
        }
        return null;
    }

    /**
     * Serves the dashboard file content.
     * 
     * @param exchange the HTTP exchange
     * @param file the file to serve
     * @throws IOException if file read fails
     */
    private void serveDashboardFile(final com.sun.net.httpserver.HttpExchange exchange, 
                                    final File file) throws IOException {
        try (final InputStream is = new FileInputStream(file)) {
            final byte[] bytes = is.readAllBytes();
            exchange.sendResponseHeaders(HTTP_OK, bytes.length);
            exchange.getResponseBody().write(bytes);
        }
    }

    /**
     * Handles /api/data endpoint - returns system state as JSON.
     * Dashboard uses this to display current water level, valve opening, and mode.
     * 
     * @param exchange the HTTP exchange
     * @throws IOException if response write fails
     */
    private void handleDataRequest(final com.sun.net.httpserver.HttpExchange exchange) 
            throws IOException {
        if (!exchange.getRequestMethod().equalsIgnoreCase("GET")) {
            sendErrorResponse(exchange, HTTP_METHOD_NOT_ALLOWED, "Only GET allowed");
            exchange.close();
            return;
        }

        final Map<String, Object> response = java.util.Map.of(
            "mode", systemState.getOperatingMode(),
            "waterLevel", systemState.getWaterLevel(),
            "valveOpening", systemState.getValveOpening()
        );

        final String json = new Gson().toJson(response);
        exchange.getResponseHeaders().add("Content-Type", "application/json");
        exchange.sendResponseHeaders(HTTP_OK, json.length());
        exchange.getResponseBody().write(json.getBytes());
        exchange.close();
    }

    /**
     * Handles /api/mode endpoint - toggles system mode (AUTOMATIC <-> MANUAL).
     * 
     * @param exchange the HTTP exchange
     * @throws IOException if response write fails
     */
    private void handleModeRequest(final com.sun.net.httpserver.HttpExchange exchange) 
            throws IOException {
        if (!exchange.getRequestMethod().equalsIgnoreCase("POST")) {
            sendErrorResponse(exchange, HTTP_METHOD_NOT_ALLOWED, "Only POST allowed");
            exchange.close();
            return;
        }

        final String currentMode = systemState.getOperatingMode();
        final String newMode = SystemConfiguration.STATE_AUTOMATIC.equals(currentMode)
            ? SystemConfiguration.STATE_MANUAL
            : SystemConfiguration.STATE_AUTOMATIC;

        systemState.setOperatingMode(newMode);
        commandSender.sendModeCommand(newMode);
        System.out.println("HTTP: Mode changed to " + newMode);

        exchange.sendResponseHeaders(HTTP_OK, 0);
        exchange.close();
    }

    /**
     * Handles /api/valve endpoint - sets valve opening in MANUAL mode.
     * Validates that system is in MANUAL mode before accepting commands.
     * 
     * @param exchange the HTTP exchange
     * @throws IOException if request/response fails
     */
    private void handleValveRequest(final com.sun.net.httpserver.HttpExchange exchange) 
            throws IOException {
        if (!exchange.getRequestMethod().equalsIgnoreCase("POST")) {
            sendErrorResponse(exchange, HTTP_METHOD_NOT_ALLOWED, "Only POST allowed");
            exchange.close();
            return;
        }

        if (!SystemConfiguration.STATE_MANUAL.equals(systemState.getOperatingMode())) {
            sendErrorResponse(exchange, 400, "Valve control only available in MANUAL mode");
            exchange.close();
            return;
        }

        try (final InputStreamReader reader = new InputStreamReader(exchange.getRequestBody())) {
            final Map<String, Object> payload = new Gson().fromJson(reader, Map.class);
            if (payload != null && payload.containsKey("valve")) {
                final Object valveValue = payload.get("valve");
                if (valveValue instanceof Number) {
                    final int percentage = ((Number) valveValue).intValue();
                    systemState.setValveOpening(percentage);
                    commandSender.sendValveCommand(percentage);
                    System.out.println("HTTP: Valve set to " + percentage + "%");
                }
            }
        }

        exchange.sendResponseHeaders(HTTP_OK, 0);
        exchange.close();
    }

    /**
     * Sends an error response with the specified status and message.
     * 
     * @param exchange the HTTP exchange
     * @param statusCode the HTTP status code
     * @param message the error message
     * @throws IOException if response write fails
     */
    private void sendErrorResponse(final com.sun.net.httpserver.HttpExchange exchange,
                                   final int statusCode, final String message) 
            throws IOException {
        exchange.sendResponseHeaders(statusCode, message.length());
        exchange.getResponseBody().write(message.getBytes());
    }
}
