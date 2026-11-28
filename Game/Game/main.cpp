#include "MemoryManager.h"
#include "Engine.h"
#include <iostream>
#include "Logger.h"
#include "Profiler.h"



int main(int argc, char* argv[])
{
	SCOPE_TIMER;
	MemoryManager::Get();
	Engine::Get()->Run();
	MemoryManager::Get()->DeInit();
	// DeInit() logger
}

// TODO:
