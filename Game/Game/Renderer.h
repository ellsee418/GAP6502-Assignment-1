#pragma once
#include <SFML/Graphics.hpp>
#include "Character.h"

class Button;

class Renderer
{
public:
	static Renderer* Get();
	void Init();
	void DeInit();

	void RenderGame(std::vector<IEntity*>& vec);
	void RenderGameOver(sf::Text& txt, int score);
	void RenderMenu(std::vector<Button*>& vec, sf::Font font);
	void RenderFPS();


	bool Active();
	sf::RenderWindow& Window() const;
	~Renderer();

	Renderer(Renderer& other) = delete;
	void operator=(const Renderer&) = delete;
	static Renderer* sInstance;
private:
	Renderer(unsigned int height, unsigned int width);

	sf::RenderWindow* m_window;
	sf::Font m_font;
	//game
	sf::Text m_scoreText;
	sf::Text m_healthText;
};

