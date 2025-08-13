#include <gtk/gtk.h>
#include <curl/curl.h>
#include <json-c/json.h>
#include <libsoup/soup.h>

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp);
static void server_callback(SoupServer *server, SoupMessage *msg, const char *path, GHashTable *query, SoupClientContext *client, gpointer user_data);
gchar *get_user_id(const gchar *access_token);
gchar *get_playlist_url(const gchar *access_token, const gchar *playlist_id);
gchar *authenticate(const gchar *client_id, const gchar *client_secret, const gchar *auth_code, const gchar *redirect_uri);
gchar *build_auth_url(const gchar *client_id, const gchar *redirect_uri);
void create_playlist_and_display_link(const gchar *access_token, const gchar *user_id, const gchar *playlist_name, const gchar *playlist_description);
GList *search_tracks(const gchar *access_token, const gchar *query);
gchar *create_playlist(const gchar *access_token, const gchar *user_id, const gchar *playlist_name);
static void show_sub_options(GtkWidget *button, gpointer user_data);
static void on_activate(GtkApplication *app, gpointer user_data);
void add_tracks_to_playlist(const gchar *access_token, const gchar *playlist_id, GList *track_ids);
static void on_sub_option_clicked(GtkWidget *button, gpointer user_data);
static void on_callback_request(SoupServer *server, SoupMessage *msg, const char *path, GHashTable *query, SoupClientContext *client, gpointer user_data);

const gchar *client_id = "e02ab4903b964017b6f778038323596b";
const gchar *client_secret = "fe8603df362d408fa4789f1dc6d81d5d";


size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    GString *response = (GString *)userp;

    response->str = g_realloc(response->str, response->len + realsize + 1);
    memcpy(&(response->str[response->len]), contents, realsize);
    response->len += realsize;
    response->str[response->len] = 0;

    return realsize;
}

static void server_callback(SoupServer *server, SoupMessage *msg, const char *path, GHashTable *query, SoupClientContext *client, gpointer user_data) {
    if (g_strcmp0(path, "/callback") == 0) {
        const gchar *auth_code = g_hash_table_lookup(query, "code");

        if (auth_code) {
            g_print("Authorization code: %s\n", auth_code);
            GMainLoop *loop = (GMainLoop *)user_data;
            g_main_loop_quit(loop);
        }
    }

    soup_message_set_status(msg, SOUP_STATUS_OK);
}

gchar *get_user_id(const gchar *access_token) {
    CURL *curl = curl_easy_init();
    GString response = {NULL, 0};

    gchar *auth_header = g_strdup_printf("Authorization: Bearer %s", access_token);
    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, auth_header);

    curl_easy_setopt(curl, CURLOPT_URL, "https://api.spotify.com/v1/me");
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    g_free(auth_header);

    json_object *json_obj = json_tokener_parse(response.str);
    json_object *id_obj = NULL;
    gchar *user_id = NULL;

    if (json_object_object_get_ex(json_obj, "id", &id_obj)) {
        user_id = g_strdup(json_object_get_string(id_obj));
    }

    json_object_put(json_obj);
    g_free(response.str);

    return user_id;
}

gchar *get_playlist_url(const gchar *access_token, const gchar *playlist_id) {
    CURL *curl = curl_easy_init();
    GString response = {NULL, 0};

    gchar *auth_header = g_strdup_printf("Authorization: Bearer %s", access_token);
    gchar *url = g_strdup_printf("https://api.spotify.com/v1/playlists/%s", playlist_id);

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, auth_header);

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    g_free(auth_header);
    g_free(url);

    json_object *json_obj = json_tokener_parse(response.str);
    json_object *external_urls_obj = NULL;
    json_object *spotify_url_obj = NULL;
    gchar *playlist_url = NULL;

    if (json_object_object_get_ex(json_obj, "external_urls", &external_urls_obj) &&
        json_object_object_get_ex(external_urls_obj, "spotify", &spotify_url_obj)) {
        playlist_url = g_strdup(json_object_get_string(spotify_url_obj));
    }

    json_object_put(json_obj);
    g_free(response.str);

    return playlist_url;
}

