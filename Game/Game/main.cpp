#include "MemoryManager.h"
#include "Engine.h"
#include "Logger.h"


int main(int argc, char* argv[])
{
	common::MakeFolders();
	MemoryManager::Get();
	int* leak = static_cast<int*>(MemoryManager::Get()->Allocate(129));// intential leak to track MM cleanup
	Engine::Get()->Run();
	MemoryManager::Get()->DeInit();

	return 0;
}
