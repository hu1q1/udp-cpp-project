#include <iostream>
#include <string>
#include <array>
#include "asio.hpp"

const short port = 12345;

class UdpServer {
public:
    UdpServer(asio::io_context& io_context)
        : socket_(io_context, asio::ip::udp::endpoint(asio::ip::udp::v4(), port)) {
        start_receive();
    }

private:
    void start_receive() {
        socket_.async_receive_from(
            asio::buffer(recv_buffer_), remote_endpoint_,
            [this](const asio::error_code& error, std::size_t bytes_transferred) {
                if (!error) {
                    std::cout << "Received: " << std::string(recv_buffer_.data(), bytes_transferred)
                              << " from " << remote_endpoint_ << std::endl;

                    std::string message = "Hello from server!";
                    socket_.async_send_to(
                        asio::buffer(message), remote_endpoint_,
                        [this](const asio::error_code& /*error*/, std::size_t /*bytes_transferred*/) {
                            // Optional: handle send completion
                        });

                    start_receive(); // Listen for next message
                }
            });
    }

    asio::ip::udp::socket socket_;
    asio::ip::udp::endpoint remote_endpoint_;
    std::array<char, 1024> recv_buffer_;
};

int main() {
    try {
        asio::io_context io_context;
        UdpServer server(io_context);
        std::cout << "Server started on port " << port << "..." << std::endl;
        io_context.run();
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
