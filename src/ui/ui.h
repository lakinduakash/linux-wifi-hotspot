//
// Created by lakinduakash on 13/04/19.
//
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

#ifndef WIHOTSPOT_UI_H
#define WIHOTSPOT_UI_H

#include <gtk/gtk.h>

#include "read_config.h"

typedef struct {
    GtkEntry *ssid;
    GtkEntry *pass;
} WIData;

#define CONNECT_SIGNAL(widget, signal, callback) \
    g_signal_connect(widget, signal, G_CALLBACK(callback), NULL);

#define CONNECT_TOGGLED(widget, data) \
    g_signal_connect(widget, "toggled", G_CALLBACK(on_toggle_changed), data);

#define CONNECT_BUTTON_CLICKED(widget) \
    g_signal_connect(button_##widget, "clicked", \
                    G_CALLBACK(on_##widget##_clicked), NULL);

#define CONNECT_ENTRY_CHANGED(name) \
    g_signal_connect(entry_##name, "changed", \
                     G_CALLBACK(entry_##name##_warn), NULL);

static gboolean on_main_window_close(GtkWidget *widget, gpointer data);

int initUi(GtkApplication *app);

void init_ui_from_config();

static void* run_create_hp_shell(void *cmd);

void init_interface_list();

void select_default_interfaces();

void* init_running_info(void *);

static gboolean update_progress_in_timeout (gpointer pbar);

void lock_all_views(gboolean set_lock);

void lock_running_views(gboolean set_lock);

static guint start_pb_pulse();

static void on_create_hp_clicked(GtkWidget *widget,gpointer data);

static void *stopHp(void *);

static int init_config_val_input(ConfigValues* cv);

static gboolean validator(ConfigValues *cv);

static void set_error_text(const char * text);

static void show_shell_error(const char *fallback);

/* Appends a line to the log view. Marshals onto the main loop internally, so
   it is safe to call from the worker thread that reads create_ap's output. */
void append_log_line(const char *line);

/* Main loop only. */
void clear_log(void);

static void expand_log(void);

gchar* get_accepted_macs();

gboolean is_toggle_active(GtkCheckButton *widget);

gboolean is_widget_active(GtkWidget *widget);

static void assign_gtk_widgets(void);

static void connect_callbacks(void);

static void set_connected_devices_label(); // new

static void on_toggle_changed(GtkWidget *widget, gpointer data);

static void on_refresh_clicked(GtkWidget *widget, gpointer data);

static void on_cb_open_toggle(GtkWidget *widget, gpointer data);

static void on_cb_random_mac_toggle(GtkWidget *widget, gpointer data);

static void clear_connected_devices_list();

#endif //WIHOTSPOT_UI_H
