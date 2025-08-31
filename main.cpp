#include <iostream>
#include <thread>
#include <chrono>
#include <serialport.h>
#include "cursesControls.h"

int main(void)
{
  cursesControls curses;
  cursesList<int> baudRateList;

  curses.start_curses();

  curses.add_text("HELLO");

  curses.add_list(&baudRateList);

  curses.update_curses();

  while (1); //FIXME: Just for testing purposes

  curses.end_curses();
  return 0;
}

//FIXME: put back in main at some point
  /*while (1)
  {
    std::string msg_string;
    SerialPort SerialConnection;
    //SerialConnection.connect("/dev/ttyUSB0", B115200);

    if (SerialConnection.read_msg(msg_string))
    {
      std::cout << msg_string;
    }
  }*/