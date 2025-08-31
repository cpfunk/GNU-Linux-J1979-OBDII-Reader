#ifndef CURSES_CONTROLS_H_
#define CURSES_CONTROLS_H_

#include <unordered_map>

class cursesControls
{
  public:
  //function for initializing curses
  void start_curses();

  void add_control();

  //function for ending curses
  void end_curses();
};

class cursesControl
{
  private:
  std::string m_typename;
}


#endif // !CURSES_CONTROLS_H_
