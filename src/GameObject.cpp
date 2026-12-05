#include "GameObject.h"

GameObject::GameObject() {
	texture = std::make_unique<sf::Texture>();
	sprite = std::make_unique<sf::Sprite>(*texture);
}
GameObject::GameObject(const sf::Texture& texture) {
    sprite = std::make_unique<sf::Sprite>(texture);
}

sf::Sprite& GameObject::GetSprite() {
	return *sprite;
}

void GameObject::SetActive(bool active) {
	isActive = active;
}

bool GameObject::initialiseSprite(const std::string& filename) {
	if (!texture->loadFromFile(filename)) {
		return false;
	}

	sprite->setTexture(*texture, true);
	return true;
}
/*
bool GameObject::initialiseSprite(const sf::Texture& sourceTexture) {
	sprite->setTexture(sourceTexture, true);
	return true;
}*/