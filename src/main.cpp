

#include <iostream>
#include <string>
#include <vector>
using namespace std;
  enum class Command 
  {
      START, 
      STOP,
      PAUSE,
      ECHO,
      EXIT, 
      UNKNOWN
  };

  Command getCommandType (const string& cmd)
  {
      if(cmd == "START") return Command::START;
      if(cmd == "STOP") return Command::STOP;
      if(cmd == "PAUSE") return Command::PAUSE;
      if(cmd == "exit") return Command::EXIT;
      if(cmd == "echo") return Command::ECHO;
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
  string output; 
  // TODO: Uncomment the code below to pass the first stage
 std::getline(std::cin, input);
 int i = 0; 
  for(; i < input.length() && input[i] != ' '; i++)
  {
    output.push_back(input[i]);
  }
  
  
  if( getCommandType(output) == Command::UNKNOWN )
  {
              std::cout << input << ": command not found" << std::endl;

  }
  if(getCommandType(output) == Command::ECHO)
  {
      string remaining_text = input.substr(i + 1);
      cout << remaining_text << "\n";
  }
  if(getCommandType(output) == Command::EXIT)
  {
       break; 
  }

   //std::cout << input << ": command not found" << std::endl;

  }
  return 0; 
}