gchar *authenticate(const gchar *client_id, const gchar *client_secret, const gchar *auth_code, const gchar *redirect_uri) {
    CURL *curl = curl_easy_init();
    GString response = {NULL, 0};

    gchar *auth_header = g_strdup_printf("Basic %s", g_base64_encode((guchar *)g_strdup_printf("%s:%s", client_id, client_secret), strlen(client_id) + strlen(client_secret) + 1));

    gchar *post_fields = g_strdup_printf("grant_type=authorization_code&code=%s&redirect_uri=%s", auth_code, redirect_uri);

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, auth_header);

    curl_easy_setopt(curl, CURLOPT_URL, "https://accounts.spotify.com/api/token");
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_fields);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    g_free(auth_header);
    g_free(post_fields);

    json_object *json_obj = json_tokener_parse(response.str);
    json_object *access_token_obj = NULL;

    if (json_object_object_get_ex(json_obj, "access_token", &access_token_obj)) {
        gchar *access_token = g_strdup(json_object_get_string(access_token_obj));
        json_object_put(json_obj);
        g_free(response.str);
        return access_token;
    }

    json_object_put(json_obj);
    g_free(response.str);

    return NULL;
}

gchar *build_auth_url(const gchar *client_id, const gchar *redirect_uri) {
    gchar *encoded_redirect_uri = g_uri_escape_string(redirect_uri, NULL, TRUE);
    gchar *auth_url = g_strdup_printf("https://accounts.spotify.com/authorize?client_id=%s&response_type=code&redirect_uri=%s&scope=playlist-modify-public playlist-modify-private", client_id, encoded_redirect_uri);
    g_free(encoded_redirect_uri);
    return auth_url;
}

void create_playlist_and_display_link(const gchar *access_token, const gchar *user_id, const gchar *playlist_name, const gchar *playlist_description) {
    CURL *curl = curl_easy_init();
    GString response = {NULL, 0};

    gchar *auth_header = g_strdup_printf("Authorization: Bearer %s", access_token);
    gchar *content_type_header = "Content-Type: application/json";

    gchar *url = g_strdup_printf("https://api.spotify.com/v1/users/%s/playlists", user_id);

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, auth_header);
    headers = curl_slist_append(headers, content_type_header);

    json_object *json_obj = json_object_new_object();
    json_object_object_add(json_obj, "name", json_object_new_string(playlist_name));
    json_object_object_add(json_obj, "description", json_object_new_string(playlist_description));
    json_object_object_add(json_obj, "public", json_object_new_boolean(TRUE));
    gchar *json_str = g_strdup(json_object_to_json_string(json_obj));

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, json_str);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    g_free(auth_header);
    g_free(url);
    g_free(json_str);
    json_object_put(json_obj);

    json_obj = json_tokener_parse(response.str);
    json_object *external_urls = NULL;
    json_object *spotify_url = NULL;

    if (json_object_object_get_ex(json_obj, "external_urls", &external_urls)) {
        if (json_object_object_get_ex(external_urls, "spotify", &spotify_url)) {
            printf("Playlist created successfully! Here is the link: %s\n", json_object_get_string(spotify_url));
        } else {
            printf("Error retrieving the playlist link.\n");
        }
    } else {
        printf("Error creating the playlist.\n");
    }

    json_object_put(json_obj);
    g_free(response.str);
}

GList *search_tracks(const gchar *access_token, const gchar *query) {
    CURL *curl = curl_easy_init();
    GString response = {NULL, 0};

    gchar *url_encoded_query = curl_easy_escape(curl, query, 0);
    gchar *url = g_strdup_printf("https://api.spotify.com/v1/search?q=%s&type=track&limit=10", url_encoded_query);

    gchar *auth_header = g_strdup_printf("Authorization: Bearer %s", access_token);

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, auth_header);

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    g_free(auth_header);
    g_free(url);
    curl_free(url_encoded_query);

    json_object *json_obj = json_tokener_parse(response.str);
    json_object *tracks_obj = NULL;
    json_object *items_array = NULL;

    GList *track_ids = NULL;

    if (json_object_object_get_ex(json_obj, "tracks", &tracks_obj) &&
        json_object_object_get_ex(tracks_obj, "items", &items_array)) {
        int array_len = json_object_array_length(items_array);

        for (int i = 0; i < array_len; i++) {
            json_object *item_obj = json_object_array_get_idx(items_array, i);
            json_object *id_obj = NULL;

            if (json_object_object_get_ex(item_obj, "id", &id_obj)) {
                gchar *track_id = g_strdup(json_object_get_string(id_obj));
                track_ids = g_list_append(track_ids, track_id);
            }
        }
    }

    json_object_put(json_obj);
    g_free(response.str);

    return track_ids;
}

