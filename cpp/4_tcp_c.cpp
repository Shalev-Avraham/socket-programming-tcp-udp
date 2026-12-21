#include <iostream>
#include <sys/socket.h>
#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

using namespace std;

int main() {

    const char* ip_address = "127.0.0.1";
    const int port_no = 5555;
    // Initialize a TCP stream socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("error creating socket");
        return 1;
    }

    struct sockaddr_in sin;
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = inet_addr(ip_address);
    sin.sin_port = htons(port_no);
    // Establish a connection with the server (TCP Handshake)
    if (connect(sock, (struct sockaddr *) &sin, sizeof(sin)) < 0) {
        perror("error connecting to server");
        close(sock);
        return 1;
    }

    char data_addr[] = "Im a message";
    size_t data_len = strlen(data_addr);
    // Send the data through the established connection
    ssize_t sent_bytes = send(sock, data_addr, data_len, 0);
    if (sent_bytes < 0) {
        perror("error sending to server");
        close(sock);
        return 1;
    }

    char buffer[4096];
    // Wait for and receive the Echo response from the server.
    // Leave room for the '\0': recv() does not terminate the string.
    ssize_t read_bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);
    if (read_bytes == 0) {
        cout << "server closed the connection" << endl;
    }
    else if (read_bytes < 0) {
        perror("error reading from server");
    }
    else {
        buffer[read_bytes] = '\0';
        cout << buffer << endl;
    }
    // Close the socket to end the session
    close(sock);

    return 0;
}
