#include "ScopeTimer.h"
#include "Profiler.h"

#ifdef _DEBUG

ScopeTimer::ScopeTimer(const char* funcName)
	: m_funcName(funcName), m_elapsed(0)
{
	m_start = std::chrono::high_resolution_clock::now();
}

ScopeTimer::~ScopeTimer()
{
	m_elapsed = std::chrono::high_resolution_clock::now() - m_start;
	Profiler::Get()->AddFuncToMap(m_funcName, std::chrono::duration_cast<std::chrono::nanoseconds>(m_elapsed));
}

#endif
