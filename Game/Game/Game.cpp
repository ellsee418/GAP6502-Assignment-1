#include "Game.h"
#include "Math.hpp"
#include "EntityManager.h"
#include "InputManager.h"
#include "UIManager.h"
#include "common.h"
#include "Player.h"
#include "Enemy.h"
#include "ScopeTimer.h"

Game::Game()
	: m_player(nullptr), m_score(0)
{

}

Game::~Game()
{
}

void Game::Init()
{
	m_player = new Player({ common::WIN_WIDTH / 2.f, common::WIN_HEIGHT / 2.f }, sf::Color::Green);
	EntityManager::Get()->AddEntity(m_player);
	UIManager::Get()->Init(m_player);

	for (int i = 0; i < 10; ++i)
		EntityManager::Get()->AddEntity((new Enemy(RandomPosition(m_player->GetPosition()), sf::Color::Red)));
}

StateResult Game::HandleStates()
{
	if (InputManager::Get()->GetKeyDown(sf::Keyboard::Escape))
		return StateResult::EStateMenu;
	if (!m_player->Active())
		return StateResult::EStateGameOver;
	return StateResult::EStateContinue;
}

void Game::Enter()
{
	Init();
}

void Game::Exit()
{
	int score = UIManager::Get()->GetScore();
	int highScore = UIManager::Get()->ReadHighScore();
	if(score >= highScore)
		UIManager::Get()->SaveHighScore(score);

	EntityManager::Get()->DeInit();
	m_player = nullptr;
}

StateResult Game::Update()
{
	_SCOPE_TIMER;
	if (InputManager::Get()->GetKeyDown(sf::Keyboard::Escape))
		return StateResult::EStateMenu;

	EntityManager::Get()->Update();

	if (!m_player->Active())
		return StateResult::EStateGameOver;

	return StateResult::EStateContinue;
}