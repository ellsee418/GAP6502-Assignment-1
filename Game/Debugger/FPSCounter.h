#pragma once
#include "Timer.h"


static class FPSCounter
{
public:
	FPSCounter();
	~FPSCounter();

	static void Init(bool render);
	static void DeInit();
	static const Timer& GetTimer();
	static const bool& ShouldRender();
	static const int& GetFPS();
	static void Tick();
	static void Update();
private:
	static Timer* m_timer;
	static float s_FPS;
	static float s_FPS_high;
	static float s_FPS_low;
	static bool b_render;
	static bool b_init;

	static int s_totalFrameCounts;
	static int s_totalFrames;
protected:

};

