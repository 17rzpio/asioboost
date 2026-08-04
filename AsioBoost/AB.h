#pragma once
#include "pch.h"
class AB {
private:
public:
	AB();
	virtual ~AB();
	void main();
	bool done_reading();
	void read_file(std::string file_name, int buffer_amount, bool c);
	std::string filename;
	int buffer;
	std::string now_time();
	void timer_expired(const std::string& /*nome*/id);
};