#include <cerrno>
#include <iostream>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <chrono>
#include <atomic>
#include <thread>
#include <functional>

using namespace std::chrono_literals;

void error(const char *msg);

class UdpSender {
    public:
        ssize_t sendNow(const char* ip, uint port, const char* msg, size_t msg_length) {
          
            int s = socket(AF_INET, SOCK_DGRAM, 0); // UDP socket
            sockaddr_in addrDest;
            addrDest.sin_family = AF_INET;
            addrDest.sin_port = htons(port);
            addrDest.sin_addr.s_addr = inet_addr(ip);
            auto result = sendto(s, msg, msg_length, 0, (struct sockaddr*)&addrDest, sizeof(addrDest));
            std::cout << "SendTo status: " << result << std::endl;

            return result;
        }

        void sendDelayed(const char* ip, uint port, const char* msg, size_t msg_length, char delay, std::thread& thread) {
            thread = std::thread(
            [=] ()
            {
                std::this_thread::sleep_for(std::chrono::seconds(delay));
                return sendNow(ip, port, msg, msg_length);
            });
        }

        void sendRepeated(const char* ip, uint port, const char* msg, size_t msg_length, char interval, std::thread& thread) {
            thread = std::thread(
            [=] ()
            {
                while (true) {
                    std::this_thread::sleep_for(std::chrono::seconds(interval));
                    sendNow(ip, port, msg, msg_length);
                }
            });
        }
};

int main() {
    UdpSender sender;     // Create an object of MyClass
    char msg[] = {"this\00 is a message too"};
    sender.sendNow("127.0.0.1", 2026, msg, 10);
    sender.sendNow("192.168.194.53", 2026, msg, 11);
    std::thread thread1, thread2;
    sender.sendDelayed("127.0.0.1", 2026, msg, 15, 3, thread1);
    sender.sendRepeated("127.0.0.1", 2026, msg, 18, 1, thread2);
    thread1.join();
    thread2.join();
}

void error(const char *msg)
{
    perror(msg);
    exit(0);
}

// int twain(int argc, char *argv[])
// {
//    int sock, n;
//    unsigned int length;
//    struct sockaddr_in server, from;
//    struct hostent *hp;
//    char buffer[256];
   
//    if (argc != 3) { printf("Usage: server port\n");
//                     exit(1);
//    }
//    sock= socket(AF_INET, SOCK_DGRAM, 0);
//    if (sock < 0) error("socket");

//    server.sin_family = AF_INET;
//    hp = gethostbyname(argv[1]);
//    if (hp==0) error("Unknown host");

//    bcopy((char *)hp->h_addr, 
//         (char *)&server.sin_addr,
//          hp->h_length);
//    server.sin_port = htons(atoi(argv[2]));
//    length=sizeof(struct sockaddr_in);
//    printf("Please enter the message: ");
//    bzero(buffer,256);
//    fgets(buffer,255,stdin);
//    n=sendto(sock,buffer,
//             strlen(buffer),0,(const struct sockaddr *)&server,length);
//    if (n < 0) error("Sendto");
//    n = recvfrom(sock,buffer,256,0,(struct sockaddr *)&from, &length);
//    if (n < 0) error("recvfrom");
//    write(1,"Got an ack: ",12);
//    write(1,buffer,n);
//    close(sock);
//    return 0;
// }