
program MP3Z;

{$APPTYPE GUI}

uses
  Windows,
  Messages,
  CommDlg,
  MMSystem,
  SysUtils;

const
  ID_ABRIR = 1;
  ID_PLAY  = 2;
  ID_PAUSE = 3;
  ID_STOP  = 4;

var
  Janela: HWND;
  hNome: HWND;
  Arquivo: array[0..MAX_PATH] of Char;
  Comando: array[0..MAX_PATH + 100] of Char;

function ExecutarMCI(const Cmd: string): Boolean;
begin
  Result := mciSendString(
    PChar(Cmd), nil, 0, 0
  ) = 0;
end;

// Atualiza o nome da música
procedure AtualizarNome;
var
  Nome: string;
begin
  Nome := ExtractFileName(StrPas(Arquivo));

  if Nome = '' then
    Nome := 'Nenhuma música.';

  SetWindowText(hNome, PChar(Nome));
end;

// Abrir arquivo MP3
procedure Abrir;
var
  OFN: TOpenFileName;
begin
  FillChar(OFN, SizeOf(OFN), 0);

  OFN.lStructSize := SizeOf(OFN);
  OFN.hwndOwner := Janela;
  OFN.lpstrFilter :=
    'Arquivos MP3'#0'*.mp3'#0#0;
  OFN.lpstrFile := Arquivo;
  OFN.nMaxFile := MAX_PATH;
  OFN.Flags :=
    OFN_FILEMUSTEXIST or
    OFN_PATHMUSTEXIST;

  if GetOpenFileName(OFN) then
  begin
    ExecutarMCI('stop mp3');
    ExecutarMCI('close mp3');

    AtualizarNome;

    StrPCopy(
      Comando,
      'open "' + StrPas(Arquivo) +
      '" type mpegvideo alias mp3'
    );

    if ExecutarMCI(StrPas(Comando)) then
      ExecutarMCI('play mp3')
    else
      MessageBox(
        Janela,
        'Não foi possível abrir o arquivo MP3.',
        'MP3Z',
        MB_OK or MB_ICONERROR
      );
  end;
end;

// Reproduzir
procedure Tocar;
begin
  if Arquivo[0] <> #0 then
    ExecutarMCI('play mp3');
end;

// Pausar
procedure Pausar;
begin
  ExecutarMCI('pause mp3');
end;

// Parar
procedure Parar;
begin
  ExecutarMCI('stop mp3');
end;

// Eventos da janela
function WindowProc(
  hWnd: HWND;
  Msg: UINT;
  wParam: WPARAM;
  lParam: LPARAM
): LRESULT; stdcall;
begin
  case Msg of

    WM_CREATE:
    begin
      hNome := CreateWindow(
        'STATIC',
        'Nenhuma música.',
        WS_CHILD or WS_VISIBLE or SS_CENTER,
        10, 15, 280, 25,
        hWnd, 0, HInstance, nil
      );

      CreateWindow(
        'BUTTON', 'Abrir',
        WS_CHILD or WS_VISIBLE,
        10, 60, 65, 30,
        hWnd, HMENU(ID_ABRIR),
        HInstance, nil
      );

      CreateWindow(
        'BUTTON', 'Play',
        WS_CHILD or WS_VISIBLE,
        80, 60, 65, 30,
        hWnd, HMENU(ID_PLAY),
        HInstance, nil
      );

      CreateWindow(
        'BUTTON', 'Pause',
        WS_CHILD or WS_VISIBLE,
        150, 60, 65, 30,
        hWnd, HMENU(ID_PAUSE),
        HInstance, nil
      );

      CreateWindow(
        'BUTTON', 'Stop',
        WS_CHILD or WS_VISIBLE,
        220, 60, 65, 30,
        hWnd, HMENU(ID_STOP),
        HInstance, nil
      );

      Result := 0;
      Exit;
    end;

    WM_COMMAND:
    begin
      case LOWORD(wParam) of
        ID_ABRIR: Abrir;
        ID_PLAY:  Tocar;
        ID_PAUSE: Pausar;
        ID_STOP:  Parar;
      end;

      Result := 0;
      Exit;
    end;

    WM_DESTROY:
    begin
      ExecutarMCI('stop mp3');
      ExecutarMCI('close mp3');
      PostQuitMessage(0);

      Result := 0;
      Exit;
    end;
  end;

  Result := DefWindowProc(
    hWnd, Msg, wParam, lParam
  );
end;

// Programa principal
var
  WC: WNDCLASS;
  Msg: TMsg;
  Parametro: string;
begin
  FillChar(WC, SizeOf(WC), 0);

  WC.lpfnWndProc := @WindowProc;
  WC.hInstance := HInstance;
  WC.lpszClassName := 'MP3Z';
  WC.hbrBackground := COLOR_BTNFACE + 1;
  WC.hCursor := LoadCursor(0, IDC_ARROW);

  RegisterClass(WC);

  Janela := CreateWindow(
    'MP3Z',
    'MP3Z',
    WS_OVERLAPPED or
    WS_CAPTION or
    WS_SYSMENU or
    WS_MINIMIZEBOX,
    Integer(CW_USEDEFAULT),
    Integer(CW_USEDEFAULT),
    316, 138,
    0, 0, HInstance, nil
  );

  ShowWindow(Janela, SW_SHOW);
  UpdateWindow(Janela);

  // Arquivo recebido pela linha de comando
  if ParamCount > 0 then
  begin
    Parametro := ParamStr(1);

    StrPCopy(Arquivo, Parametro);

    AtualizarNome;

    StrPCopy(
      Comando,
      'open "' + Parametro +
      '" type mpegvideo alias mp3'
    );

    if ExecutarMCI(StrPas(Comando)) then
      ExecutarMCI('play mp3');
  end;

  while GetMessage(Msg, 0, 0, 0) do
  begin
    TranslateMessage(Msg);
    DispatchMessage(Msg);
  end;
end.
