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
    // Initialize a UDP socket. UDP is connection-less, so no connect() is needed here.
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("error creating socket");
        return 1;
    }
    // Define the destination server's address. inet_addr converts string IP to binary.
    struct sockaddr_in sin;
    memset(&sin, 0, sizeof(sin));
    sin.sin_family = AF_INET;
    sin.sin_addr.s_addr = inet_addr(ip_address);
    sin.sin_port = htons(port_no);

    char data[] = "hello";
    size_t data_len = strlen(data);
    // sendto() sends the "hello" message directly to the server's IP and Port.
    ssize_t sent_bytes = sendto(sock, data, data_len, 0, (struct sockaddr *) &sin, sizeof(sin));
    if (sent_bytes < 0) {
        perror("error writing to socket");
        close(sock);
        return 1;
    }

    struct sockaddr_in from;
    socklen_t from_len = sizeof(from);
    char buffer[4096];
    // Wait for the server's Echo response. Leave room for the '\0'.
    ssize_t bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0, (struct sockaddr *) &from, &from_len);
    if (bytes < 0) {
        perror("error reading from socket");
        close(sock);
        return 1;
    }
    buffer[bytes] = '\0';

    cout << "The server sent: " << buffer << endl;

    close(sock);

    return 0;
}
