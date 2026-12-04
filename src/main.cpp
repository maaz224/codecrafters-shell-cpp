#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <unistd.h>
#include <ranges>
#include <string_view>
#include <sys/wait.h>
#include <fstream>
using namespace std;
  enum class Command
  {
      START,
      STOP,
      PAUSE,
      ECHO,
      TYPE,
      EXIT,
      PWD,
      CD,
      LS,
      CAT, 
      UNKNOWN
  };

  Command getCommandType (const string& cmd)
  {
      if(cmd == "START") return Command::START;
      if(cmd == "STOP") return Command::STOP;
      if(cmd == "PAUSE") return Command::PAUSE;
      if(cmd == "cat" || " cat") return Command::CAT;
      if(cmd == "pwd" || cmd == " pwd") return Command::PWD;
      if(cmd == "cd" || cmd == " cd") return Command::CD;
      if(cmd =="ls" || cmd == " ls") return Command::LS;
      if(cmd == "exit" || cmd == " exit") return Command::EXIT;
      if(cmd == "echo" || cmd == " echo") return Command::ECHO;
      if(cmd == "type") return Command::TYPE;
        return  Command::UNKNOWN;

  }
bool isExecutable(const std::string&path)
{
  return std::filesystem::exists(path) && std::filesystem::is_regular_file(path) && access(path.c_str(), X_OK) == 0;
}
void stdOut(const string& cleanedInput)
{
  string filename;
  string writeFile; 
   for(int i = 0; i < cleanedInput.length(); i++)
   
    {
      char c = cleanedInput[i];
      if(c == '>' && cleanedInput[i+1] == ' ')
       {
         i = i +2; 
         for(int j = i; j < cleanedInput.length(); j++ )
          {
             filename.push_back(cleanedInput[j]);
          }
       }
    }
    for(int k = 0; k < cleanedInput.length(); k++)
     {
      if(cleanedInput[k] == '>')
       {
          break; 
       }
      else
      { 
       writeFile.push_back(cleanedInput[k]);
      }  
     }
  
  string currentPath = filesystem::current_path().string();
  string currentPathWFile = currentPath + "/" + filename;  
  std::ofstream file(filename);

  if(access(filename.c_str(), R_OK ) == 0 )
  {
     file << writeFile << "\n";
  }
}
vector<string> parseInput(const string& input) {
    vector<string> result;
    string current;
    bool insideSingleQuotes = false;
    bool insideDoubleQuotes = false;
    bool inToken = false; // Handles empty quotes like ''

    for (size_t i = 0; i < input.length(); i++) {
        char c = input[i];
       if(c == '\\' && !insideSingleQuotes && !insideDoubleQuotes && input[i+1] != '\0')
      {
      //pushing the next character actually 
          current.push_back(input[++i]);
          inToken = true; 
      }
       
      else if (c == '\\' && insideDoubleQuotes && (input[i + 1] == '"' || input[i + 1] == '\\' || input[i + 1] == '$' || input[i + 1] == '`')) {
            current.push_back(input[++i]);
            inToken = true;
      }
       else if (c == '\'' && !insideDoubleQuotes) {
            insideSingleQuotes = !insideSingleQuotes;
            inToken = true;
        } 
        else if (c == '"' && !insideSingleQuotes) {
            insideDoubleQuotes = !insideDoubleQuotes;
            inToken = true;
        } 
        else if (c == ' ' && !insideSingleQuotes && !insideDoubleQuotes) {
            if (inToken) {
                result.push_back(current);
                current.clear();
                inToken = false;
            }
        } 
        else {
            current.push_back(c);
            inToken = true;
        }
    }

    if (inToken) {
        result.push_back(current);
    }

    return result;
}
vector<string> splitPathByInput(string &input, char splitter)
{
      vector<std::string> result;
      string current;
      for(int i = 0; i < input.length(); i++)
      {
        if(input[i] == splitter)
        {
          if(!current.empty())
          {
            result.push_back(current);
            current.clear();
          }

        }
        else
          {
            current += input[i];
          }
       
      }
        if(!current.empty())
        {
          result.push_back(current);
        }

      return result; 
}

