#include "MemoryManager.h"
#include "Engine.h"
#include <iostream>
#include "Logger.h"



int main(int argc, char* argv[])
{
	MemoryManager::Get();
	Engine::Get()->Run();
	MemoryManager::Get()->DeInit();
	// DeInit() logger

	return 0;
}

// TODO:
// sampling profiler **
// smoothed FPS counter
// memory profiler - move some of MM functionality into profiler *
//		- Where it is stored
//		- How long it exists
class Timer;
//		- Rate of allocation and deallocation
//		- Leaked memory
// make release build work
// 

