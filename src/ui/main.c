/*
Copyright (c) 2019, lakinduaksh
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

#include "ui.h"

/* ui.c owns the window for the lifetime of its GTK main loop. */
extern GObject *window;

static gboolean ui_started;

static void activate(GtkApplication *application, gpointer user_data) {
    (void)user_data;
    if (ui_started) {
        if (window != NULL)
            gtk_window_present(GTK_WINDOW(window));
        return;
    }

    ui_started = TRUE;
    int argc = 0;
    char **argv = NULL;
    initUi(argc, argv);
    g_application_quit(G_APPLICATION(application));
}

int main(int argc, char *argv[]) {
    GtkApplication *application;
    GError *error = NULL;
    int status;

    g_set_prgname("wihotspot");
    application = gtk_application_new("org.opensuse.wihotspot", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(application, "activate", G_CALLBACK(activate), NULL);

    if (!g_application_register(G_APPLICATION(application), NULL, &error)) {
        g_printerr("Could not register application: %s\n", error->message);
        g_clear_error(&error);
        g_object_unref(application);
        return 1;
    }

    status = g_application_run(G_APPLICATION(application), argc, argv);
    g_object_unref(application);
    return status;
}



