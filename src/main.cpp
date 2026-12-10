#include <iostream>
// Provides input and output stream support used for printing status messages.
#include <cstdlib>
// Provides general utilities and process exit support for C++ programs.
#include <string>
// Provides the std::string type used for text and string operations.
#include <cstring>
// Provides C-style string functions and memory operations.
#include <unistd.h>
// Provides POSIX operating system functions such as close().
#include <sys/types.h>
// Provides basic system data types used by socket-related APIs.
#include <sys/socket.h>
// Provides socket creation and network communication functions.
#include <arpa/inet.h>
// Provides Internet address conversion and address format definitions.
#include <netdb.h>
// Provides definitions for network host and service database functions.
#include <thread>

#include <algorithm>
#include <cctype>
#include <unordered_map>
#include <mutex>
#include <chrono>
#include <vector>
std::unordered_map<std::string, std::string> store;
std::unordered_map<std::string, std::vector<std::string>> lists;
std::mutex mapLock;
// stops map from corrupting




void loop(int client_fd)
// we use void here because we arent expecting anything from the function
// we insert client_fd as a int so it recognizes it
{
  char buffer [1024];
// defines buffer and the size in bytes it is
  ssize_t n;
// defines n and ssize is a unsigned int data type
  while(true){
// begin of while loop which is a loop that runs when something is either true or false here we hardcoded it as true
  n = read(client_fd, buffer, sizeof buffer);
// we read the input placed inside the buffer but since n is a int it gives us a number
   if (n <= 0)
// beggining of if statement so only runs if the statement in the () is true
// and we are seeing if n <= 0 because if it doesnt theres an input and if its true either theres no input or client disconnected or error
   {
    break;
  // so we end the loop
   }
  
   std::string data(buffer, n);
// we pull at the string form of the input from the bugger
   std::cout << data;
// we print out to see what it does
   size_t first = data.find("\r\n");
// the find command helps us locate wtvr is in the ""'s
   size_t second = data.find("\r\n", first + 2);
   size_t third = data.find("\r\n", second + 2);
   size_t forth = data.find("\r\n", third + 2);
   size_t fith = data.find("\r\n", forth + 2);
   size_t sixth = data.find("\r\n", fith + 2);
   size_t seventh = data.find("\r\n", sixth + 2); 
   size_t eigth = data.find("\r\n", seventh + 2);
   size_t ninth = data.find("\r\n", eigth + 2); 
   size_t tenth = data.find("\r\n", ninth + 2);
   size_t eleventh = data.find("\r\n", tenth + 2);

      
   std::string command = data.substr(second + 2, third - (second + 2));
// moves to the second plce where \r\n is then teh third place and we know based off of formating in between is the string we want which is the command the user is inputting     
   std::string arg = data.substr(forth + 2, fith - (forth +2));
// same thing as above but this is to fine the argument
   std::string value = data.substr(sixth + 2, seventh - (sixth +2));
// same above but for the value like for GET or SET commands the value they want to place inside the 
   std::string exDec = data.substr(eigth + 2, ninth - (eigth + 2));
// same again as above but we find a 4th argument which here we assume is the time of the expiry


   int count = std::stoi(data.substr(1,first -1));
// this is to find how many arguments there are after the * found in a bulk string so we can determine to even check for the 4th above argument of a expiry

   std::transform
   (
    command.begin(),
    command.end(),
    command.begin(),
    [](unsigned char c)
    {
      return std::toupper(c);
    }
  );
// fully upercases the "command" argument so nomatter how the user inputs it, our code can read and understand it
// this starts at the beginning of the string then marks the end then with every run it iterates through with a pointer and chnanges ea char
  std::transform(exDec.begin(), exDec.end(), exDec.begin(),
    [](unsigned char c) { return std::toupper(c); });
// this does the same as above but for the 3rd argument of an expiry or anythying else
  if (command == "PING")
    {
      write(client_fd, "+PONG\r\n",strlen("+PONG\r\n"));
    // we use write for the output into c as std::cout is a cpp convention
    // so we first have to inport the client's file descriptor, then we have to write out the PONG as a simple string then the length of it removing the \0 end descriptor (strlen does it)
    }
// just responds PONG if we get a PING response
  else if(command == "ECHO")
    {
      std::string reply = "$" + std::to_string(arg.size()) + "\r\n" + arg + "\r\n";
    // if its echo we have to take the arg defined above and turn it into a bulk string
    // again we are using this because echo means to send back what I sent in but since we are using cpp we basically take the c convert to c++ to use then to output bring back to c++
      write(client_fd, reply.c_str(), reply.size());
    // seen as this step
     // bulk string input looks like this -> $<len>\r\n<arg>\r\n
    }

  else if (command == "SET")
    {
      {
        std::lock_guard<std::mutex> guard(mapLock);
        // locks the hash so that we cant overwrite it if multiple clients try to run against it at the same time and auto unlocks at end of function
        store[arg] = value;
        // arg holds the key and value is the 3rd argument so we are just declaring a new map
      }
    write(client_fd, "+OK\r\n", strlen("+OK\r\n"));
   // if it goes through then codecrafters wants to indicate it by sending "OK" again we do this with a simple string
    if (count > 3)
   // we check if count declared above is greater then 3 this shows if theres a 3rd argument which we now assume is expiry
    {
      long long amount = std::stoll(data.substr(tenth + 2, eleventh - (tenth + 2)));
     // comverts the string into a long long int type so we can the info from the bulk string as a int for the expiry duration
        if (exDec == "EX")
        {
          std::thread timer([arg, amount]()
            {
        // creates a thread timer which will pause this part of the code 
        // we have to include arg and amount as thats what we will use to define what stays the same and the duration
                std::this_thread::sleep_for(std::chrono::seconds(amount));
               // creates a time for the amount of seconds defined above and chrono freezes the code
                std::lock_guard<std::mutex> guard(mapLock);
               // this again locks the map so nothing can be overwritten auto unlocks at end of function
                store.erase(arg);
               // fully deletes the map named what we defined earlier
            });
            timer.detach();
          // detaches the thread so it can run concurrently with the rest of the program
        }
        else if (exDec == "PX")
          {
            std::thread timer([arg, amount]()
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(amount));
                // does same as above but for milliseconds
                std::lock_guard<std::mutex> guard(mapLock);
                // locks the map so no more overwritting same as above
                store.erase(arg);
                // then deletes the map just like above
            });
            timer.detach();
          // detaches the thread so it can run concurrently with the rest of the program
          }
    }
}
    
    else if (command == "GET")
    {
        std::lock_guard<std::mutex> guard(mapLock);
      // locks the map just like above
    if (store.find(arg) != store.end())
   // only runs if it finds a map named arg which is defined in the input
      {
        std::string found = store[arg];
      // defines the string found as teh info inside the map
        std::string bulk = "$" + std::to_string(found.size()) + "\r\n" + found + "\r\n";
      // makes a bulk string with the info in the hashmap
        write(client_fd,bulk.c_str() ,bulk.size());
      // outputs the bulk string 
      }
    else 
      {
        write(client_fd, "$-1\r\n", strlen("$-1\r\n"));  
      // outputs a bulk null    
      } 
    }

    else if (command == "RPUSH")
      {

      std::lock_guard<std::mutex> guard(mapLock);

      for (size_t i = 1 ; i < value.size(); ++i)
      // iterates through every argument after the key so all the elements in the list 
        {
        lists[arg].push_back(value);
        // finds the list or creates one if its new
        }
       long long integer = lists[value].size();
       // number of elements now in the list
       std::string resp = ":" + std::to_string(integer) + "\r\n";
       // creates a resp integer reply
       write(client_fd, resp.c_str() ,resp.size());
       // prints said reply
      }

  }
      close(client_fd);
    // disconnects all client and users
  }


