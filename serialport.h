#ifndef SERIALPORT_H_
#define SERIALPORT_H_

#include <termios.h>

class SerialPort
{
  private:
  int m_serialPortFd; //serial port file descriptor
  bool m_portOpen; //bool to store connection status

  public:
  //constructor
  SerialPort() : m_serialPortFd(-1) {}

  //function for opening and connecting to serial port
  int connect(std::string portName, int baudRate);

  //function for reading from the serial port connection
  int read_msg(std::string& msg);

  //function for writing to the serial port connection
  int write_msg(std::string msg);

  //function for closing connection
  void close_connection();
};

#endif // !SERIALPORT_H_