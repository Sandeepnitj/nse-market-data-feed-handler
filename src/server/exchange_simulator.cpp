#include <fcntl.h>
#include <sys/epoll.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <random>
#include <chrono>
#include <cmath>
#include <iostream>

#include "../common/protocol.h"

int make_non_blocking(int fd) {
    int flags = fcntl(fd, F_GETFL, 0);
    return fcntl(fd, F_SETFL, flags | O_NONBLOCK);
}

// Geometric Brownian Motion price update
double gbm(double price) {
    static thread_local std::mt19937 gen(std::random_device{}());
    static thread_local std::normal_distribution<> dist(0.0, 1.0);

    double sigma = 0.03;   // volatility
    double dt = 0.001;    // 1 ms
    double dW = dist(gen) * std::sqrt(dt);

    return price * std::exp((-0.5 * sigma * sigma) * dt + sigma * dW);
}

int main() {
    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9876);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(listen_fd, (sockaddr*)&addr, sizeof(addr));
    listen(listen_fd, SOMAXCONN);

    make_non_blocking(listen_fd);

    int epfd = epoll_create1(0);

    epoll_event ev{};
    ev.events = EPOLLIN | EPOLLET;
    ev.data.fd = listen_fd;
    epoll_ctl(epfd, EPOLL_CTL_ADD, listen_fd, &ev);

    std::cout << "Exchange (epoll) running on port 9876\n";

    int client_fd = -1;
    double price = 1000.0;
    uint32_t seq = 1;

    epoll_event events[16];

    while (true) {
        int n = epoll_wait(epfd, events, 16, 1);

        for (int i = 0; i < n; i++) {
            if (events[i].data.fd == listen_fd) {
                while (true) {
                    int cfd = accept(listen_fd, nullptr, nullptr);
                    if (cfd < 0) break;

                    make_non_blocking(cfd);

                    epoll_event cev{};
                    cev.events = EPOLLIN | EPOLLET;
                    cev.data.fd = cfd;
                    epoll_ctl(epfd, EPOLL_CTL_ADD, cfd, &cev);

                    client_fd = cfd;
                    std::cout << "Client connected\n";
                }
            }
        }

        if (client_fd != -1) {
            price = gbm(price);

            char buffer[128];
            Header* h = (Header*)buffer;
            h->type = TRADE;
            h->seq = seq++;
            h->symbol = 1;
            h->ts_ns =
                std::chrono::steady_clock::now().time_since_epoch().count();

            Trade* t = (Trade*)(buffer + sizeof(Header));
            t->price = price;
            t->qty = 100;

            send(client_fd, buffer,
                 sizeof(Header) + sizeof(Trade),
                 MSG_DONTWAIT);
        }

        usleep(1000);
    }
}
