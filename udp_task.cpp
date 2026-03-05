#include <iostream>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#include <chrono>
#include <atomic>
#include <thread>

using namespace std::chrono_literals;

class UdpSender {
    public:
        // Send UDP message immediately without spawning a thread
        ssize_t sendNow(const char* ip, uint port, const char* msg, size_t msg_length) {
            int s = socket(AF_INET, SOCK_DGRAM, 0);
            if (s < 0) return -1;
            sockaddr_in addrDest;
            addrDest.sin_family = AF_INET;
            addrDest.sin_port = htons(port);
            addrDest.sin_addr.s_addr = inet_addr(ip);
            auto result = sendto(s, msg, msg_length, 0, (struct sockaddr*)&addrDest, sizeof(addrDest));
            std::cout << "SendTo status: " << result << std::endl;
            close(s);
            return result;
        }

        // Delayed send with a single thread spawned
        void sendDelayed(const char* ip, uint port, const char* msg, size_t msg_length, int delay, std::thread& thread) {
            thread = std::thread(
            [=] ()
            {
                std::this_thread::sleep_for(std::chrono::seconds(delay));
                return sendNow(ip, port, msg, msg_length);
            });
        }

        // Repeated send with a basic stop flag
        void sendRepeated(const char* ip, uint port, const char* msg, size_t msg_length, int interval, std::atomic<bool>& running, std::thread& thread) {
            thread = std::thread(
            [=, &running] ()
            {
                while (running) {
                    std::this_thread::sleep_for(std::chrono::seconds(interval));
                    if (!running) break;
                    sendNow(ip, port, msg, msg_length);
                }
            });
        }
};

int main() {
    UdpSender sender;     // Create an object of MyClass
    char msg[] = {"this\00 is a message too"};
    sender.sendNow("127.0.0.1", 2026, msg, 10);
    std::thread thread1, thread2;
    std::atomic<bool> repeat_running{true};
    // send 1 message after 3 s
    sender.sendDelayed("127.0.0.1", 2026, msg, 15, 3, thread1);
    // send a message once a second
    sender.sendRepeated("127.0.0.1", 2026, msg, 18, 1, repeat_running, thread2);
    // stop sending message once a second
    std::this_thread::sleep_for(std::chrono::seconds(10));
    repeat_running = false;
    thread1.join();
    thread2.join();
}