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
std::unordered_map<std::string, std::string> store;
std::mutex mapLock;
// stops map from corrupting




void loop(int client_fd)
// we use void here because we arent expecting anything from the function
// we insert client_fd as a int so it recognizes it
{
  char buffer [1024];
  ssize_t n;



  while(true){
  
  n = read(client_fd, buffer, sizeof buffer);

   if (n <= 0)
   {
    break;
   }
  
   std::string data(buffer, n);
   // pull out command name but it will be in a 
   std::cout << data;
   
   size_t first = data.find("\r\n");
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
        std::string arg = data.substr(forth + 2, fith - (forth +2));
      std::string value = data.substr(sixth + 2, seventh - (sixth +2));
     std::string exDec = data.substr(eigth + 2, ninth - (eigth + 2));



     int count = std::stoi(data.substr(1,first -1));


   // upercase it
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
  std::transform(exDec.begin(), exDec.end(), exDec.begin(),
    [](unsigned char c) { return std::toupper(c); });

 

  if (command == "PING")
    {
      write(client_fd, "+PONG\r\n",strlen("+PONG\r\n"));
    }
  else if(command == "ECHO")
    {
       

      // pull out argument

      std::string reply = "$" + std::to_string(arg.size()) + "\r\n" + arg + "\r\n";

      write(client_fd, reply.c_str(), reply.size());

     // input in $<len>\r\n<arg>\r\n
    }

    

else if (command == "SET")
{
    {
        std::lock_guard<std::mutex> guard(mapLock);
        store[arg] = value;
    }
    write(client_fd, "+OK\r\n", strlen("+OK\r\n"));

    if (count > 3)
    {
        long long amount = std::stoll(data.substr(tenth + 2, eleventh - (tenth + 2)));

        if (exDec == "EX")
        {
            std::thread timer([arg, amount]()
            {
                std::this_thread::sleep_for(std::chrono::seconds(amount));
                std::lock_guard<std::mutex> guard(mapLock);
                store.erase(arg);
            });
            timer.detach();
        }
        else if (exDec == "PX")
        {
            std::thread timer([arg, amount]()
            {
                std::this_thread::sleep_for(std::chrono::milliseconds(amount));
                std::lock_guard<std::mutex> guard(mapLock);
                store.erase(arg);
            });
            timer.detach();
        }
    }
}
      // then we place its value as the argument sent in by the client
    

    else if (command == "GET")
    {

        std::lock_guard<std::mutex> guard(mapLock);
    if (store.find(arg) != store.end())
      {
        std::string found = store[arg];
      std::string bulk = "$" + std::to_string(found.size()) + "\r\n" + found + "\r\n";
        write(client_fd,bulk.c_str() ,bulk.size());
      }
      else 
      {
write(client_fd, "$-1\r\n", strlen("$-1\r\n"));      }
      // we check for the database for a key that matches the argument sent by user
      // then we write the value it has or we could std::cout it
    };

    


  }
      close(client_fd);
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

while(true)
{
  client_fd = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &client_addr_len);

  if (client_fd < 0)
  {
    std::cout << "Client Failed to connect\n";
    continue;
  }

  std::cout << "Client Connected \n";

  std::thread t(loop, client_fd);
  t.detach();
};
// Reports that a client connection was successfully received.



// Responds to the PING command with a PONG message, indicating the server is alive.
  close(server_fd);
// Closes the listening socket and releases its resources.

  return 0;
// Ends the program successfully with exit status zero.
}
// Ends the main function definition.
