
       IDENTIFICATION DIVISION.
       PROGRAM-ID. MP3Z.

       ENVIRONMENT DIVISION.
       INPUT-OUTPUT SECTION.
       FILE-CONTROL.

       DATA DIVISION.
       WORKING-STORAGE SECTION.

       01 ARQUIVO          PIC X(260).
       01 COMANDO          PIC X(1000).
       01 OPCAO            PIC X.
       01 EXEC-COMANDO     PIC X(1000).

       PROCEDURE DIVISION.

       INICIO.
           DISPLAY "=============================="
           DISPLAY "            MP3Z"
           DISPLAY "=============================="
           DISPLAY "Digite o caminho do MP3:"
           ACCEPT ARQUIVO

           PERFORM TOCAR

       MENU-PRINCIPAL.
           DISPLAY " "
           DISPLAY "========== MP3Z =============="
           DISPLAY "1 - Abrir arquivo"
           DISPLAY "2 - Play"
           DISPLAY "3 - Pause"
           DISPLAY "4 - Stop"
           DISPLAY "5 - Sair"
           DISPLAY "=============================="
           ACCEPT OPCAO

           EVALUATE OPCAO
               WHEN "1"
                   DISPLAY "Caminho do MP3:"
                   ACCEPT ARQUIVO
                   PERFORM TOCAR

               WHEN "2"
                   PERFORM TOCAR

               WHEN "3"
                   PERFORM PAUSAR

               WHEN "4"
                   PERFORM PARAR

               WHEN "5"
                   STOP RUN

               WHEN OTHER
                   DISPLAY "Opcao invalida."
           END-EVALUATE

           GO TO MENU-PRINCIPAL.

       TOCAR.
           MOVE SPACES TO COMANDO
           STRING
               "powershell -NoProfile -Command "
               "'$p=New-Object -ComObject WMPlayer.OCX;"
               "$p.URL='"
               FUNCTION TRIM(ARQUIVO)
               "';$p.controls.play();"
               "Start-Sleep -Seconds 3600'"
               INTO COMANDO
           END-STRING

           DISPLAY "Reproduzindo: "
                   FUNCTION TRIM(ARQUIVO)

           CALL "SYSTEM" USING COMANDO
           GOBACK.

       PAUSAR.
           DISPLAY "Pause requer controle da instancia"
           DISPLAY "do player em execucao."
           GOBACK.

       PARAR.
           DISPLAY "Stop solicitado."
           GOBACK.
