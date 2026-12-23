#include "tray.h"

static GtkWindow *main_window;
static gboolean running, pending, connected, confirming;

static GCallback retry_callback;
static gboolean status_failed;

#ifdef HAVE_APPINDICATOR
#include <libayatana-appindicator/app-indicator.h>
static AppIndicator *indicator;
static GtkWidget *open_item, *toggle, *quit_item;
static GtkButton *start_button, *stop_button;

static void connection_changed(AppIndicator *source, gboolean available, gpointer data) {
    connected = available;
    if (!available && !gtk_widget_get_visible(GTK_WIDGET(main_window)))
        gtk_window_present(main_window);
}

static void open_window(GtkMenuItem *item, gpointer data) {
    gtk_window_present(main_window);
    if (status_failed && retry_callback) retry_callback();
}

static void toggle_hotspot(GtkMenuItem *item, gpointer data) {
    GtkButton *button = running ? stop_button : start_button;
    if (!pending && !confirming && gtk_widget_is_sensitive(GTK_WIDGET(button)))
        gtk_button_clicked(button);
}

static GtkWidget *add_item(GtkWidget *menu, const char *label, GCallback callback) {
    GtkWidget *item = gtk_menu_item_new_with_label(label);
    gtk_menu_shell_append(GTK_MENU_SHELL(menu), item);
    g_signal_connect(item, "activate", callback, NULL);
    return item;
}
#endif

static void quit_window(GtkMenuItem *item, gpointer data) {
    if (confirming) return;
    if (running || pending) {
        confirming = TRUE;
        gtk_window_present(main_window);
        GtkWidget *dialog = gtk_message_dialog_new(main_window, GTK_DIALOG_MODAL,
            GTK_MESSAGE_WARNING, GTK_BUTTONS_NONE, "Quit Wi-Fi Hotspot?");
        gtk_message_dialog_format_secondary_text(GTK_MESSAGE_DIALOG(dialog),
            "Quitting closes the controls without sending a stop request. "
            "The hotspot may stay active.");
        gtk_dialog_add_buttons(GTK_DIALOG(dialog), "Cancel", GTK_RESPONSE_CANCEL,
                               "Quit", GTK_RESPONSE_ACCEPT, NULL);
        gtk_dialog_set_default_response(GTK_DIALOG(dialog), GTK_RESPONSE_CANCEL);
        int response = gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        confirming = FALSE;
        if (response != GTK_RESPONSE_ACCEPT) return;
    }
    if (gtk_main_level() > 0) gtk_main_quit();
}

static gboolean close_window(GtkWidget *widget, GdkEvent *event, gpointer data) {
    if (confirming) return TRUE;
    if (connected) gtk_widget_hide(widget);
    else gtk_window_iconify(GTK_WINDOW(widget));
    return TRUE;
}

static gboolean window_key(GtkWidget *widget, GdkEventKey *event, gpointer data) {
    if (event->keyval == GDK_KEY_F5 && status_failed && retry_callback) {
        retry_callback();
        return TRUE;
    }
    if ((event->state & GDK_CONTROL_MASK) && event->keyval == GDK_KEY_q) {
        quit_window(NULL, NULL);
        return TRUE;
    }
    return FALSE;
}

void tray_status_failed(void) { status_failed = TRUE; }
void tray_set_retry_callback(GCallback callback) { retry_callback = callback; }

void tray_update(gboolean active, gboolean busy) {
    status_failed = FALSE;
    running = active;
    pending = busy;
#ifdef HAVE_APPINDICATOR
    gtk_menu_item_set_label(GTK_MENU_ITEM(toggle), running ? "Stop Hotspot" : "Start Hotspot");
    gtk_widget_set_sensitive(toggle, !pending);
    app_indicator_set_icon_full(indicator, running ? "network-wireless-hotspot" : "network-wireless-off",
                               running ? "Hotspot active" : "Hotspot inactive");
#endif
}

void tray_init(GtkWindow *window, GtkButton *start, GtkButton *stop) {
    main_window = window;
    g_signal_connect(window, "delete-event", G_CALLBACK(close_window), NULL);
    g_signal_connect(window, "key-press-event", G_CALLBACK(window_key), NULL);
#ifdef HAVE_APPINDICATOR
    start_button = start;
    stop_button = stop;
    indicator = app_indicator_new("wihotspot", "wihotspot", APP_INDICATOR_CATEGORY_APPLICATION_STATUS);
    g_signal_connect(indicator, "connection-changed", G_CALLBACK(connection_changed), NULL);
    GtkWidget *menu = gtk_menu_new();
    open_item = add_item(menu, "Open", G_CALLBACK(open_window));
    toggle = add_item(menu, "Start Hotspot", G_CALLBACK(toggle_hotspot));
    quit_item = add_item(menu, "Quit", G_CALLBACK(quit_window));
    gtk_widget_show_all(menu);
    app_indicator_set_menu(indicator, GTK_MENU(menu));
    app_indicator_set_status(indicator, APP_INDICATOR_STATUS_ACTIVE);
#endif
    tray_update(FALSE, TRUE);
}