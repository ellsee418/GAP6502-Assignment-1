#include "MemoryManager.h"
#include "Engine.h"
#include <iostream>
#include "Logger.h"




int main(int argc, char* argv[])
{
	MemoryManager::Get();
	//int* leak = static_cast<int*>(MemoryManager::Get()->Allocate(129));// intential leak to track MM cleanup
	Engine::Get()->Run();
	MemoryManager::Get()->DeInit();
	// DeInit() logger

	return 0;
}

// TODO:
// memory profiler - move some of MM functionality into profiler *
//		- Where it is stored
//		- How long it exists
//		- Rate of allocation and deallocation
//		- Leaked memory
// make release build work
// 
// de/allocation size in bytes


// Optimisations:
// CleanUpMemoryLeaks() in MM 

//report:
/*
- i saw that RenderGame was by far the longest to execute. i refactored the text objs into members and stored entity shapes
	as their own members. this managed to bring down the highs but not the lows or average. from this i inferred that the bottleneck
	is else where. i wonder where man fuck.
- handle entities was called as often as RenderGame so i looked there first and optimised the collisions checks to not double check pairs but this didnt affect RenderGame.
- Game::Update has same frequency so i look there now
- HandleGameState refactored so memory is not allocated everytime and it did bring down the time slightly so that will do ig
- memory leak cleanup for MM reset/deinit 
*/
