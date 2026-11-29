#pragma once
#include <thread>

class Timer;
class Sampler
{
public:
	Sampler();
	~Sampler();

protected:

private:
	std::thread* m_thread;
	Timer* m_timer;
	const float m_sampleCooldown;

	void ThreadCallback();
	void TakeSample();
};
