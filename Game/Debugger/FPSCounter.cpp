#include "FPSCounter.h"
#include "Logger.h"


Timer* FPSCounter::m_timer = nullptr;
float FPSCounter::m_FPS = 0;
bool FPSCounter::b_render = false;

FPSCounter::FPSCounter()
{
}

FPSCounter::~FPSCounter()
{
}

void FPSCounter::Init(bool render)
{
	b_render = render;
	m_timer = new Timer();
}

void FPSCounter::DeInit()
{
	delete m_timer;
}

const Timer& FPSCounter::GetTimer()
{
	return *m_timer;
}

const bool& FPSCounter::ShouldRender() 
{
	return b_render;
}

const int& FPSCounter::GetFPS()
{
	return m_FPS;
}

void FPSCounter::Update()
{
	if(m_timer->GetTotalTime() > 0)
		m_FPS = 1 / m_timer->GetDeltaTime();// in seconds
	m_timer->Tick();
}
