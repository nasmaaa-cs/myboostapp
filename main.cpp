#define BOOST_ASIO_HAS_IO_URING 1
#define BUFFER_SIZE_1 10
#define BUFFER_SIZE_2 10

#include <boost/asio.hpp>
#include <iostream>
#include <vector>

int main() {
	boost::asio::io_context io;
	boost::asio::stream_file stream1(io, "1.txt", boost::asio::stream_file::read_only);
	boost::asio::stream_file stream2(io, "2.txt", boost::asio::stream_file::read_only);

std::vector<int> arr1(BUFFER_SIZE_1);
std::vector<int> arr2(BUFFER_SIZE_2);
std::vector<int> results1;
std::vector<int> results2;

stream1.async_read_some(
	boost::asio::buffer(arr1),
	[&](const boost::system::error_code& ec, std::size_t n) {
		if (!ec) {
			std::cout << "Read" << n << " values from 1.txt" << std::endl;
			results1.insert(results1.end(), arr1.begin(), arr1.begin() + n);
		}
	}
);

stream2.async_read_some(
        boost::asio::buffer(arr2),
        [&](const boost::system::error_code& ec, std::size_t n) {
                if (!ec) {
                        std::cout << "Read" << n << " values from 2.txt" << std::endl;
                        results2.insert(results2.end(), arr2.begin(), arr2.begin() + n);
                }
        }
);

io.run();

for (auto c: results1){
	std::cout << c; 
} 

for (auto c: results2){
        std::cout << c;
}

return 0;
}