gchar *create_playlist(const gchar *access_token, const gchar *user_id, const gchar *playlist_name) {
    gchar *playlist_url = NULL; // Initialize playlist URL to NULL

    gchar *url = g_strdup_printf("https://api.spotify.com/v1/users/%s/playlists", user_id);

    CURL *curl = curl_easy_init();
    GString response = {NULL, 0};

    gchar *auth_header = g_strdup_printf("Authorization: Bearer %s", access_token);
    gchar *content_type_header = "Content-Type: application/json";

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, auth_header);
    headers = curl_slist_append(headers, content_type_header);

    json_object *request_body = json_object_new_object();
    json_object_object_add(request_body, "name", json_object_new_string(playlist_name));

    gchar *request_body_str = (gchar *)json_object_to_json_string(request_body);

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request_body_str);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    json_object_put(request_body);
    g_free(auth_header);
    g_free(url);

    json_object *json_obj = json_tokener_parse(response.str);
    json_object *id_obj = NULL;

    if (json_object_object_get_ex(json_obj, "id", &id_obj)) {
        gchar *playlist_id = g_strdup(json_object_get_string(id_obj));
        g_free(response.str);

        // Use playlist_id to create the playlist URL
        playlist_url = g_strdup_printf("https://open.spotify.com/user/%s/playlist/%s", user_id, playlist_id);
        g_free(playlist_id);
    } else {
        g_free(response.str);
    }

    // Return the playlist URL
    return playlist_url;
}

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
    } else if (g_strcmp0(option_label, "Select a Genre of Music") == 0) {
        sub_options[0] = "Rock";
        sub_options[1] = "Pop";
        sub_options[2] = "Classical";
        sub_options[3] = "Jazz";
    }

    for (int i = 0; sub_options[i] != NULL; i++) {
        GtkWidget *sub_option_button = gtk_button_new_with_label(sub_options[i]);
        gtk_container_add(GTK_CONTAINER(content_area), sub_option_button);
        // Connect the button to the on_sub_option_clicked callback function
        g_signal_connect(sub_option_button, "clicked", G_CALLBACK(on_sub_option_clicked), NULL);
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
        "Select a Genre of Music",
        NULL};

    for (int i = 0; options[i] != NULL; i++) {
        GtkWidget *button = gtk_button_new_with_label(options[i]);
        gtk_grid_attach(GTK_GRID(grid), button, i % 2, i / 2, 1, 1);
        g_signal_connect(button, "clicked", G_CALLBACK(show_sub_options), NULL);
    }

    gtk_widget_show_all(window);
}

void add_tracks_to_playlist(const gchar *access_token, const gchar *playlist_id, GList *track_ids) {
    gchar *url = g_strdup_printf("https://api.spotify.com/v1/playlists/%s/tracks", playlist_id);

    CURL *curl = curl_easy_init();
    GString response = {NULL, 0};

    gchar *auth_header = g_strdup_printf("Authorization: Bearer %s", access_token);
    gchar *content_type_header = "Content-Type: application/json";

    struct curl_slist *headers = NULL;
    headers = curl_slist_append(headers, auth_header);
    headers = curl_slist_append(headers, content_type_header);

    json_object *request_body = json_object_new_object();
    json_object *uris_array = json_object_new_array();

    GList *current = track_ids;
    while (current != NULL) {
        gchar *track_uri = g_strdup_printf("spotify:track:%s", (gchar *)current->data);
        json_object_array_add(uris_array, json_object_new_string(track_uri));
        g_free(track_uri);
        current = current->next;
    }

    json_object_object_add(request_body, "uris", uris_array);

    gchar *request_body_str = (gchar *)json_object_to_json_string(request_body);

    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_POST, 1);
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, request_body_str);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

    curl_easy_perform(curl);
    curl_easy_cleanup(curl);
    curl_slist_free_all(headers);
    json_object_put(request_body);
    g_free(auth_header);
    g_free(url);
    g_free(response.str);
}

