#include "../src/ui/tray.c"

static int starts, stops, retries;
static void start_clicked(void) { starts++; }
static void stop_clicked(void) { stops++; }
static void retry_status(void) { retries++; }
static gboolean respond_dialog(gpointer response) {
    GList *windows = gtk_window_list_toplevels();
    for (GList *l = windows; l; l = l->next)
        if (GTK_IS_DIALOG(l->data)) gtk_dialog_response(l->data, GPOINTER_TO_INT(response));
    g_list_free(windows);
    return G_SOURCE_REMOVE;
}
static gboolean cancel_dialog(gpointer unused) { return respond_dialog(GINT_TO_POINTER(GTK_RESPONSE_CANCEL)); }
static gboolean accept_dialog(gpointer unused) { return respond_dialog(GINT_TO_POINTER(GTK_RESPONSE_ACCEPT)); }

static gboolean confirm_quit(gpointer unused) {
    g_idle_add(accept_dialog, NULL);
    gtk_menu_item_activate(GTK_MENU_ITEM(quit_item));
    return G_SOURCE_REMOVE;
}

int main(int argc, char **argv) {
    gtk_init(&argc, &argv);
    GtkWidget *w = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    GtkButton *start = GTK_BUTTON(gtk_button_new());
    GtkButton *stop = GTK_BUTTON(gtk_button_new());
    g_signal_connect(start, "clicked", G_CALLBACK(start_clicked), NULL);
    g_signal_connect(stop, "clicked", G_CALLBACK(stop_clicked), NULL);
    gtk_widget_show(w);
    tray_init(GTK_WINDOW(w), start, stop);
    g_assert_true(close_window(w, NULL, NULL));
    g_assert_true(gtk_widget_get_visible(w));
    connection_changed(indicator, TRUE, NULL);
    g_assert_true(close_window(w, NULL, NULL));
    g_assert_false(gtk_widget_get_visible(w));
    gtk_menu_item_activate(GTK_MENU_ITEM(open_item));
    g_assert_true(gtk_widget_get_visible(w));
    tray_update(FALSE, FALSE);
    g_assert_cmpstr(gtk_menu_item_get_label(GTK_MENU_ITEM(toggle)), ==, "Start Hotspot");
    gtk_menu_item_activate(GTK_MENU_ITEM(toggle));
    g_assert_cmpint(starts, ==, 1);
    tray_update(FALSE, TRUE);
    gtk_menu_item_activate(GTK_MENU_ITEM(toggle));
    g_assert_cmpint(starts, ==, 1);
    tray_update(TRUE, FALSE);
    g_assert_cmpstr(gtk_menu_item_get_label(GTK_MENU_ITEM(toggle)), ==, "Stop Hotspot");
    gtk_menu_item_activate(GTK_MENU_ITEM(toggle));
    g_assert_cmpint(stops, ==, 1);
    g_idle_add(cancel_dialog, NULL);
    gtk_menu_item_activate(GTK_MENU_ITEM(quit_item));
    g_assert_true(gtk_widget_get_visible(w));
    g_assert_cmpint(stops, ==, 1);
    tray_set_retry_callback(G_CALLBACK(retry_status));
    tray_status_failed();
    gtk_menu_item_activate(GTK_MENU_ITEM(open_item));
    g_assert_cmpint(retries, ==, 1);
    g_assert_true(gtk_widget_get_visible(w));
    tray_update(TRUE, FALSE);
    connection_changed(indicator, TRUE, NULL);
    close_window(w, NULL, NULL);
    g_assert_false(gtk_widget_get_visible(w));
    connection_changed(indicator, FALSE, NULL);
    g_assert_true(gtk_widget_get_visible(w));
    g_idle_add(confirm_quit, NULL);
    gtk_main();
    g_assert_cmpint(stops, ==, 1);
    g_print("tray lifecycle and confirmed Quit passed\n");
}
