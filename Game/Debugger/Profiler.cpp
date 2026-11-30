#include "Profiler.h"

Profiler* Profiler::sInstance = nullptr;
std::unordered_multimap<const char*, float>* Profiler::m_funcMap = nullptr;

Profiler::Profiler()
{
	Init();
}

void Profiler::Init()
{
	m_funcMap = new std::unordered_multimap<const char*, float>();
}

void Profiler::LogMap()
{
	using pair = const std::pair<const char*, float>&;

	for (pair it : *m_funcMap)
	{
		std::pair its = m_funcMap->equal_range(it.first);

		if(it == its.end)
	}
		//IMLOGA("func.log", INFO, "Function: '%s()' lasted for: %f seconds.\n ", it.first, it.second);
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

void Profiler::AddFuncToMap(const char* funcName, const float& lifetime)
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

	Profiler::Get()->AddFuncToMap(m_funcName, std::chrono::duration<float>(m_elapsed).count());

	//IMLOGA("calls.log", SYSTEM, "Scope Timer in function '%s()' existed for: %f seconds.",
	//	m_funcName, std::chrono::duration<float>(m_elapsed).count());
}

