#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Definiamo la porta su cui il server sarà in ascolto
#define PORT 8080

int main() {
    // 1. Creazione del socket del server
    // AF_INET      -> Specifica la famiglia di indirizzi (IPv4)
    // SOCK_STREAM  -> Specifica il tipo di socket (per TCP, che garantisce la consegna dei dati)
    // 0            -> Protocollo (0 sceglie il protocollo appropriato, in questo caso TCP)
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("Errore nella creazione del socket");
        exit(EXIT_FAILURE);
    }

    // 2. Binding del socket all'indirizzo IP e alla porta
    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY; // Accetta connessioni da qualsiasi indirizzo IP della macchina
    address.sin_port = htons(PORT);       // Converte la porta in "network byte order"

    // Colleghiamo il socket all'indirizzo e alla porta specificati
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Errore nel binding");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // 3. Messa in ascolto del server
    // Il 3 indica la dimensione della coda di connessioni in attesa
    if (listen(server_fd, 3) < 0) {
        perror("Errore in ascolto");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Server in ascolto sulla porta %d\n", PORT);

    // 4. Ciclo infinito per accettare connessioni
    while (1) {
        int new_socket;
        int addrlen = sizeof(address);

        // Estrae la prima connessione dalla coda e crea un nuovo socket per la comunicazione
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Errore nell'accettare la connessione");
            continue; // Continua ad aspettare altre connessioni
        }

        // 5. Lettura della richiesta del client (per semplicità, la ignoriamo)
        char buffer[1024] = {0};
        read(new_socket, buffer, 1024);
        printf("--- Richiesta ricevuta ---\n%s\n--------------------------\n", buffer);

        // 6. Invio della risposta HTTP
        // L'header HTTP è fondamentale per far capire al browser che sta ricevendo una pagina web
        char *http_response =
            "HTTP/1.1 200 OK\n"
            "Content-Type: text/html; charset=UTF-8\n\n"
            "<!DOCTYPE html>"
            "<html>"
            "<head><title>Server C</title></head>"
            "<body><h1>Ciao dal mio server C!</h1><p>Questa e' una pagina servita da un web server elementare.</p></body>"
            "</html>";

        write(new_socket, http_response, strlen(http_response));

        // 7. Chiusura del socket della connessione
        printf("Risposta inviata. Connessione chiusa.\n\n");
        close(new_socket);
    }

    // (Questo codice non viene mai raggiunto nel nostro ciclo infinito)
    close(server_fd);
    return 0;
}