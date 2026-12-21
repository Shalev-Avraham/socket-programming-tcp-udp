#include <iostream>
#include <sys/socket.h>
#include <stdio.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

using namespace std;
int main() {
    // Create a UDP socket using IPv4 (AF_INET) and Datagram protocol (SOCK_DGRAM)
    const int server_port = 5555;

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("error creating socket");
        return 1;
    }
    // Initialize the server address structure and set IP to listen on all interfaces (INADDR_ANY)
    struct sockaddr_in sin;
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = INADDR_ANY;
    sin.sin_port = htons(server_port); // Convert port number to network byte order
    // Bind the socket to the specified port and address
    if (bind(sock, (struct sockaddr *) &sin, sizeof(sin)) < 0) {
        perror("error binding to socket");
        close(sock);
        return 1;
    }
    struct sockaddr_in from;
    socklen_t from_len = sizeof(from);
    char buffer[4096];
    // Wait and receive data from a client, storing sender information in 'from'.
    // Leave room for the '\0': a datagram is not a C string.
    ssize_t bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, (struct sockaddr *) &from, &from_len);
    if (bytes < 0) {
        perror("error reading from socket");
        close(sock);
        return 1;
    }
    buffer[bytes] = '\0';
    cout << "The client sent: " << buffer << endl;
    // Echo the received message back to the sender
    ssize_t sent_bytes = sendto(sock, buffer, (size_t) bytes, 0, (struct sockaddr *) &from, from_len);
    if (sent_bytes < 0) {
        perror("error writing to socket");
    }
    // Release the socket resource
    close(sock);

    return 0;
}
