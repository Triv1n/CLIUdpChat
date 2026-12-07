# CLIUdpChat
A small UDP chat in linux terminal
To run the chat, you need to compile the udp.c file using the following command: gcc udp.c -o udp -pthread. Then, using ./udp, pass two arguments: your port for receiving packets and the recipient's port to send packets to, for example ./udp 9002 9001. Inside the program, enter your nickname and you can start chatting (type /exit to quit). It works only on a local network and is just a toy project.
