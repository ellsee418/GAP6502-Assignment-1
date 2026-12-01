#pragma once
#include <SFML/Graphics/RenderWindow.hpp>
#include <stdio.h>
#include <string>

const sf::VideoMode desktop = sf::VideoMode::getDesktopMode();
const unsigned int WIN_WIDTH = (desktop.width * 0.5f);
const unsigned int WIN_HEIGHT = (desktop.height * 0.6f);
constexpr unsigned int FRAME_RATE = 120;// ~60 in sfml