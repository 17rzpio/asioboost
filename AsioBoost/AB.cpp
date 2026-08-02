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
}
bool AB::done_reading() {
	return 0;
}
void AB::read_file(std::string file_name, int buffer_amount, bool c) {

}