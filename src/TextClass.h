#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <format>
using namespace std;

class TextClass
{
	public:
		TextClass();
		~TextClass();
		bool makeText(string input, sf::Font* font, int size, int x, int y, sf::Color color = sf::Color::White);
		sf::Text* textSprite = nullptr;
		sf::Text* getText();
};
