#include "MemoryManager.h"
#include "Engine.h"
#include <iostream>
#include "Logger.h"



int main(int argc, char* argv[])
{
	MemoryManager::Get();
	LOGC(INFO,"");
	int var = 4;
	IMLOGA("michael.txt", WARNING, "who is mikal %d wooo.\n", var);
	IMLOGA("michael.txt", WARNING, "balls %d", var + 1);

	Engine::Get()->Run();
	MemoryManager::Get()->DeInit();
	// DeInit() logger
}

// TODO:
