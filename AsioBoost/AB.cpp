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

	// mantem o io_context ativo
	auto work = boost::asio::make_work_guard(io);

	// strand
	boost::asio::strand<boost::asio::io_context::executor_type> strand(io.get_executor());

	boost::asio::steady_timer  timer1(io, std::chrono::seconds(5));
	boost::asio::steady_timer  timer2(io, std::chrono::seconds(5));
	boost::asio::steady_timer  timer3(io, std::chrono::seconds(5));
	boost::asio::steady_timer  timer4(io, std::chrono::seconds(5));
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
	timer3.async_wait(
		boost::asio::bind_executor(
			strand,
		[this](const boost::system::error_code&)
		{
				timer_expired("timer3");
		}
	));
	timer4.async_wait(
		boost::asio::bind_executor(
			strand,
		[this](const boost::system::error_code&)
		{
				timer_expired("timer4");
		}
	));
	std::thread butler([&io]() {
		io.run();
		});

	work.reset();//libera o work_guard
	butler.join();
	std::cout << "done." << std::endl;
	std::cout << "Chamando io.run()" << std::endl;
	io.run();
	std::cout << "programa finalizado" << std::endl;

	std::thread ta([&io]() {
		io.run();
		});
	std::thread tb([&io]() {
		io.run();
		});
	work.reset();//libera o work_guard
	ta.join();//espera as threads terminarem
	tb.join();
	std::cout << "done" << std::endl;
}
bool AB::done_reading() {
	return 0;
}
void AB::read_file(std::string file_name, int buffer_amount, bool c) {

}
std::string AB::now_time() {
	auto agora = std::chrono::system_clock::now();
	std::time_t tempo = std::chrono::system_clock::to_time_t(agora);
	char buffer[26];
#ifdef _WIN32
	ctime_s(buffer, sizeof(buffer), &tempo);
#else
	ctime_r(&tempo, buffer);
#endif
	buffer[24] = '\0';
	return std::string(buffer);
}
void AB::timer_expired(const std::string& /*nome*/id) {
	//std::cout << nome << " expirou." << std::endl;
	std::cout << now_time() << " " << id << " enter.\n";
	std::this_thread::sleep_for(std::chrono::seconds(3));
	std::cout << now_time() << " " << id << " leave.\n";
}