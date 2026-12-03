#pragma once
#include "Logger.h"
#include <unordered_map>// profiler
#include <chrono>
#include "dtl.hpp"
using nano = std::chrono::nanoseconds;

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
		float high = 0.f;
		float low = 0.f;
		float average = 0.f;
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

	using nanoMultiMap = std::unordered_multimap<const char*, nano, std::hash<const char*>, std::equal_to<const char*>, dtl::alloc<std::pair<const char* const, nano>>>;
	static nanoMultiMap* m_funcMap;
	FPS_Data m_frameData;
};




//https://stackoverflow.com/questions/700097/memory-allocation-profiling-in-c
// add as base class to any object for instance stats
// maybe should be in its own file
template<class T>
class InstanceCount
{
#ifdef _DEBUG
	static int s_currentInstanceCount;
	static int s_totalInstanceCount;
	static bool s_hasPrinted;
#endif
public:
#ifdef _DEBUG
	InstanceCount() { s_currentInstanceCount++; s_totalInstanceCount++;  }
	~InstanceCount() { s_currentInstanceCount--; }
#endif
	static void Reset()
	{
#ifdef _DEBUG

		s_currentInstanceCount = 0;
		s_totalInstanceCount = 0;
		s_hasPrinted = false;
#endif
	}
	
	static void PrintCurrent()
	{
#ifdef _DEBUG
		LOGA(INFO, "%d current instances of %s, %d bytes each.\n", s_currentInstanceCount, typeid(T).name(), sizeof(T));
#endif
	}
	static void PrintTotal()
	{
#ifdef _DEBUG
		if (s_hasPrinted) return;

		IMLOGA("instanceCount.log", SYSTEM, " %d total instances of %s, %d bytes total. ", s_totalInstanceCount, typeid(T).name(), (sizeof(T) * s_totalInstanceCount));
		s_hasPrinted = true;
#endif
	}
};

#ifdef _DEBUG
template<class T>
int InstanceCount<T>::s_currentInstanceCount = 0;
template<class T>
int InstanceCount<T>::s_totalInstanceCount = 0;
template<class T>
bool InstanceCount<T>::s_hasPrinted = false;
#endif

