#pragma once
#include <gtk/gtk.h>

void tray_init(GtkWindow *window, GtkButton *start, GtkButton *stop);
void tray_update(gboolean active, gboolean busy);
void tray_status_failed(void);
void tray_set_retry_callback(GCallback callback);
