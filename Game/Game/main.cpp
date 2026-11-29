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
// sampling profiler man u spent 3 hours on logger again bro smh