package it.unibo;

import javax.swing.*;
import java.awt.*;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import jssc.SerialPortList;

/**
 * View for the Drone Remote Unit.
 *
 * Implements DRUObserver: registered with DRUController at construction time.
 * All observer callbacks run on the Swing EDT (guaranteed by DRUController).
 * Never accesses the serial port directly — only calls controller methods.
 */
public class DRUView extends JFrame implements DRUObserver {

    private static final long serialVersionUID = 1L;

    private final DRUController controller;

    // Connection bar — non-final: assigned in helper methods
    private JComboBox<String> portCombo;
    private JButton           btnConnect;
    private JButton           btnDisconnect;

    // Telemetry
    private JLabel lblState;
    private JLabel lblDist;
    private JLabel lblTemp;
    private JLabel lblMotion;
    private JLabel lblAlarm;

    // Commands
    private JButton btnTakeoff;
    private JButton btnLand;

    /**
     * Builds the UI and registers itself as observer.
     * @param controller the DRUController to interact with
     */
    public DRUView(final DRUController controller) {
        this.controller = controller;
        controller.addObserver(this);
        buildUI();

        // Chiude la porta seriale correttamente quando la finestra viene chiusa
        addWindowListener(new WindowAdapter() {
            @Override
            public void windowClosing(final WindowEvent e) {
                controller.disconnect();
            }
        });
    }

    // ----------------------------------------------------------------
    //  UI construction
    // ----------------------------------------------------------------

    private void buildUI() {
        setTitle("Drone Remote Unit (DRU)");
        setSize(420, 380);
        setDefaultCloseOperation(EXIT_ON_CLOSE);
        setLayout(new BorderLayout(8, 8));
        ((JComponent) getContentPane()).setBorder(
                BorderFactory.createEmptyBorder(8, 8, 8, 8));

        add(buildConnectionPanel(), BorderLayout.NORTH);
        add(buildTelemetryPanel(),  BorderLayout.CENTER);
        add(buildCommandPanel(),    BorderLayout.SOUTH);
    }

    private JPanel buildConnectionPanel() {
        final JPanel p = new JPanel(new FlowLayout(FlowLayout.LEFT, 6, 4));
        p.setBorder(BorderFactory.createTitledBorder("Serial Connection"));

        portCombo     = new JComboBox<>(SerialPortList.getPortNames());
        btnConnect    = new JButton("Connect");
        btnDisconnect = new JButton("Disconnect");
        btnDisconnect.setEnabled(false);

        // Bottone refresh lista porte
        final JButton btnRefresh = new JButton("↻");
        btnRefresh.setToolTipText("Refresh port list");
        btnRefresh.addActionListener(e -> {
            portCombo.removeAllItems();
            for (final String port : SerialPortList.getPortNames()) {
                portCombo.addItem(port);
            }
        });

        p.add(new JLabel("Port:"));
        p.add(portCombo);
        p.add(btnRefresh);
        p.add(btnConnect);
        p.add(btnDisconnect);

        btnConnect.addActionListener(e -> {
            final String port = (String) portCombo.getSelectedItem();
            if (port != null) {
                controller.connect(port);
            } else {
                JOptionPane.showMessageDialog(this, "No port selected.");
            }
        });
        btnDisconnect.addActionListener(e -> controller.disconnect());

        return p;
    }

    private JPanel buildTelemetryPanel() {
        final JPanel p = new JPanel(new GridLayout(5, 1, 4, 4));
        p.setBorder(BorderFactory.createTitledBorder("Telemetry"));

        lblState  = new JLabel("State:        ---");
        lblDist   = new JLabel("Distance:     ---");
        lblTemp   = new JLabel("Temperature:  ---");
        lblMotion = new JLabel("Motion:       ---");
        lblAlarm  = new JLabel("Alarm:        OFF");
        lblAlarm.setForeground(new Color(0, 140, 0));

        p.add(lblState);
        p.add(lblDist);
        p.add(lblTemp);
        p.add(lblMotion);
        p.add(lblAlarm);

        return p;
    }

    private JPanel buildCommandPanel() {
        final JPanel p = new JPanel(new FlowLayout(FlowLayout.CENTER, 20, 6));
        p.setBorder(BorderFactory.createTitledBorder("Drone Commands"));

        btnTakeoff = new JButton("Take Off");
        btnLand    = new JButton("Land");
        btnTakeoff.setEnabled(false);
        btnLand.setEnabled(false);

        p.add(btnTakeoff);
        p.add(btnLand);

        btnTakeoff.addActionListener(e -> controller.sendTakeoff());
        btnLand.addActionListener(e -> controller.sendLand());

        return p;
    }

    // ----------------------------------------------------------------
    //  DRUObserver implementation
    // ----------------------------------------------------------------

    @Override
    public void onStateChanged(final String state) {
        lblState.setText("State:        " + state);
    }

    @Override
    public void onDistanceUpdated(final String dist) {
        lblDist.setText("Distance:     " + dist + " cm");
    }

    @Override
    public void onTemperatureUpdated(final String temp) {
        lblTemp.setText("Temperature:  " + temp + " °C");
    }

    @Override
    public void onMotionUpdated(final String motion) {
        lblMotion.setText("Motion:       " + motion);
    }

    @Override
    public void onAlarmChanged(final boolean active) {
        lblAlarm.setText("Alarm:        " + (active ? "ON" : "OFF"));
        lblAlarm.setForeground(active ? Color.RED : new Color(0, 140, 0));
    }

    @Override
    public void onConnectionChanged(final boolean connected) {
        portCombo.setEnabled(!connected);
        btnConnect.setEnabled(!connected);
        btnDisconnect.setEnabled(connected);
        btnTakeoff.setEnabled(connected);
        btnLand.setEnabled(connected);

        if (!connected) {
            lblState.setText("State:        DISCONNECTED");
            onAlarmChanged(false);
            lblDist.setText("Distance:     ---");
            lblTemp.setText("Temperature:  ---");
            lblMotion.setText("Motion:       ---");
        }
    }

    @Override
    public void onError(final String message) {
        JOptionPane.showMessageDialog(this, message, "Error", JOptionPane.ERROR_MESSAGE);
    }
}