#include "TCPHandler.h"
#include "TextHandler.h"



int main()
{
	TCPHandler handler;


	bool success = handler.Start();
	if (!success) {
		return -1;
	}

	while (handler.IsRunning()) {
		handler.Run();
	}

	handler.End();
	return 0;
}