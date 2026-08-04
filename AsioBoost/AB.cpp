#include "pch.h"
#include "AB.h"

AB::AB() {

}
AB::~AB() {

}
void AB::main() {
	std::cout << "test";
	std::string filename = "";
	int buffer = 0;
	read_file(filename, buffer, done_reading());
	// ... dowork
	// ... dowork

	boost::asio::io_context io;
	boost::asio::steady_timer  timer1(io, std::chrono::seconds(5));
	boost::asio::steady_timer  timer2(io, std::chrono::seconds(5));
	timer1.async_wait(
		[](const boost::system::error_code& ec)
		{
			if (!ec)
			{
				std::cout << "timer1" << std::endl;
			}
		}
	);
	timer2.async_wait(
		[](const boost::system::error_code& ec)
		{
			if (!ec)
			{
				std::cout << "timer 2" << std::endl;
			}
		}
	);
	std::thread butler([&io]() {
		io.run();
		});
	butler.join();
	std::cout << "done." << std::endl;
	std::cout << "Chamando io.run()" << std::endl;
	io.run();
	std::cout << "programa finalizado" << std::endl;
}
bool AB::done_reading() {
	return 0;
}
void AB::read_file(std::string file_name, int buffer_amount, bool c) {

}
void timer_expired(const std::string& nome) {
	std::cout << nome << " expirou." << std::endl;
}