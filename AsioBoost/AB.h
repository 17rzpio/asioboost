#pragma once
#include "pch.h"
#include <boost/asio/executor_work_guard.hpp>
#include <boost/asio/io_context.hpp>
#include <boost/asio/steady_timer.hpp>
#include <boost/asio/strand.hpp>
/*
boost::asio::io_context local_io;

boost::asio::executor_work_guard<
	boost::asio::io_context::executor_type>
	work(boost::asio::make_work_guard(local_io));*/
class AB {
private:
	boost::asio::io_context local_io;

	boost::asio::executor_work_guard<
		boost::asio::io_context::executor_type> work;


	boost::asio::strand<
		boost::asio::io_context::executor_type> strand;

	boost::asio::steady_timer timer1;
	boost::asio::steady_timer timer2;
	boost::asio::steady_timer timer3;
	boost::asio::steady_timer timer4;
	boost::asio::steady_timer timer5;
public:
	AB();
	virtual ~AB();

	// mantem o io_context ativo
	//auto work = boost::asio::make_work_guard(io);
	void main();
	bool done_reading();
	void read_file(std::string file_name, int buffer_amount, bool c);
	std::string filename;
	int buffer;
	std::string now_time();
	void timer_expired(const std::string& /*nome*/id);
};
	