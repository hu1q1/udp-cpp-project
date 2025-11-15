#include <asio.hpp>
#include <iostream>

int main() {
    asio::io_context ctx;
    asio::ip::udp::socket socket(ctx);
    socket.open(asio::ip::udp::v4());

    asio::ip::udp::endpoint dest_endpoint(asio::ip::make_address("127.0.0.1"), 12345);
    std::string message = "hello world";

    socket.send_to(asio::buffer(message), dest_endpoint);
    std::cout << "Message sent!" << std::endl;
}
