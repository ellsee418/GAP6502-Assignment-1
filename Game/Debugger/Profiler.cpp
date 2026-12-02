#include "Profiler.h"

Profiler* Profiler::sInstance = nullptr;
Profiler::nanoMultiMap* Profiler::m_funcMap = nullptr;


Profiler::Profiler()
{
	Init();
}

void Profiler::Init()
{
	m_funcMap = new nanoMultiMap();
}

void Profiler::LogFunctionMap()
{
	if (m_funcMap->empty()) return;
	LOGC(SYSTEM, "[Profiler] Logging functions measured with ScopeTimer:\n");
	m_funcMap->insert({ "end", nano(0)});// to make loop work

	std::string lastKey = "";
	size_t count = 0;
	nano amount = nano(0);
	nano high = nano(0), low = nano(INT_MAX);
	using pair = const std::pair<const char*, nano>&;
	for (pair it : *m_funcMap)
	{
		if (lastKey == "") lastKey = it.first;
		if (lastKey != it.first)
		{
			nano average = amount / count;

			IMLOGA("func.log", INFO, "'%s' Freq: %d. Duration: High: %d ns Low: %d ns Average: %d ns. "
				, lastKey.c_str(), count, high.count(), low.count(), average.count());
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

void Profiler::LogFrameStats()
{
	(m_frameData == 0.f) ?
			IMLOGA("FPS.log", ERR, "FPS Counter not initialised. ") 
		:	IMLOGA("FPS.log", INFO, "High: %i Low: %i Average: %i ", 
					(int)m_frameData.high, (int)m_frameData.low, (int)m_frameData.average);
}

void Profiler::DeInit()
{
	LogFrameStats();
	LogFunctionMap();
	delete m_funcMap;
	delete sInstance;
}

Profiler* Profiler::Get()
{
	if (!sInstance)
		sInstance = new Profiler();
	return sInstance;
}

void Profiler::AddFrameData(const FPS_Data& frameStats)
{
	m_frameData = frameStats;
}

void Profiler::AddFuncToMap(const char* funcName, const nano& lifetime)
{
	m_funcMap->insert({funcName, lifetime});
}


