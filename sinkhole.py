### Minimal UDP server to listen and print messages - used ot help test the cpp task
from socket import *

s = socket(AF_INET, SOCK_DGRAM)
s.bind(('0.0.0.0', 2026))

while True:
    print (s.recvfrom(1024))