vector<string> splitPath(string &path)
{
  std::vector<std::string> result;
  std::string current;
      for(size_t i = 0; i < path.length(); i++)
      {
        if(path[i] == ':')
        {
          if(!current.empty())
          {
            result.push_back(current);
            current.clear();
          }

        }
           else
          {
            current += path[i];
          }
       
      }
        if(!current.empty())
        {
          result.push_back(current);
        }

      return result;
}
std::string checkingPathbyCommand(const std::string&path)
{
  const char* enviormentPath = std::getenv("PATH");
  if(enviormentPath == nullptr)
  {
    return "not found";
  }
  //PATH="/usr/bin:/usr/local/bin:$PATH"
  string paths = string(enviormentPath);
  auto dirs = splitPath(paths);
  string candidate;
     for(const string& dir : dirs)
     {
       
      
         candidate = dir + "/" + path;
      if(isExecutable(candidate))
       {
         return candidate;
       }

       }
         return "not found";
     
 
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
 vector<string> result = parseInput(input);
 int i = 0;
  for(; i < input.length() && input[i] != ' '; i++)
  {
    output.push_back(input[i]);
  }
 
 
  if( getCommandType(output) == Command::UNKNOWN )
  { 
    
         string executableByPath = checkingPathbyCommand(result[0]);
         vector<char*> argv; 
         int count = 0; 
         for(int i = 0; i < result.size(); i++)
         {
           argv.push_back(result[i].data());
           count++;
         }
         argv.push_back(nullptr);
      if(isExecutable(executableByPath))
      {
        pid_t pid =fork();
        if(pid == 0)
        {
         execv(executableByPath.c_str(), argv.data());
        }
        else if (pid > 0)
        {
          waitpid(pid, nullptr, 0);
        }

      }
      else
      {
         std::cout << input << ": command not found" << std::endl;
      }
  }
  if(getCommandType(output) == Command::ECHO)
     {
        
        bool isSlashinsideQuotes = false; 
        for(int j = 1; j < result.size(); j++)
            {
        //the result[0] ctonains command echo , like echo hello world result [0] = command, result[1] == hello result[2] == world
                if(j  > 1)
                {
                  cout << ' ';
                }
                
                cout << result[j];

              }
         stdOut(result[1]);
            

              cout << "\n";   
      }
    if(getCommandType(output) == Command::CAT)
    {
         string executableByPath = checkingPathbyCommand(result[2]);
     
          if (executableByPath == "not found") 
           {
            cout << result[0]; 
            cout << result[1]; 
             cout << result[2]; 
              cout << ": not found\n";
            
           }              
          else 
           {
            cout << result[2] << " is " << executableByPath << '\n';
           }

    }
    if(getCommandType(output) == Command::LS)
    {
      if(access(result[2].c_str(), R_OK) == 0)
      {
        
      }
      else
      {
        cout << "this does not work\n ";
        cout << result[2];  
      }
    }
  if(getCommandType(output) == Command::PWD)
    {
      cout << filesystem::current_path().string() << std::endl;;
    }
  if(getCommandType(output) == Command::CD)
    {
      string remaining_text = input.substr(i + 1); 
      string oldPath = std::getenv("HOME");
       if(remaining_text == "~")
      {
         filesystem::current_path(oldPath);
   
      }
      else if(filesystem::is_directory(remaining_text))
      {
        filesystem::current_path(remaining_text);
      
      }
      else
      {
        cout << output << ": " << remaining_text << ":"<< " No such file or directory" << std::endl;; 
      }
    }
  if(getCommandType(output) == Command::TYPE)
  {
      string remaining_text = input.substr(i + 1);
      if(getCommandType(remaining_text) == Command::ECHO)
      {
   
        cout << remaining_text << " is a shell builtin" << std::endl;;
      }
       if(getCommandType(remaining_text) == Command::PWD)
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
        
         string executableByPath = checkingPathbyCommand(remaining_text);
     
          if (executableByPath == "not found") 
           {
             cout << remaining_text << ": not found\n"; 
           }              
          else 
           {
            cout << remaining_text << " is " << executableByPath << '\n';
           }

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
