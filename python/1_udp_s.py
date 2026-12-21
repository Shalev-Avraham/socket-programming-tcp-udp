# importing socket using protocols.
from socket import socket, AF_INET, SOCK_DGRAM
# Creating an UDP Socket
s = socket(AF_INET, SOCK_DGRAM)

# Listening to all the IP'S of the computer
src_ip = ''
# Destination port for recognition.
src_port = 12345
# Binding the socket o the IP and Port
s.bind((src_ip, src_port))

while True:
    # Waiting to receive data up to 2048 b and the sender info
    data, sender_info = s.recvfrom(2048)
    # the format to read the data
    print(data.decode('utf-8'))
    # sender info
    print(sender_info)

    # Sending the data back to the sender in UPPER_CASE.
    s.sendto(data.upper(), sender_info)