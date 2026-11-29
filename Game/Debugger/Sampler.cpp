#include "Sampler.h"
#include "Timer.h"

Sampler::Sampler()
	: m_thread(nullptr), m_timer(nullptr), m_sampleCooldown(.5f)
{
	//m_thread = new std::thread(ThreadCallback);
	m_timer = new Timer();
}

Sampler::~Sampler()
{
	delete m_timer;
	delete m_thread;
}

void Sampler::ThreadCallback()
{
	if (m_timer->GetTotalTime() >= m_sampleCooldown)
	{
		// sample
		m_timer->Reset();
	}
}

void Sampler::TakeSample()
{
	
}
