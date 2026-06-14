package it.unibo;

import javax.swing.SwingUtilities;

/**
 * Entry point for the Drone Remote Unit application.
 *
 * Creates the DRUController (Observable) and DRUView (Observer).
 * The view registers itself with the controller at construction time.
 */
public final class Main {

    private Main() { }

    public static void main(final String[] args) {
        SwingUtilities.invokeLater(() -> {
            final DRUController controller = new DRUController();
            final DRUView view = new DRUView(controller);
            view.setVisible(true);
        });
    }
}
