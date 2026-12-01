#include "FPSCounter.h"
#include "Logger.h"

FPSCounter* FPSCounter::sInstance = nullptr;

FPSCounter* FPSCounter::Get()
{
    if (!sInstance) sInstance = new FPSCounter();
    return sInstance;
}

FPSCounter::FPSCounter()
    : m_timer(nullptr),m_rawFPS(0.f), m_rawFPS_high(0.f), m_rawFPS_low(INT_MAX), m_smoothFPS(0.f), b_render(false),
    b_init(false), m_totalFrameCounts(0), m_totalFrames(0),  m_frameTimes(nullptr),  m_frameIdx(0), m_frameRate(0)
{
}

FPSCounter::~FPSCounter()
{
}

void FPSCounter::Init(const unsigned int& fpsCap, bool render)
{
    m_frameRate = fpsCap;
    m_frameTimes = new int[m_frameRate / 2];
    b_render = render;
    b_init = false;
    m_timer = new Timer();
}

void FPSCounter::DeInit()
{
    if (!b_init)
    {
        IMLOGA("FPS.log", ERR, "FPS Counter not initialised. ");
    }
    else
    {
        int averageFPS = static_cast<int>(m_totalFrames / m_totalFrameCounts);
        IMLOGA("FPS.log", INFO, "High: %i Low: %i Average: %i", (int)m_rawFPS_high, (int)m_rawFPS_low, averageFPS);
    }

    delete[] m_frameTimes;
    delete m_timer;
    delete sInstance;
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
    return (int)m_rawFPS;
}

void FPSCounter::Tick()
{
    m_timer->Tick();
    m_totalFrameCounts++;
    m_totalFrames += m_rawFPS;
}

void FPSCounter::Update()
{
    if (m_timer->GetTotalTime() < 2.f)// give some leeway for init - avoid outlier values
    {
        m_timer->Tick();
        return;
    }
    b_init = true;

    m_rawFPS = 1 / m_timer->GetDeltaTime();// in seconds - raw fps
    if (m_rawFPS > m_rawFPS_high) m_rawFPS_high = m_rawFPS;
    if (m_rawFPS < m_rawFPS_low) m_rawFPS_low = m_rawFPS;

    Tick();
}
