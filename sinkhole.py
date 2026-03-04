from socket import *

s = socket(AF_INET, SOCK_DGRAM)
s.bind(('0.0.0.0', 2026))
#s.listen()
while True:
    print (s.recvfrom(1024))