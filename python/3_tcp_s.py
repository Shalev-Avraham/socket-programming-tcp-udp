# Import the standard socket library
import socket
import datetime # Added for Timestamp functionality
# Create a TCP socket using IPv4 (AF_INET) and Stream protocol (SOCK_STREAM)
server = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
# Listen on all available network interfaces
server_ip = ''
# Port number
server_port = 12345
# Associate the socket with the IP and port
server.bind((server_ip, server_port))
# Start listening for connections, allowing a backlog of 5 clients
server.listen(5)

# Wjile loop :)
while True:
    # Accept a new connection; returns a new socket for the client and its address
    client_socket, client_address = server.accept()
    # Printing the client adress
    print('Connection from: ', client_address)
    # Receive the first chunk of data (up to 1024 bytes)
    data = client_socket.recv(1024)
    # Continue receiving until the client sends an empty string (disconnect)
    while not data.decode('utf-8') == '':
        # Logic Change: Create a timestamp for the received message
        current_time = datetime.datetime.now().strftime("%H:%M:%S")
        # New response format: [Time] ORIGINAL_MESSAGE
        upper_msg = data.decode('utf-8').upper()
        # The message in UPPER_CASE.
        response = f"[{current_time}] Server processed: {upper_msg}"
        print(f"Logging: {response}")
        client_socket.send(response.encode('utf-8'))
        # Receive the next chunk of data from the client
        data = client_socket.recv(1024)

        print('Received: ', data.decode('utf-8'))
        # Echo the data back to the client in uppercase format
        client_socket.send(data.upper())
        # Receive the next chunk of data from the client
        data = client_socket.recv(1024)
    # Cleanup when client closes the connection
    print('Client disconnected')
    # Close the individual client socket
    client_socket.close()


    # Description of Changes:
    # I added the datetime library to generate a real-time clock stamp for every incoming message.
    # Instead of a simple Echo, the server now prefixes the data with the exact processing time and a descriptive string.
    # This change demonstrates how to implement server-side logging and provides the client with verification of when their request was handled.
    
    