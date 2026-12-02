#include "MemoryManager.h"
#include "Engine.h"
#include <iostream>
#include "Logger.h"




int main(int argc, char* argv[])
{
	MemoryManager::Get();
	int* leak = static_cast<int*>(MemoryManager::Get()->Allocate(523));
	Engine::Get()->Run();
	MemoryManager::Get()->DeInit();
	// DeInit() logger

	return 0;
}

// TODO:
// sampling profiler **
// memory profiler - move some of MM functionality into profiler *
//		- Where it is stored
//		- How long it exists
//		- Rate of allocation and deallocation
//		- Leaked memory
// make release build work
// 


// Optimisations:
// CleanUpMemoryLeaks() in MM -> call between state changes
//
