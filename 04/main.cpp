#include <boost/asio.hpp>
#include <iostream>

using boost::asio::ip::tcp;

int main()
{
    try
    {
        boost::asio::io_context io;
        tcp::socket             sock(io);
        sock.connect(tcp::endpoint(
            boost::asio::ip::make_address("192.168.2.105"), 8899));

        std::string request = "GET / HTTP/1.1\r\n"
                              "Host: 192.168.2.105:8899\r\n"
                              "Connection: close\r\n\r\n";
        boost::asio::write(sock, boost::asio::buffer(request));

        std::array<char, 4096>    buf;
        boost::system::error_code ec;
        while(size_t n =
                  sock.read_some(boost::asio::buffer(buf), ec))
        {
            std::cout.write(buf.data(), n);
            if(ec)
                break;
        }
    }
    catch(const std::exception& e)
    {
        std::cerr << "erro: " << e.what() << "\n";
        return 1;
    }
}
