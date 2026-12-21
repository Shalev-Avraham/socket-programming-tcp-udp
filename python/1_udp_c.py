# importing socket using protocols.
from socket import socket, AF_INET, SOCK_DGRAM
# Creating an UDP Socket
s = socket(AF_INET, SOCK_DGRAM)
# My local IP \ Destination IP
dst_ip = '127.0.0.1'
# Destination Port.
dst_port = 12345
# Sending a binary message Hello.
s.sendto(b'Hello', (dst_ip,dst_port))

# Receiving message from the server
data, sender_info = s.recvfrom(2048)
# the format to read the data
print(data.decode('utf-8'))
# sender info
print(sender_info)
# Close the connection.
s.close()
