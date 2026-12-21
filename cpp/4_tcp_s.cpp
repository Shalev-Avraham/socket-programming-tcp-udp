#include <iostream>
#include <sys/socket.h>
#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

using namespace std;

int main() {

    const int server_port = 5555;
    // Create a TCP stream socket (SOCK_STREAM) for IPv4 (AF_INET)
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("error creating socket");
        return 1;
    }
    // Configure the server address structure to listen on any interface
    struct sockaddr_in sin;
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = INADDR_ANY;
    sin.sin_port = htons(server_port);
    // Bind the socket to the port and address
    if (bind(sock, (struct sockaddr *) &sin, sizeof(sin)) < 0) {
        perror("error binding socket");
        close(sock);
        return 1;
    }
    // Set the socket to listen mode with a queue limit of 5 pending connections
    if (listen(sock, 5) < 0) {
        perror("error listening to a socket");
        close(sock);
        return 1;
    }
    struct sockaddr_in client_sin;
    socklen_t addr_len = sizeof(client_sin);
    // Accept blocks until a client connects, creating a new socket for the session
    int client_sock = accept(sock, (struct sockaddr *) &client_sin, &addr_len);
    if (client_sock < 0) {
        perror("error accepting client");
        close(sock);
        return 1;
    }
    char buffer[4096];
    // Receive data from the specific client socket.
    // Leave room for the '\0': recv() does not terminate the string.
    ssize_t read_bytes = recv(client_sock, buffer, sizeof(buffer) - 1, 0);
    if (read_bytes == 0) {
        cout << "client closed the connection" << endl;
    }
    else if (read_bytes < 0) {
        perror("error reading from client");
    }
    else {
        buffer[read_bytes] = '\0';
        cout << buffer << endl;
        // Echo the received data back to the connected client
        ssize_t sent_bytes = send(client_sock, buffer, (size_t) read_bytes, 0);
        if (sent_bytes < 0) {
            perror("error sending to client");
        }
    }
    // Properly close both the active client session and the listener socket
    close(client_sock);
    close(sock);

    return 0;
}
