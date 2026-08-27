#include <iostream>
#include <libremidi/libremidi.hpp>


int main(int argc, char const *argv[])
{
	libremidi::observer obs;
	for(const libremidi::input_port& port : obs.get_input_ports()) {
	  std::cout << port.port_name << "\n";
	}

	return 0;
}