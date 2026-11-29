#include "Profiler.h"






ScopeTimer::ScopeTimer(const char* func)
	: m_func(func), m_elapsed(0)
{
	m_start = std::chrono::high_resolution_clock::now();
}

ScopeTimer::~ScopeTimer()
{
	m_elapsed = std::chrono::high_resolution_clock::now() - m_start;
	LOGA(SYSTEM, "Scope Timer in function '%s()' existed for: %f seconds.",
		m_func, std::chrono::duration<float>(m_elapsed).count());
}
