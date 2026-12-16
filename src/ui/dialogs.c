/*
Copyright (c) 2026, lakinduaksh
        All rights reserved.

Redistribution and use in source and binary forms, with or without
modification, are permitted provided that the following conditions are met:

* Redistributions of source code must retain the above copyright notice, this
list of conditions and the following disclaimer.

* Redistributions in binary form must reproduce the above copyright notice,
        this list of conditions and the following disclaimer in the documentation
and/or other materials provided with the distribution.

THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
        IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE LIABLE
        FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
        CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

 */

#include <gtk/gtk.h>

static GtkWidget *info_dialog;
static GtkWidget *qr_dialog;

static gboolean on_dialog_close(GtkWindow *window, gpointer data) {
    GtkWidget **dialog_ptr = data;

    if (*dialog_ptr == GTK_WIDGET(window))
        *dialog_ptr = NULL;

    g_object_unref(window);

    return FALSE;
}

static void on_dialog_destroy(GtkWidget *dialog, gpointer data) {
    GtkWidget **dialog_ptr = data;

    if (*dialog_ptr == dialog)
        *dialog_ptr = NULL;
}

void close_dialogs(void) {
    if (info_dialog) {
        gtk_window_destroy(GTK_WINDOW(info_dialog));
        g_clear_object(&info_dialog);
    }

    if (qr_dialog) {
        gtk_window_destroy(GTK_WINDOW(qr_dialog));
        g_clear_object(&qr_dialog);
    }
}

static GtkWidget *create_dialog(
    GtkWidget **dialog_ptr,
    const char *resource,
    const char *object,
    GtkWindow *parent
) {
    // Prevent duplicate dialogs
    if (*dialog_ptr != NULL) {
        gtk_window_present(GTK_WINDOW(*dialog_ptr));
        return *dialog_ptr;
    }

    GtkBuilder *builder = gtk_builder_new();
    GError *error = NULL;

    // Load compiled UI resource
    if (!gtk_builder_add_from_resource(builder, resource, &error)) {
        g_warning("Failed to load UI resource '%s': %s",
                  resource, error->message);

        g_clear_error(&error);
        g_object_unref(builder);
        return NULL;
    }

    GtkWidget *dialog = GTK_WIDGET(
        gtk_builder_get_object(builder, object)
    );

    if (!dialog) {
        g_warning("UI object '%s' not found in '%s'",
                  object, resource);

        g_object_unref(builder);
        return NULL;
    }

    g_object_ref(dialog);
    *dialog_ptr = dialog;

    gtk_window_set_transient_for(GTK_WINDOW(dialog), parent);

    g_signal_connect(
        dialog,
        "close-request",
        G_CALLBACK(on_dialog_close),
        dialog_ptr
    );

    g_signal_connect(
        dialog,
        "destroy",
        G_CALLBACK(on_dialog_destroy),
        dialog_ptr
    );

    g_object_set_data_full(
        G_OBJECT(dialog),
        "builder",
        builder,
        g_object_unref
    );

    gtk_window_present(GTK_WINDOW(dialog));

    return dialog;
}

void show_info(GtkWidget *widget, gpointer root) {
    create_dialog(
        &info_dialog,
        "/org/gtk/wihotspot/about.ui",
        "dialog_about",
        GTK_WINDOW(root)
    );
}

void open_qr(GtkWidget *widget, gpointer root, const char *image_path) {
    GtkWidget *dialog = create_dialog(
        &qr_dialog,
        "/org/gtk/wihotspot/qr.ui",
        "dialog_qr",
        GTK_WINDOW(gtk_widget_get_root(widget))
    );

    if (dialog == NULL)
        return;

    GtkBuilder *builder = g_object_get_data(
        G_OBJECT(dialog),
        "builder"
    );

    GtkPicture *picture = GTK_PICTURE(
        gtk_builder_get_object(builder, "image_qr")
    );

    if (picture != NULL)
        gtk_picture_set_filename(picture, image_path);
}
