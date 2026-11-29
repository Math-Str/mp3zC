
#include <gtk/gtk.h>
#include <gst/gst.h>
#include <string.h>
#include <stdlib.h>

static GtkWidget *janela;
static GtkWidget *hNome;
static GstElement *player;

static char *arquivo = NULL;

// Atualiza o nome da música
static void atualizar_nome(void)
{
    if (arquivo) {
        char *nome = g_path_get_basename(arquivo);
        gtk_label_set_text(GTK_LABEL(hNome), nome);
        g_free(nome);
    } else {
        gtk_label_set_text(GTK_LABEL(hNome), "Nenhuma música.");
    }
}

// Reproduzir
static void tocar(GtkWidget *widget, gpointer data)
{
    if (arquivo)
        gst_element_set_state(player, GST_STATE_PLAYING);
}

// Pausar
static void pausar(GtkWidget *widget, gpointer data)
{
    gst_element_set_state(player, GST_STATE_PAUSED);
}

// Parar
static void parar(GtkWidget *widget, gpointer data)
{
    gst_element_set_state(player, GST_STATE_NULL);
}

// Abrir arquivo MP3
static void abrir(GtkWidget *widget, gpointer data)
{
    GtkWidget *dialog;
    GtkFileFilter *filtro;

    dialog = gtk_file_chooser_dialog_new(
        "Abrir música",
        GTK_WINDOW(janela),
        GTK_FILE_CHOOSER_ACTION_OPEN,
        "_Cancelar", GTK_RESPONSE_CANCEL,
        "_Abrir", GTK_RESPONSE_ACCEPT,
        NULL
    );

    filtro = gtk_file_filter_new();
    gtk_file_filter_set_name(filtro, "Arquivos MP3");
    gtk_file_filter_add_pattern(filtro, "*.mp3");
    gtk_file_filter_add_pattern(filtro, "*.MP3");

    gtk_file_chooser_add_filter(
        GTK_FILE_CHOOSER(dialog), filtro
    );

    if (gtk_dialog_run(GTK_DIALOG(dialog)) ==
        GTK_RESPONSE_ACCEPT) {

        char *novo_arquivo =
            gtk_file_chooser_get_filename(
                GTK_FILE_CHOOSER(dialog)
            );

        if (novo_arquivo) {
            char *uri = gst_filename_to_uri(
                novo_arquivo, NULL
            );

            if (uri) {
                gst_element_set_state(
                    player, GST_STATE_NULL
                );

                g_object_set(
                    player, "uri", uri, NULL
                );

                g_free(arquivo);
                arquivo = novo_arquivo;
                novo_arquivo = NULL;

                atualizar_nome();

                gst_element_set_state(
                    player, GST_STATE_PLAYING
                );

                g_free(uri);
            } else {
                GtkWidget *msg = gtk_message_dialog_new(
                    GTK_WINDOW(janela),
                    GTK_DIALOG_MODAL,
                    GTK_MESSAGE_ERROR,
                    GTK_BUTTONS_OK,
                    "Não foi possível abrir o arquivo."
                );

                gtk_dialog_run(GTK_DIALOG(msg));
                gtk_widget_destroy(msg);
            }
        }

        g_free(novo_arquivo);
    }

    gtk_widget_destroy(dialog);
}

// Trata erros do GStreamer
static gboolean tratar_bus(
    GstBus *bus,
    GstMessage *msg,
    gpointer data
) {
    if (GST_MESSAGE_TYPE(msg) == GST_MESSAGE_ERROR) {
        GError *erro = NULL;
        gchar *detalhes = NULL;

        gst_message_parse_error(
            msg, &erro, &detalhes
        );

        GtkWidget *dialog = gtk_message_dialog_new(
            GTK_WINDOW(janela),
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "Erro ao reproduzir música:\n%s",
            erro->message
        );

        gtk_dialog_run(GTK_DIALOG(dialog));
        gtk_widget_destroy(dialog);

        g_error_free(erro);
        g_free(detalhes);

        gst_element_set_state(
            player, GST_STATE_NULL
        );
    }

    return TRUE;
}

// Fecha o programa
static void fechar(GtkWidget *widget, gpointer data)
{
    gst_element_set_state(player, GST_STATE_NULL);

    g_free(arquivo);
    arquivo = NULL;

    gst_object_unref(player);

    gtk_main_quit();
}

int main(int argc, char *argv[])
{
    gtk_init(&argc, &argv);
    gst_init(&argc, &argv);

    // Cria o reprodutor
    player = gst_element_factory_make(
        "playbin", "mp3-player"
    );

    if (!player) {
        g_printerr(
            "Erro: não foi possível criar o player GStreamer.\n"
        );
        return 1;
    }

    // Monitora erros
    GstBus *bus = gst_element_get_bus(player);

    gst_bus_add_watch(
        bus, tratar_bus, NULL
    );

    gst_object_unref(bus);

    // Janela principal
    janela = gtk_window_new(GTK_WINDOW_TOPLEVEL);

    gtk_window_set_title(
        GTK_WINDOW(janela), "MP3Z"
    );

    gtk_window_set_default_size(
        GTK_WINDOW(janela), 316, 138
    );

    gtk_window_set_resizable(
        GTK_WINDOW(janela), FALSE
    );

    gtk_container_set_border_width(
        GTK_CONTAINER(janela), 10
    );

    g_signal_connect(
        janela, "destroy",
        G_CALLBACK(fechar), NULL
    );

    // Layout
    GtkWidget *caixa = gtk_box_new(
        GTK_ORIENTATION_VERTICAL, 15
    );

    gtk_container_add(
        GTK_CONTAINER(janela), caixa
    );

    // Nome da música
    hNome = gtk_label_new("Nenhuma música.");

    gtk_box_pack_start(
        GTK_BOX(caixa),
        hNome,
        TRUE, TRUE, 0
    );

    // Botões
    GtkWidget *botoes = gtk_box_new(
        GTK_ORIENTATION_HORIZONTAL, 5
    );

    gtk_box_pack_start(
        GTK_BOX(caixa),
        botoes,
        FALSE, FALSE, 0
    );

    GtkWidget *bAbrir = gtk_button_new_with_label("Abrir");
    GtkWidget *bPlay = gtk_button_new_with_label("Play");
    GtkWidget *bPause = gtk_button_new_with_label("Pause");
    GtkWidget *bStop = gtk_button_new_with_label("Stop");

    gtk_box_pack_start(GTK_BOX(botoes), bAbrir, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(botoes), bPlay, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(botoes), bPause, TRUE, TRUE, 0);
    gtk_box_pack_start(GTK_BOX(botoes), bStop, TRUE, TRUE, 0);

    // Eventos dos botões
    g_signal_connect(
        bAbrir, "clicked", G_CALLBACK(abrir), NULL
    );

    g_signal_connect(
        bPlay, "clicked", G_CALLBACK(tocar), NULL
    );

    g_signal_connect(
        bPause, "clicked", G_CALLBACK(pausar), NULL
    );

    g_signal_connect(
        bStop, "clicked", G_CALLBACK(parar), NULL
    );

    gtk_widget_show_all(janela);

    // Arquivo recebido pela linha de comando
    if (argc > 1) {
        arquivo = g_strdup(argv[1]);

        char *uri = gst_filename_to_uri(
            arquivo, NULL
        );

        if (uri) {
            g_object_set(
                player, "uri", uri, NULL
            );

            atualizar_nome();

            gst_element_set_state(
                player, GST_STATE_PLAYING
            );

            g_free(uri);
        }
    }

    gtk_main();

    return 0;
}
