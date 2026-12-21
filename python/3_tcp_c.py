import socket # Import the socket library
# Initialize a TCP socket for stream-based communication
s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
dest_ip = '127.0.0.1'           # Target the local machine (localhost)
dest_port = 12345               # Matching the server's listening port
s.connect((dest_ip, dest_port)) # Establish a connection with the server (Handshake)
# Prompt the user to enter a message
msg = input("Message to send: ")
# Keep the connection open until the user types 'quit'
while not msg == 'quit':
    s.send(bytes(msg, 'utf-8')) # Send the user's message as bytes
    data = s.recv(4096)         # Wait to receive the Echo response from the server
    print("Server sent: ", data.decode('utf-8')) # Display the server's reply
    msg = input("Message to send: ")             # Ask for the next message
# Close the connection and release the port.
s.close()