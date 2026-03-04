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
            //sendto(int, msg, length, int, const struct sockaddr *, socklen_t)
            //int sock = socket(AF_INET, SOCK_DGRAM, 0);

            // struct addrinfo hints;
            // memset(&hints, 0, sizeof(hints));
            // hints.ai_family = AF_UNSPEC;    /* Allow IPv4 or IPv6 */
            // hints.ai_socktype = SOCK_DGRAM; /* Datagram socket */
            // hints.ai_flags = AI_PASSIVE;    /* For wildcard IP address */
            // hints.ai_protocol = 0;          /* Any protocol */
            // hints.ai_canonname = NULL;
            // hints.ai_addr = NULL;
            // hints.ai_next = NULL;

            // struct addrinfo *ai_result, *ai_rp;
            // int s = getaddrinfo(ip, 0, &hints, &ai_result);
            // if (s != 0) {
            //     fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(s));
            //     exit(EXIT_FAILURE);
            // }
            // int sfd;
            // for (ai_rp = ai_result; ai_rp != NULL; ai_rp = ai_rp->ai_next) {
            //    sfd = socket(ai_rp->ai_family, ai_rp->ai_socktype,
            //                 ai_rp->ai_protocol);
            //    if (sfd == -1)
            //        continue;

            //    if (connect(sfd, ai_rp->ai_addr, ai_rp->ai_addrlen) != -1)
            //        break;                  /* Success */

            //    close(sfd);
            // }
            // if (ai_rp == NULL) {               /* No address succeeded */
            //    fprintf(stderr, "Could not bind\n");
            //    exit(EXIT_FAILURE);
            // }
            // freeaddrinfo(ai_result);

            // struct sockaddr_in server;
            // server.sin_family = AF_INET;
            // if (ai_result==0) error("Unknown host");
            // create the socket
            int s = socket(AF_INET, SOCK_DGRAM, 0); // UDP socket
            sockaddr_in addrDest;
            // sockaddr_in addrLocal;
            // addrLocal.sin_family = AF_INET;
            // addrLocal.sin_port = htons(9999);
            // addrLocal.sin_addr.s_addr = INADDR_ANY; // zero-init sin_addr to tell it to use all available adapters on the local host

            // // associate this socket with local UDP port 9999
            // auto result = bind(s, (struct sockaddr*)&addrLocal, 0);
            // std::cout << "Bind status: " << result << std::endl;
            // send "Hello world" from local port 9999 to the host at 1.2.3.4 on its port 8888
            addrDest.sin_family = AF_INET;
            addrDest.sin_port = htons(port);
            addrDest.sin_addr.s_addr = inet_addr(ip);
            //inet_aton(ip, &addrDest.sin_addr);
            auto result = sendto(s, msg, msg_length, 0, (struct sockaddr*)&addrDest, sizeof(addrDest));
            std::cout << "SendTo status: " << result << std::endl;

            // bcopy((char *)ai_result->h_addr, 
            //         (char *)&server.sin_addr,
            //         hp->h_length);
            // server.sin_port = htons(atoi(argv[2]));

            //socklen_t addr_length = sizeof(struct sockaddr_in);
            //result = sendto(sfd, msg, msg_length, 0, (const struct sockaddr *)&server, addr_length);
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
};

int main() {
    UdpSender sender;     // Create an object of MyClass
    char msg[] = {"this\00 is a message too"};
    sender.sendNow("127.0.0.1", 2026, msg, 10);
    sender.sendNow("192.168.194.53", 2026, msg, 11);
    std::thread thread1;
    sender.sendDelayed("127.0.0.1", 2026, msg, 15, 2, thread1);
    thread1.join();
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