static void on_sub_option_clicked(GtkWidget *button, gpointer user_data) {
    const gchar *sub_option_label = gtk_button_get_label(GTK_BUTTON(button));
    gchar *playlist_name = g_strdup_printf("315 Project - %s", sub_option_label);

    const gchar *redirect_uri = "http://localhost:8080/callback";

    gchar *auth_url = build_auth_url(client_id, redirect_uri);
    printf("Please open the following URL in your browser and authorize the app:\n%s\n", auth_url);
    printf("After authorizing, paste the code you received here and press Enter:\n");
    gchar auth_code[256];
    scanf("%s", auth_code);
    g_free(auth_url);
    gchar *access_token = authenticate(client_id, client_secret, auth_code, redirect_uri);
    

    
    gchar *user_id = get_user_id(access_token);
    gchar *playlist_url = create_playlist(access_token, user_id, playlist_name);

    if (playlist_url) {
        gchar *message = g_strdup_printf("Playlist URL: %s", playlist_url);
        GtkWidget *parent_window = gtk_widget_get_toplevel(button);
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window), GTK_DIALOG_MODAL, GTK_MESSAGE_INFO, GTK_BUTTONS_OK, "%s", message);
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
        g_free(message);
        g_free(playlist_url);
    } else {
        GtkWidget *parent_window = gtk_widget_get_toplevel(button);
        GtkWidget *dialog = gtk_message_dialog_new(GTK_WINDOW(parent_window), GTK_DIALOG_MODAL, GTK_MESSAGE_ERROR, GTK_BUTTONS_OK, "Failed to create the playlist.");
        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);
    }

    g_free(playlist_name);
    g_free(user_id);
    g_free(access_token);
}

static void on_callback_request(SoupServer *server, SoupMessage *msg, const char *path, GHashTable *query, SoupClientContext *client, gpointer user_data) {
    if (g_strcmp0(path, "/callback") == 0 && msg->method == SOUP_METHOD_GET) {
        const gchar *code = g_hash_table_lookup(query, "code");
        if (code != NULL) {
            printf("Received authorization code: %s\n", code);
            // Save the authorization code to a variable accessible in your main function

            // Send a response to the browser
            gchar *response_body = g_strdup_printf("<html><body><h1>Authorization successful</h1><p>You may close this window.</p></body></html>");
            soup_message_set_response(msg, "text/html", SOUP_MEMORY_COPY, response_body, strlen(response_body));
            soup_message_set_status(msg, SOUP_STATUS_OK);
            g_free(response_body);
        } else {
            printf("Error: Authorization code not received.\n");
            soup_message_set_status(msg, SOUP_STATUS_BAD_REQUEST);
        }
    } else {
        soup_message_set_status(msg, SOUP_STATUS_NOT_FOUND);
    }
}


int main(int argc, char *argv[]) {

    const gchar *server_address = "localhost";
    guint16 server_port = 8080;
    SoupServer *server = soup_server_new(SOUP_SERVER_SERVER_HEADER, "Spotify App Callback Server", NULL);
    soup_server_add_handler(server, "/callback", on_callback_request, NULL, NULL);
    soup_server_listen_local(server, server_port, 0, NULL);
    printf("Callback server listening on http://%s:%d\n", server_address, server_port);

    // Replace these with your own client ID and secret
    const gchar *client_id = "e02ab4903b964017b6f778038323596b";
    const gchar *client_secret = "fe8603df362d408fa4789f1dc6d81d5d";
    const gchar *redirect_uri = "http://localhost:8080/callback";

    // Replace these with your own user ID, playlist name, and description
    const gchar *user_id = "zamir.murat";
    const gchar *playlist_name = "315_project";
    const gchar *playlist_description = "user select an option from the menu. Then the app creates a Spotify playlist.";

    gchar *auth_url = build_auth_url(client_id, redirect_uri);
    printf("Please open the following URL in your browser and authorize the app:\n%s\n", auth_url);
    printf("After authorizing, paste the code you received here and press Enter:\n");
    gchar auth_code[256];
    scanf("%s", auth_code);

    g_free(auth_url);

    g_signal_connect(server, "request-started", G_CALLBACK(on_callback_request), NULL);


    gchar *access_token = authenticate(client_id, client_secret, auth_code, redirect_uri);

    if (access_token) {
        printf("Authentication successful!\n");
        create_playlist_and_display_link(access_token, user_id, playlist_name, playlist_description);
        g_free(access_token);
    } else {
        printf("Authentication failed!\n");
    }

    return 0;
}
