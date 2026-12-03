#pragma once

#include <SFML/Graphics/Text.hpp>

class Player;

class UIManager
{
public:
	static UIManager* Get();
	void Init(Player* player);
	void DeInit();

	int GetScore() const;
	void AddScore(int score);
	void ResetScore();

	int ReadHighScore();// reads from file
	int GetHighScore();
	void SaveHighScore(int score);

	int GetPlayerHealth() const;

	void UpdateInGameUI(sf::Text& scoreText, sf::Text& healthText);
	void UpdateGameOverUI(sf::Text& scoreText, sf::Text& highScoreText, sf::Font& font);


	~UIManager();
	UIManager(UIManager& other) = delete;
	void operator=(const UIManager&) = delete;
private:
	UIManager();
	UIManager(const UIManager&) = delete;
	static UIManager* sInstance;

	int m_score, m_lastScore, m_lastHealth;
	Player* m_player;
	int m_highScore;
	const std::string m_highScorePath = "Score/highscore.txt";
};

