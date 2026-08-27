#include <iostream>
#include <cstdlib>
#include <fstream>
#include <libremidi/libremidi.hpp>
#include <libremidi/writer.hpp>


int main(int argc, char const *argv[])
{
	libremidi::writer writer;
	int track = 1;
	constexpr double microseconds_per_quarter_note = 500000.0; // 120 BPM default

	libremidi::midi_in midiin{
			{ 
				.on_message
				= [&writer, &track](const libremidi::message& message) 
				{ 
					static auto last = std::chrono::steady_clock::now();
					auto now = std::chrono::steady_clock::now();

					auto elapsed_us = std::chrono::duration_cast<std::chrono::microseconds>(now - last).count();
					int delta_ticks =  static_cast<int>(
				        (elapsed_us / microseconds_per_quarter_note) * writer.ticksPerQuarterNote
				    );

					last = now;
					writer.add_event(delta_ticks, track, message);
				},

				.ignore_sysex = true,
				.ignore_timing = true,
				.ignore_sensing = true,
			},
	};
	
	if(auto port = libremidi::midi1::in_default_port()){
  		midiin.open_port(*port);
  		std::cout << port->device_name << "\n";
	}

	std::cout << "\nReading MIDI input ... press enter to quit.\n";
	int c;
	while ((c = getchar()) != '\n' && c != EOF);

	std::ofstream output{"output.mid", std::ios::binary};
	writer.write(output);

	return 0;
}