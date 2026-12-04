#include "Math.hpp"
#include "Engine.h"
#include "Renderer.h"
#include "EventManager.h"
#include "Game.h"
#include "Menu.h"
#include "GameOver.h"
#include "Logger.h"

//only for DeInit()
#include "FPSCounter.h"
#include "UIManager.h"
#include "InputManager.h"
#include "Profiler.h"
#include "ScopeTimer.h"

Engine* Engine::sInstance = nullptr;

Engine::Engine() 
	: m_gameState(new Menu)
{
	LOGA(SYSTEM, "[Engine] Created Instance.");
	InitRand();
	FPSCounter::Get()->Init(common::FRAME_RATE, true);
	Profiler::Get();
	m_gameState->Enter();
}

Engine::~Engine()
{
}

bool Engine::HandleGameState()
{
	_SCOPE_TIMER;
	StateResult currentState = m_gameState->Update();
	ChangeState(currentState);

	return m_endGame;
}

void Engine::ChangeState(const StateResult& state)
{
	_SCOPE_TIMER;
	if (state == StateResult::EStateContinue) return;

	// temp == m_gameState -> quit leads to ~Engine where m_gameState is freed. temp is only in this scope
	IState* temp = m_gameState;// dont want this if quit - not called too often though, shouldnt matter too much
	m_gameState->Exit();

	switch (state)
	{
	case StateResult::EStateQuit:
		m_endGame = true;
		return;
	case StateResult::EStateGame:
		m_gameState = new Game;
		break;
	case StateResult::EStateMenu:
		m_gameState = new Menu;
		break;
	case StateResult::EStateGameOver:
		m_gameState = new GameOver;
		break;
	}
	m_gameState->Enter();

	if (temp) delete temp;
}

Engine* Engine::Get()
{
	if (!sInstance) sInstance = new Engine();
	return sInstance;
}

void Engine::Run()
{
	Update();
}

void Engine::DeInit()
{
	// could put somewhere else so Engine doesnt have to include everything?
	UIManager::Get()->DeInit();
	Renderer::Get()->DeInit();
	InputManager::Get()->DeInit();
	FPSCounter::Get()->DeInit();
	Profiler::Get()->DeInit();
	LOGA(SYSTEM, "[Engine] Cleaning up...");
	delete m_gameState;
	delete sInstance;
}

void Engine::Update()
{
	while (!m_endGame)
	{
		if (HandleGameState()) break;
		FPSCounter::Get()->Update();
		m_endGame = EventManager::PollEvents(Renderer::Get()->Window());
	}
	DeInit();
}

