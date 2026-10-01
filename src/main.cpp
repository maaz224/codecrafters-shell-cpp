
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
      TYPE,
      EXIT, 
      UNKNOWN
  };
enum class Path
{
  EXECUTABLE 
};

  Command getCommandType (const string& cmd)
  {
      if(cmd == "START") return Command::START;
      if(cmd == "STOP") return Command::STOP;
      if(cmd == "PAUSE") return Command::PAUSE;
      if(cmd == "exit" || cmd == " exit") return Command::EXIT;
      if(cmd == "echo" || cmd == " echo") return Command::ECHO;
      if(cmd == "type") return Command::TYPE;
        return  Command::UNKNOWN; 

  }

Path getPathExecutable(const string& path)
{
    //implement a file search 
    //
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
if(getCommandType(output) == Command::TYPE)
  {
      string remaining_text = input.substr(i + 1);
      if(getCommandType(remaining_text) == Command::ECHO)
      {
    
        cout << remaining_text << " is a shell builtin" << std::endl;;
      }
       if(getCommandType(remaining_text) == Command::EXIT)
      {
    
        cout << remaining_text << " is a shell builtin" << std::endl;;
      }
      if(getCommandType(remaining_text) == Command::TYPE)
      {
    
        cout << remaining_text << " is a shell builtin" << std::endl;;
      }
      if( getCommandType(remaining_text) == Command::UNKNOWN )
      {
        cout << remaining_text << ": not found" << std::endl;

      }

  }
  if(getCommandType(output) == Command::EXIT)
  {
       break; 
  }

   //std::cout << input << ": command not found" << std::endl;

  }
  return 0; 
}
