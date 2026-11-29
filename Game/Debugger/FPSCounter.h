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
	static void Update();
private:
	static Timer* m_timer;
	static float m_FPS;
	static bool b_render;
protected:

};

