#include <thread>
#include <iomanip>
#include <fcntl.h>
#include <sys/epoll.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <cstring>   // for memmove
#include <chrono>
#include "../common/protocol.h"
#include "../common/symbol_cache.h"
#include "../common/latency_tracker.h"


constexpr size_t RECV_BUF_SIZE = 8192;
constexpr size_t MESSAGE_SIZE = sizeof(Header) + sizeof(Trade);

int make_non_blocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

void clear_screen() {
    std::cout << "\033[2J\033[H";
}

int main()
{
    SymbolCache cache;
    LatencyTracker latency;

    auto start_time = std::chrono::steady_clock::now();
    uint64_t msg_count = 0;

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    make_non_blocking(sock);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9876);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    int epfd = epoll_create1(0);

    epoll_event ev{};
    ev.events = EPOLLIN | EPOLLET;
    ev.data.fd = sock;
    epoll_ctl(epfd, EPOLL_CTL_ADD, sock, &ev);

    std::cout << "Client (epoll) connected\n";

    char recv_buffer[RECV_BUF_SIZE];
    size_t buffered = 0;

    epoll_event events[16];

    while (true) {
        int n = epoll_wait(epfd, events, 16, -1);

        for (int i = 0; i < n; i++) {
            if (events[i].data.fd == sock) {
                while (true) {
                    ssize_t bytes = recv(
                        sock,
                        recv_buffer + buffered,
                        RECV_BUF_SIZE - buffered,
                        0
                    );

                    if (bytes <= 0) break;

                    buffered += bytes;

                    // Parse complete messages
                    while (buffered >= MESSAGE_SIZE) {
                        Header* h =
                            reinterpret_cast<Header*>(recv_buffer);
                        Trade* t =
                            reinterpret_cast<Trade*>(
                                recv_buffer + sizeof(Header));

                        auto now_ns = std::chrono::steady_clock::now().time_since_epoch().count();

                        uint64_t latency_ns = now_ns - h->ts_ns;
                        latency.record(latency_ns);

                        cache.update_trade(h->symbol, t->price, t->qty);

                        msg_count++;

                        auto snap = cache.read(h->symbol);

                        static uint64_t print_counter = 0;
                        if (++print_counter % 1000 == 0)
                        {
                            latency.print_stats();
                        }

                        static auto last_ui = std::chrono::steady_clock::now();

                        auto now = std::chrono::steady_clock::now();

                        if (now - last_ui > std::chrono::milliseconds(500))
                        {
                            last_ui = now;

                            clear_screen();

                            auto uptime = std::chrono::duration_cast<std::chrono::seconds>( now - start_time).count();

                            auto snap = cache.read(1);

                            std::cout << "=== NSE Market Data Feed Handler ===\n";
                            std::cout << "Uptime: " << uptime << " sec\n";
                            std::cout << "Messages: " << msg_count << "\n\n";

                            std::cout << std::fixed << std::setprecision(2);
                            std::cout << "Symbol  LTP       Qty    Updates\n";
                            std::cout << "---------------------------------\n";
                            std::cout << "SYM1    "
                                      << snap.last_traded_price << "   "
                                      << snap.last_traded_qty << "   "
                                      << snap.update_count << "\n";
                        }

                        // Remove parsed message
                        memmove(
                            recv_buffer,
                            recv_buffer + MESSAGE_SIZE,
                            buffered - MESSAGE_SIZE
                        );

                        buffered -= MESSAGE_SIZE;
                    }
                }
            }
        }
    }
}
