#pragma once
#include <chrono>

// instrumental
class ScopeTimer
{
#ifdef _DEBUG
#define _SCOPE_TIMER ScopeTimer st_##__LINE__(__FUNCSIG__)// st_##__LINE__ -> name based on line num to ensure different names.


public:
	ScopeTimer(const char* func);
	~ScopeTimer();
private:
	const char* m_funcName;
	std::chrono::time_point<std::chrono::high_resolution_clock> m_start;
	std::chrono::high_resolution_clock::duration m_elapsed;
#else
#define _SCOPE_TIMER
#endif
};