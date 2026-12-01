#pragma once
#include "Logger.h"
#include <unordered_map>// profiler
#include <chrono>// scopetimer


// make this the controller for the other classes
class Profiler
{
	struct FPS_Data;
public:
	~Profiler() = default;
	void DeInit();

	static Profiler* Get();
	void AddFuncToMap(const char* funcName, const std::chrono::nanoseconds& lifetime);
	void AddFrameData(const FPS_Data& frameData);
	

	Profiler(Profiler& other) = delete;
	void operator=(const Profiler&) = delete;
protected:
	Profiler();
	static Profiler* sInstance;
private:
	struct FPS_Data
	{
		float high = 0;
		float low = 0;
		float average = 0;
		bool operator==(const float& n)
		{
			return (high == n &&
					low == n &&
					average == n);
		}
	};

	void Init();
	void LogFunctionMap();
	void LogFrameStats();

	static std::unordered_multimap<const char*, std::chrono::nanoseconds>* m_funcMap;
	FPS_Data m_frameData;
};


// instrumental
class ScopeTimer
{
#define _SCOPE_TIMER ScopeTimer st_##__LINE__(__func__)// st_##__LINE__ -> name based on line num to ensure different names.
public:
	ScopeTimer(const char* func);
	~ScopeTimer();
private:
	const char* m_funcName;
	std::chrono::time_point<std::chrono::high_resolution_clock> m_start;
	std::chrono::high_resolution_clock::duration m_elapsed;
};

//https://stackoverflow.com/questions/700097/memory-allocation-profiling-in-c
// add as base class to any object for instance stats
// maybe should be in its own file
template<class T>
class InstanceCount
{
	static int s_currentInstanceCount;
	static int s_totalInstanceCount;
	static bool s_hasPrinted;
public:
	InstanceCount() { s_currentInstanceCount++; s_totalInstanceCount++;  }
	~InstanceCount() { s_currentInstanceCount--; }
	static void Reset()
	{
		s_currentInstanceCount = 0;
		s_totalInstanceCount = 0;
		s_hasPrinted = false;
	}
	
	static void PrintCurrent()
	{
		LOGA(INFO, "%d current instances of %s, %d bytes each.\n", s_currentInstanceCount, typeid(T).name(), sizeof(T));
	}
	static void PrintTotal()
	{
		if (s_hasPrinted) return;

		IMLOGA("instanceCount.log", SYSTEM, " %d total instances of %s, %d bytes total. ", s_totalInstanceCount, typeid(T).name(), (sizeof(T) * s_totalInstanceCount));
		s_hasPrinted = true;
	}
};

template<class T>
int InstanceCount<T>::s_currentInstanceCount = 0;
template<class T>
int InstanceCount<T>::s_totalInstanceCount = 0;
template<class T>
bool InstanceCount<T>::s_hasPrinted = false;

