#include "pch.h"
#include "AB.h"

AB::AB() : work(boost::asio::make_work_guard(local_io)),
strand(local_io.get_executor()),
timer1(local_io, std::chrono::seconds(5)),
timer2(local_io, std::chrono::seconds(5)),
timer3(local_io, std::chrono::seconds(5)),
timer4(local_io, std::chrono::seconds(5)),
timer5(local_io, std::chrono::seconds(5)) {

}
AB::~AB() {

}
void AB::main() {
	std::cout << "test";
	read_file(filename, buffer, done_reading());
	// ... dowork
	// ... dowork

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
				timer_expired("timer5");
		}
	));
	timer5.async_wait(
		[](const boost::system::error_code& ec)
		{
			if (!ec)
			{
				std::cout << "timer 2" << std::endl;
			}
		}
	);
	std::thread butler([this]() {
		local_io.run();
		});

	work.reset();//libera o work_guard
	butler.join();
	std::cout << "done." << std::endl;
	std::cout << "Chamando io.run()" << std::endl;
	local_io.run();
	std::cout << "programa finalizado" << std::endl;

	std::thread ta([this]() {
		local_io.run();
		});
	std::thread tb([this]() {
		local_io.run();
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