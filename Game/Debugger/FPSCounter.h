#pragma once
#include "Timer.h"


class FPSCounter
{
public:
    ~FPSCounter();
    static FPSCounter* Get();

    void Init(const unsigned int& frameRate, bool render);
    void DeInit();
    const Timer& GetTimer();
    const bool& ShouldRender();
    const int& GetFPS();
    void Tick();
    void Update();

    FPSCounter(const FPSCounter&) = delete;
    FPSCounter& operator=(const FPSCounter&) = delete;
private:
    FPSCounter();
    static FPSCounter* sInstance;

    Timer* m_timer;
    float m_rawFPS;
    float m_rawFPS_high;
    float m_rawFPS_low;
    float m_smoothFPS;// not implemented
    bool b_render;
    bool b_init;

    int m_totalFrameCounts;
    int m_totalFrames;
    unsigned int m_frameRate;
    int* m_frameTimes;
    int m_frameIdx;
};

