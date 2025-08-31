J1979_reader: main.cpp serialport.cpp cursesControls.cpp
	g++ -o J1979_reader -g main.cpp serialport.cpp cursesControls.cpp -I. -lncurses