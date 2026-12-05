#pragma once
#include <SFML/Graphics.hpp>
using namespace std;

class GameObject {

public:
	GameObject();
	GameObject(const sf::Texture& texture);
	~GameObject() = default;

	sf::Sprite& GetSprite();
	void SetActive(bool active);
	int speed;
	unique_ptr<sf::Sprite> sprite;
	unique_ptr<sf::Texture> texture;

	bool initialiseSprite(const std::string& filename);
	//bool initialiseSprite(const sf::Texture& sourceTexture);

private:
	bool isActive = true;
};