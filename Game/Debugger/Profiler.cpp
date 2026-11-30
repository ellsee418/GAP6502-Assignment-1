#include "Profiler.h"
using nano = std::chrono::nanoseconds;

Profiler* Profiler::sInstance = nullptr;
std::unordered_multimap<const char*, nano>* Profiler::m_funcMap = nullptr;


Profiler::Profiler()
{
	Init();
}

void Profiler::Init()
{
	m_funcMap = new std::unordered_multimap<const char*, nano>();
}

void Profiler::LogMap()
{
	m_funcMap->insert({ "end", nano(0)});// to make loop work
	using pair = const std::pair<const char*, nano>&;

	std::string lastKey = "";
	size_t count = 0;
	nano amount = nano(0);
	nano high = nano(0), low = nano(INT_MAX);
	for (pair it : *m_funcMap)
	{
		if (lastKey == "") lastKey = it.first;
		if (lastKey != it.first)
		{
			nano average = amount / count;

			IMLOGA("func.log", INFO, "Function: '%s()' High: %d ns Low: %d ns Average: %d ns.\n ", lastKey.c_str(), high.count(), low.count(), average.count());
			count = 0;
			amount = nano(0);
			high = nano(0);
			low = nano(INT_MAX);
		}

		if (it.second > high) high = it.second;
		if (it.second < low) low = it.second;

		amount += it.second;
		lastKey = it.first;
		count++;
	}
}

void Profiler::DeInit()
{
	LogMap();
	delete m_funcMap;
	delete sInstance;
}

Profiler* Profiler::Get()
{
	if (!sInstance)
		sInstance = new Profiler();
	return sInstance;
}

void Profiler::AddFuncToMap(const char* funcName, const nano& lifetime)
{
	m_funcMap->insert({funcName, lifetime});
}





ScopeTimer::ScopeTimer(const char* funcName)
	: m_funcName(funcName), m_elapsed(0)
{
	m_start = std::chrono::high_resolution_clock::now();
}

ScopeTimer::~ScopeTimer()
{
	m_elapsed = std::chrono::high_resolution_clock::now() - m_start;

	//Profiler::Get()->AddFuncToMap(m_funcName, std::chrono::duration<float>(m_elapsed).count());
	Profiler::Get()->AddFuncToMap(m_funcName, std::chrono::duration_cast<nano>(m_elapsed));

	//IMLOGA("calls.log", SYSTEM, "Scope Timer in function '%s()' existed for: %f seconds.",
	//	m_funcName, std::chrono::duration<float>(m_elapsed).count());
}

