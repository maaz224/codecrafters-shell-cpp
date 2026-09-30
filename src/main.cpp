

#include <iostream>
#include <string>
#include <vector>
using namespace std;
  enum class Command 
  {
      START, 
      STOP,
      PAUSE,
      EXIT, 
      UNKNOWN
  };

  Command getCommandType (const string& cmd)
  {
      if(cmd == "START") return Command::START;
      if(cmd == "STOP") return Command::STOP;
      if(cmd == "PAUSE") return Command::PAUSE;
      if(cmd == "exit" || "EXIT") return Command::EXIT;
      return  Command::UNKNOWN; 

  }
int main() {

  // Flush after every std::cout / std:cerr
 
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  while(true)
  {
  std::cout << "$ ";
  string input;
  // TODO: Uncomment the code below to pass the first stage
 std::getline(std::cin, input);
  
  
  
  //if( getCommandType(input) == Command::UNKNOWN )
  //{
              //std::cout << input << ": command not found" << std::endl;

  //}
  if(getCommandType(input) == Command::EXIT)
  {
       break; 
  }
   std::cout << input << ": command not found" << std::endl;

  }
  return 0; 
}
