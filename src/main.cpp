
#include <iostream>
#include <string>
#include <vector>
using namespace std;
  enum class Command 
  {
      START, 
      STOP,
      PAUSE,
      UNKNOWN
  };

  Command getCommandType (const string& cmd)
  {
      if(cmd == "START") return Command::START;
      if(cmd == "STOP") return Command::STOP;
      if(cmd == "PAUSE") return Command::PAUSE;
      return  Command::UNKNOWN; 

  }
int main() {

  // Flush after every std::cout / std:cerr
 
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  //std::cout << "$ ";
  string input;
  // TODO: Uncomment the code below to pass the first stage
  std::cin >> input;
  while(!input.empty())
  {
  std::cout << "$ ";
  if( getCommandType(input) == Command::UNKNOWN )
  {
    std::cout << input<< ": command not found";
  }

  }
 
}
