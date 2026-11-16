#pragma once
class TCPHandler
{
};

//TCPHandler main purpose is to provide the main loop for listening to the TCP channel and is in charge of actually sending the message out
//main should only need to call the TCP Handler to handler anything related to Winsock
//Only recieves and sends data