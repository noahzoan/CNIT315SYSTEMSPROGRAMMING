#include <gtk/gtk.h>
#include <curl/curl.h>
#include <json-c/json.h>

const gchar *CLIENT_ID = "de05a8cec902422ba7ea3a39192e720d";
const gchar *CLIENT_SECRET = "1a751014b2354c98a2878d6fde0ec65e";


// this function is for the sub options
// when user chooses the main options based on 4 different category
static void show_sub_options(GtkWidget *button, gpointer user_data) {
    GtkWindow *parent_window = GTK_WINDOW(gtk_widget_get_toplevel(button));
    const gchar *option_label = gtk_button_get_label(GTK_BUTTON(button));
    GtkWidget *dialog = gtk_dialog_new_with_buttons(option_label, parent_window, GTK_DIALOG_MODAL, ("OK"), GTK_RESPONSE_ACCEPT, NULL);

    gtk_window_set_default_size(GTK_WINDOW(dialog), 300, 180); // Set default size of the dialog window

    GtkWidget *content_area = gtk_dialog_get_content_area(GTK_DIALOG(dialog));


    const gchar *sub_options[] = {NULL, NULL, NULL, NULL, NULL};

    if (g_strcmp0(option_label, "Select an Emotion") == 0) {
        sub_options[0] = "Happy";
        sub_options[1] = "Sad";
        sub_options[2] = "Angry";
        sub_options[3] = "Surprised";
    } else if (g_strcmp0(option_label, "Select a Color") == 0) {
        sub_options[0] = "Red";
        sub_options[1] = "Blue";
        sub_options[2] = "Green";
        sub_options[3] = "Yellow";
    } else if (g_strcmp0(option_label, "Select an Activity") == 0) {
        sub_options[0] = "Running";
        sub_options[1] = "Swimming";
        sub_options[2] = "Cycling";
        sub_options[3] = "Reading";
    } else if (g_strcmp0(option_label, "Pick a Genre of Music") == 0) {
        sub_options[0] = "Rock";
        sub_options[1] = "Pop";
        sub_options[2] = "Classical";
        sub_options[3] = "Jazz";
    }

    for (int i = 0; sub_options[i] != NULL; i++) {
        GtkWidget *sub_option_button = gtk_button_new_with_label(sub_options[i]);
        gtk_container_add(GTK_CONTAINER(content_area), sub_option_button);
    }

    gtk_widget_show_all(dialog);
    gtk_dialog_run(GTK_DIALOG(dialog));
    gtk_widget_destroy(dialog);
}

static void on_activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "315 Project");
    gtk_window_set_default_size(GTK_WINDOW(window), 200, 100);

    GtkWidget *grid = gtk_grid_new();
    gtk_container_add(GTK_CONTAINER(window), grid);

    const gchar *options[] = {
        "Select an Emotion",
        "Select a Color",
        "Select an Activity",
        "Pick a Genre of Music",
        NULL};

    for (int i = 0; options[i] != NULL; i++) {
        GtkWidget *button = gtk_button_new_with_label(options[i]);
        gtk_grid_attach(GTK_GRID(grid), button, i % 2, i / 2, 1, 1);
        g_signal_connect(button, "clicked", G_CALLBACK(show_sub_options), NULL);
    }

    gtk_widget_show_all(window);
}

int main(int argc, char *argv[]) {
    GtkApplication *app = gtk_application_new("com.example.myapp", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);

    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    return status;
}
