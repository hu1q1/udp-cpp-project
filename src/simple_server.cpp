#include <asio.hpp>
#include <iostream>

int main() {
    asio::io_context ctx;
    asio::ip::udp::socket socket(ctx, asio::ip::udp::endpoint(asio::ip::udp::v4(), 12345));

    char buffer[1024];
    asio::ip::udp::endpoint sender_endpoint;
    size_t n = socket.receive_from(asio::buffer(buffer), sender_endpoint);

    std::cout << "Received: " << std::string(buffer, n) << std::endl;
}