int main(int argc, char **argv) {
// Defines the program entry point and receives command-line arguments.
  // Flush after every std::cout / std::cerr
  std::cout << std::unitbuf;
// Makes standard output display messages immediately instead of buffering them.
  std::cerr << std::unitbuf;
// Makes standard error display messages immediately instead of buffering them.
  
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
// Creates an IPv4 TCP socket and stores its file descriptor.
  if (server_fd < 0) {
// Checks whether socket creation failed.
   std::cerr << "Failed to create server socket\n";
// Reports a socket creation error to standard error.
   return 1;
// Stops the program with a failure status because the socket is unavailable.

  }
// Ends the socket creation error-handling block.
  
  // Since the tester restarts your program quite often, setting SO_REUSEADDR
  // ensures that we don't run into 'Address already in use' errors
  int reuse = 1;
// Creates a flag whose enabled value is used by setsockopt().
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
// Configures address reuse and checks whether the configuration failed.
    std::cerr << "setsockopt failed\n";
// Reports that the socket option could not be configured.
    return 1;
// Stops the program with a failure status after the setsockopt error.
  }
// Ends the socket option error-handling block.
  
  struct sockaddr_in server_addr;
// Declares a structure that stores the server's IPv4 address information.
  server_addr.sin_family = AF_INET;
// Specifies that the address structure uses IPv4 addressing.
  server_addr.sin_addr.s_addr = INADDR_ANY;
// Allows the server to accept connections on any local network interface.
  server_addr.sin_port = htons(6379);
// Converts port 6379 from host byte order to network byte order.
  
  if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) != 0) {
// Associates the socket with the configured IPv4 address and port, then checks for failure.
    std::cerr << "Failed to bind to port 6379\n";
// Reports that the server could not reserve port 6379.
    return 1;
// Stops the program with a failure status after the bind error.
  }
// Ends the bind error-handling block.
  
  int connection_backlog = 5;
// Sets the maximum number of pending connections the listen queue can hold.
  if (listen(server_fd, connection_backlog) != 0) {
// Starts listening for connections and checks whether listening failed.
    std::cerr << "listen failed\n";
// Reports that the socket could not enter listening mode.
    return 1;
// Stops the program with a failure status after the listen error.
  }
// Ends the listen error-handling block.
  
  struct sockaddr_in client_addr;
// Declares storage for address information about a connecting client.
  int client_addr_len = sizeof(client_addr);
// Stores the size of the client address structure for accept().
  std::cout << "Waiting for a client to connect...\n";
// Prints a message indicating that the server is ready to wait for a client.

  // You can use print statements as follows for debugging, they'll be visible when running tests.
  std::cout << "Logs from your program will appear here!\n";
// Demonstrates a status message that can help with debugging.

  // Uncomment the code below to pass the first stage
  
int client_fd;
// delcares it obv
while(true)
{
  client_fd = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &client_addr_len);
// defines the client_fd to check when a user connects or not 

  if (client_fd < 0)
  // since client_fd is a int if its bigger then 0 someone connected and if not something when wrong or bro disconnected
  {
    std::cout << "Client Failed to connect\n";
    continue;
  }

  std::cout << "Client Connected \n";

  std::thread t(loop, client_fd);
  t.detach();
// a thread that runs concurrently so that it can check for any new clients about to join with any new inputs so its not static and we an have multiple users
};
// Reports that a client connection was successfully received.



// Responds to the PING command with a PONG message, indicating the server is alive.
  close(server_fd);
// Closes the listening socket and releases its resources.

  return 0;
// Ends the program successfully with exit status zero.
}
// Ends the main function definition.
