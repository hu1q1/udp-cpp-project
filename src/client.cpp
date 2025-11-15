#include <iostream>
#include <string>
#include <array>
#include "asio.hpp"

int main() {
    try {
        asio::io_context io_context;

        asio::ip::udp::resolver resolver(io_context);
        asio::ip::udp::endpoint receiver_endpoint =
            *resolver.resolve(asio::ip::udp::v4(), "localhost", "12345").begin();

        asio::ip::udp::socket socket(io_context);
        socket.open(asio::ip::udp::v4());

        std::string send_buf = "Hello from client!";
        socket.send_to(asio::buffer(send_buf), receiver_endpoint);
        std::cout << "Sent: " << send_buf << std::endl;


        std::array<char, 1024> recv_buf;
        asio::ip::udp::endpoint sender_endpoint;
        size_t len = socket.receive_from(asio::buffer(recv_buf), sender_endpoint);

        std::cout << "Received: ";
        std::cout.write(recv_buf.data(), len);
        std::cout << " from " << sender_endpoint << std::endl;

    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
