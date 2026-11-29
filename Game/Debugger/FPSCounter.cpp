#include "FPSCounter.h"
#include "Logger.h"


Timer* FPSCounter::m_timer = nullptr;
float FPSCounter::s_FPS = 0;
float FPSCounter::s_FPS_high = 0;
float FPSCounter::s_FPS_low = INT_MAX;// just needs to be super high
bool FPSCounter::b_render = false;
bool FPSCounter::b_init = false;
int FPSCounter::s_totalFrameCounts = 0;
int FPSCounter::s_totalFrames = 0;

FPSCounter::FPSCounter()
{
}

FPSCounter::~FPSCounter()
{
}

void FPSCounter::Init(bool render)
{
	b_render = render;
	b_init = false;
	m_timer = new Timer();
}

void FPSCounter::DeInit()
{
	if (!b_init)
	{
		IMLOGA("FPS.log", ERR, "FPS Counter not initialised. ");
		delete m_timer;
		return;
	}

	int averageFPS = static_cast<int>(s_totalFrames / s_totalFrameCounts);
	IMLOGA("FPS.log", INFO, "High: %i Low: %i Average: %i", (int)s_FPS_high, (int)s_FPS_low, averageFPS);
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
	return s_FPS;
}

void FPSCounter::Tick()
{
	m_timer->Tick();
	s_totalFrameCounts++;
	s_totalFrames += s_FPS;
}

void FPSCounter::Update()
{
	if (m_timer->GetTotalTime() < 2.f)// give some leeway for init - avoid outlier values
	{
		m_timer->Tick();
		return;
	}
	b_init = true;

	s_FPS = 1 / m_timer->GetDeltaTime();// in seconds - not smoothed
	if (s_FPS > s_FPS_high) s_FPS_high = s_FPS;
	if (s_FPS < s_FPS_low) s_FPS_low = s_FPS;

	Tick();
}
