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
	: m_gameState(new Menu), m_currentState(StateResult::EStateMenu)
{
	LOGA(SYSTEM, "[Engine] Created Instance.");
	InitRand();
	FPSCounter::Get()->Init(FRAME_RATE, true);
	Profiler::Get();
	m_gameState->Enter();
}

Engine::~Engine()
{
}

bool Engine::HandleGameState()
{
	_SCOPE_TIMER;
	m_currentState = m_gameState->Update();
	ChangeState();


	return m_endGame;
}

//bool Engine::HandleGameState()
//{
//	_SCOPE_TIMER;
//	StateResult checkState = m_gameState->Update();
//
//	switch (checkState)
//	{
//	case StateResult::EStateContinue:
//		break;
//	case StateResult::EStateGame:
//		ChangeState(new Game);
//		break;
//	case StateResult::EStateMenu:
//		ChangeState(new Menu);
//		break;
//	case StateResult::EStateGameOver:
//		ChangeState(new GameOver);
//		break;
//	case StateResult::EStateQuit:
//		m_endGame = true;
//		break;
//	}
//	return m_endGame;
//}

void Engine::ChangeState()
{
	_SCOPE_TIMER;
	if (m_currentState == StateResult::EStateContinue) return;
	IState* temp = m_gameState;// dont want this if quit - not called too often though, shouldnt matter too much
	m_gameState->Exit();

	switch (m_currentState)
	{
	case StateResult::EStateContinue:
		return;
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




//void Engine::ChangeState(IState* newState)
//{
//	_SCOPE_TIMER;
//	if (m_gameState == newState)
//		return;
//	IState* temp = m_gameState;
//	m_gameState->Exit();
//	m_gameState = newState;
//	m_gameState->Enter();
//	if (temp != nullptr)
//		delete temp;
//}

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

