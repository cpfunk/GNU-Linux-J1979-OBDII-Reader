#include <cstdio>
#include <iostream>
#include <string.h>

#include <fcntl.h>
#include <errno.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include <serialport.h>

#define TIMEOUT 10

//function for opening and connecting to serial port
int SerialPort::connect(std::string portName, int baudRate)
{
  //open serial port and save file descriptor
  m_serialPortFd = open(portName.c_str(), O_RDWR);

  //check that serial port was opened successfully
  if (m_serialPortFd < 0)
  {
    std::cout << " Error " << errno << " from open: " << strerror(errno) << std::endl; //FIXME: not the correct format for ncursors
    
    return -1;
  }

  //create termios struct
  struct termios tty;

  //initialize termios struct with existing settings
  if(tcgetattr(m_serialPortFd, &tty))
  {
    std::cout << "Error " << errno << " from tcgetattr: " << strerror(errno) << std::endl;

    return -1;
  }

  tty.c_cflag &= ~PARENB; //clear parity bit - disable parity
  tty.c_cflag &= ~CSTOPB; //clear stop field - one stop bit
  tty.c_cflag |= CS8; //8 bits per byte
  tty.c_cflag &= ~CRTSCTS; //disable RTS/CTS flow control
  tty.c_cflag |= CREAD | CLOCAL; //enable read and ignore control lines

  tty.c_lflag &= ~ICANON; //disable canonical mode
  tty.c_lflag &= ~(ECHO | ECHOE | ECHONL); //disable echo, erasure, & new line echo
  tty.c_lflag &= ~ISIG; //disable interpretation of INTR, QUIT and SUSP chars

  tty.c_iflag &= ~(IXON | IXOFF | IXANY); //disable software flow control
  tty.c_iflag &= ~(IGNBRK | BRKINT | PARMRK | ISTRIP | IGNCR | ICRNL); //disable special handling of bytes

  tty.c_oflag &= ~OPOST; //prevent special interpretation of output bytes
  tty.c_oflag &= ~ONLCR; //prevent conversion of newline to carrige return/line feed

  tty.c_oflag &= ~OPOST;

  tty.c_cc[VTIME] = 10 * TIMEOUT;    //wait for up to TIMEOUT seconds (10 deciseconds), returning as soon as any data is received.
  tty.c_cc[VMIN] = 0;



  //set baud rate
  cfsetospeed(&tty, baudRate);
  cfsetispeed(&tty, baudRate);

  // Save tty settings, also checking for error
  if (tcsetattr(m_serialPortFd, TCSANOW, &tty) != 0)
  {
    std::cout << "Error " << errno << " from tcsetattr: " << strerror(errno) << std::endl;
    
    return -1;
  }

  return m_portOpen;
}

//function for reading from the serial port connection
int SerialPort::read_msg(std::string& msg)
{
  int num_bytes;

  //get number of bytes availible in the input buffer
  ioctl(m_serialPortFd, FIONREAD, &num_bytes);

  if(num_bytes == 0) return 0; //return if number of bytes == 0

  char msg_chars[num_bytes + 1];

  msg_chars[num_bytes] = 0;

  int numCharsRead = read(m_serialPortFd, &msg_chars, num_bytes);

  //pass c-string back to string parameter
  msg = msg_chars;

  ioctl(m_serialPortFd, TCFLSH, 0); //flush recieve buffer before exiting function

  return numCharsRead;
}

//function for writing to the serial port connection
int SerialPort::write_msg(std::string msg)
{
  //write data to serial port
  return write(m_serialPortFd, msg.c_str(), msg.size());
}

//function for closing connection
void SerialPort::close_connection()
{
  //close connection
  close(m_serialPortFd);
  m_portOpen = false;
}