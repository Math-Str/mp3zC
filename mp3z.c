#include <windows.h>
#include <stdio.h>
#include <string.h>

#define ID_ABRIR  1
#define ID_PLAY   2
#define ID_PAUSE  3
#define ID_STOP   4

char arquivo[MAX_PATH] = "";

HWND hNome;

// Executa comandos MCI
void mci(const char *comando) {
    char resposta[256];
    mciSendStringA(comando, resposta, sizeof(resposta), NULL);
}

// Atualiza o nome da música
void atualizar_nome(void) {
    const char *nome = strrchr(arquivo, '\\');

    if (nome)
        nome++;
    else
        nome = arquivo;

    SetWindowTextA(hNome, nome);
}

// Abrir arquivo MP3
void abrir(void) {
    OPENFILENAMEA ofn = {0};

    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFilter = "Arquivos MP3\0*.mp3\0";
    ofn.lpstrFile = arquivo;
    ofn.nMaxFile = MAX_PATH;
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;

    if (GetOpenFileNameA(&ofn)) {
        mci("stop mp3");
        mci("close mp3");

        atualizar_nome();

        char comando[MAX_PATH + 64];

        snprintf(comando, sizeof(comando),
                 "open \"%s\" type mpegvideo alias mp3",
                 arquivo);

        mci(comando);
        mci("play mp3");
    }
}

// Reproduzir
void tocar(void) {
    if (arquivo[0]) {
        mci("play mp3");
    }
}

// Pausar
void pausar(void) {
    mci("pause mp3");
}

// Parar
void parar(void) {
    mci("stop mp3");
}

// Eventos da janela
LRESULT CALLBACK WindowProc(
    HWND hwnd,
    UINT msg,
    WPARAM wParam,
    LPARAM lParam
) {
    switch (msg) {

        case WM_CREATE:
            hNome = CreateWindowA(
                "STATIC",
                "Nenhuma música.",
                WS_CHILD | WS_VISIBLE | SS_CENTER,
                10, 15, 280, 25,
                hwnd, NULL, NULL, NULL
            );

            CreateWindowA(
                "BUTTON", "Abrir",
                WS_CHILD | WS_VISIBLE,
                10, 60, 65, 30,
                hwnd, (HMENU)ID_ABRIR, NULL, NULL
            );

            CreateWindowA(
                "BUTTON", "Play",
                WS_CHILD | WS_VISIBLE,
                80, 60, 65, 30,
                hwnd, (HMENU)ID_PLAY, NULL, NULL
            );

            CreateWindowA(
                "BUTTON", "Pause",
                WS_CHILD | WS_VISIBLE,
                150, 60, 65, 30,
                hwnd, (HMENU)ID_PAUSE, NULL, NULL
            );

            CreateWindowA(
                "BUTTON", "Stop",
                WS_CHILD | WS_VISIBLE,
                220, 60, 65, 30,
                hwnd, (HMENU)ID_STOP, NULL, NULL
            );

            break;

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_ABRIR:
                    abrir();
                    break;

                case ID_PLAY:
                    tocar();
                    break;

                case ID_PAUSE:
                    pausar();
                    break;

                case ID_STOP:
                    parar();
                    break;
            }
            break;

        case WM_DESTROY:
            mci("stop mp3");
            mci("close mp3");
            PostQuitMessage(0);
            break;

        default:
            return DefWindowProcA(
                hwnd, msg, wParam, lParam
            );
    }

    return 0;
}

// Entrada principal
int WINAPI WinMain(
    HINSTANCE instance,
    HINSTANCE previous,
    LPSTR cmdline,
    int show
) {
    (void)previous;

    WNDCLASSA wc = {0};

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = "MP3Z";
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA(
        "MP3Z",
        "MP3Z",
        WS_OVERLAPPED | WS_CAPTION |
        WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT,
        316, 138,
        NULL, NULL, instance, NULL
    );

    ShowWindow(hwnd, show);

    // Arquivo recebido pela linha de comando
    if (cmdline && cmdline[0]) {
        strncpy(arquivo, cmdline, MAX_PATH - 1);
        atualizar_nome();

        char comando[MAX_PATH + 64];

        snprintf(comando, sizeof(comando),
                 "open \"%s\" type mpegvideo alias mp3",
                 arquivo);

        mci(comando);
        mci("play mp3");
    }

    MSG msg;

    while (GetMessageA(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return 0;
}
