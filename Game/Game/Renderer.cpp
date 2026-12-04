#include "Renderer.h"
#include "EventManager.h"
#include "UIManager.h"
#include "common.h"
#include "Button.h"
#include "Logger.h"
#include "FPSCounter.h"
#include "ScopeTimer.h"

Renderer* Renderer::sInstance = nullptr;

Renderer::Renderer(unsigned int width = common::WIN_WIDTH, unsigned int height = common::WIN_HEIGHT)
	: m_window(nullptr), m_scoreText(), m_healthText()
{
	LOGA(SYSTEM, "[Renderer] Created Instance.");
	Init();
	m_font.loadFromFile("Assets/Pong.ttf");

	const float padding = 10.f;
	m_scoreText.setFont(m_font);
	m_scoreText.setString("Score: 0       ");// hacky but in the name of optimisation
	m_scoreText.setPosition(common::WIN_WIDTH - m_scoreText.getGlobalBounds().width,
		m_scoreText.getGlobalBounds().height);

	m_healthText.setFont(m_font);
	m_healthText.setPosition(padding,
		m_healthText.getGlobalBounds().height + padding);
}

Renderer::~Renderer()
{
}

Renderer* Renderer::Get()
{
	if (!sInstance) sInstance = new Renderer();
	return sInstance;
}

void Renderer::Init()
{
	m_window = new sf::RenderWindow(sf::VideoMode({ common::WIN_WIDTH, common::WIN_HEIGHT }), "video game", sf::Style::Close);
	m_window->setSize({ common::WIN_WIDTH, common::WIN_HEIGHT });
	m_window->setFramerateLimit(common::FRAME_RATE);
	sf::Image icon;
	if (icon.loadFromFile("Assets/icon.png"))
		m_window->setIcon(icon.getSize().x, icon.getSize().y, icon.getPixelsPtr());
}

void Renderer::DeInit()
{
	LOGA(WARNING, "[Renderer] Cleaning Up...");
	Renderer::Get()->Window().close();
	delete m_window;
	delete sInstance;
}

void Renderer::RenderGame(std::vector<IEntity*>& vec)
{
	_SCOPE_TIMER;
	m_window->clear(sf::Color::Black);

	for (int i = 0; i < vec.size(); ++i)
	{
		IEntity* e = vec[i];
		if (!e->ShouldDraw()) continue;
		sf::CircleShape& shape = e->GetShape();
		shape.setPosition(e->GetPosition());
		shape.setRotation(e->GetAngle());
		m_window->draw(shape);
	}
	UIManager::Get()->UpdateInGameUI(m_scoreText, m_healthText);

	m_window->draw(m_scoreText);
	m_window->draw(m_healthText);
	if (FPSCounter::Get()->ShouldRender()) RenderFPS();
	m_window->display();
}

void Renderer::RenderGameOver(sf::Text& txt, int score)
{
	_SCOPE_TIMER;
	m_window->clear(sf::Color::Red);
	m_window->draw(txt);


	sf::Text scoreText;
	sf::Text highScoreText;

	UIManager::Get()->UpdateGameOverUI(scoreText, highScoreText, m_font);

	m_window->draw(scoreText);
	m_window->draw(highScoreText);
	if (FPSCounter::Get()->ShouldRender()) RenderFPS();
	m_window->display();
}

void Renderer::RenderMenu(std::vector<Button*>& vec, sf::Font font)
{
	_SCOPE_TIMER;
	m_window->clear(sf::Color::Black);

	sf::Text title("video game", font);
	float yGap = 150.f;
	title.setPosition((common::WIN_WIDTH - title.getGlobalBounds().width) / 2, yGap);
	m_window->draw(title);

	for (int i = 0; i < vec.size(); ++i)
	{
		m_window->draw(vec[i]->GetShape());
		m_window->draw(vec[i]->GetText());
	}
	if (FPSCounter::Get()->ShouldRender()) RenderFPS();
	m_window->display();
}

void Renderer::RenderFPS()
{
	if(!FPSCounter::Get()->ShouldRender()) return;

	sf::Text FPSText;
	const float padding = 4.f;
	std::string FPSStr = "FPS: " + std::to_string(FPSCounter::Get()->GetFPS());
	FPSText.setFont(m_font);
	FPSText.setString(FPSStr);
	FPSText.setCharacterSize(15);
	FPSText.setFillColor(sf::Color::Green);

	FPSText.setPosition(padding, padding);
	m_window->draw(FPSText);
}


bool Renderer::Active()
{
	return m_window->isOpen();
}

sf::RenderWindow& Renderer::Window() const
{
	return *m_window;
}


