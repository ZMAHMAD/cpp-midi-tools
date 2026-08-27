#include <iostream>
#include <cstdlib>
#include <libremidi/libremidi.hpp>


int main(int argc, char const *argv[])
{

	//libremidi::examples::arguments args{argc, argv};
	
	// auto my_callback = [](const libremidi::message& message){
	// 	message.size();
	// 	message[i];
	// 	message.timestamp;
	// };

	libremidi::midi_in midiin{
			{ 
				.on_message
				= [](const libremidi::message& message) 
				{ 
					for(auto thing : message){
						std::cout << thing;
					}
					// std::cout << message.size() << std::endl; 
				},

				.ignore_sysex = false,
				.ignore_timing = false,
				.ignore_sensing = false,
			},
	};

	//midiin.open_port(mainport);

	
	
	if(auto port = libremidi::midi1::in_default_port()){
  		midiin.open_port(*port);
  		std::cout << port->device_name << "\n";
	}

	std::cout << "\nReading MIDI input ... press enter to quit.\n";
	int c;
	while ((c = getchar()) != '\n' && c != EOF);

	

	return 0;
}