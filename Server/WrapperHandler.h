#pragma once
class WrapperHandler
{
};

//Wrapperhandler will handle raw data from the TCP connection and unprocessed data from the screenn.
///It then packages and sends it down the TCP connection port
//"<" Start of string, 
//">" End of string,
//if the message buffer is longer than DEFAULT_BUFLEN characters, automatically discard the buffer and keep client connected
//print each <> as a separate line 
//buffer will wait till > is declared
//buffer will only record characters inside the <>
//check for a > before buffer length

//Steps:
//Recieve message
//append with buffer
// Find <, if none discard everything
//Discard everything before 
//Find >, wait for recv if none
//if no > and exceeds buffer limit discard everything
//record chars inside <>
//remove <word>
//send message
//back to <
