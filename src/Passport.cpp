#include "Passport.h"
#include <iostream>

Passport::Passport() {
}

sf::Sprite& Passport::GetSprite() {
	return passport->GetSprite();
}

bool Passport::init(sf::Font& font) {
	this->font = &font;
	setNamesList();
	setImageList();
	setIllegalList();
	return true;
}

void Passport::setNamesList() {
	names.clear();

	for (const string& nameValue : nameList) {
		names.push_back(make_unique<string>(nameValue));
	}
}

void Passport::setName(sf::Font& font) {
	if (names.empty()) {
		return;
	}

	name_index = rand() % names.size();
	name = *names.at(name_index);

	name_text = make_unique<TextClass>();
	name_text->makeText(name, &font, 25, passportPosition.x + 250.f * passportScale.x, passportPosition.y + 400.f * passportScale.y, sf::Color::Black);
}

string Passport::getName() const {
	return name;
}

void Passport::setImageList() {
	base_name.clear();

	for (const string& image : base_name_list) {
		base_name.push_back(make_unique<string>(image));
	}
}

void Passport::setIllegalList() {
	illegal_images.clear();

	for (const string& image : illegal_list) {
		illegal_images.push_back(make_unique<string>(image));
	}
}

bool Passport::isIllegal() {
	ill_index = rand() % 3;
	fail = false;

	if (ill_index == 2) {
		illegal_image.reset();
		return false;
	}

	if (illegal_images.empty() || ill_index >= static_cast<int>(illegal_images.size())) {
		illegal_image.reset();
		return false;
	}

	illegal_image_texture = make_unique<sf::Texture>();

	const string& imagePath = *illegal_images.at(ill_index);
	if (!illegal_image_texture->loadFromFile(imagePath)) {
		std::cout << "Failed to load illegal image: " << imagePath << std::endl;
		illegal_image.reset();
		return false;
	}

	illegal_image = make_unique<GameObject>(*illegal_image_texture);
	fail = true;
	return true;
}

bool Passport::getIllegalTrue(){
    return fail;
}

void Passport::makePassport(PersonID person)
{
    int passportIndex = 0;

    switch (person)
    {
        case PersonID::ELLIE: passportIndex = 0; break;
        case PersonID::ABBY:  passportIndex = 1; break;
        case PersonID::JOEL:  passportIndex = 2; break;
        case PersonID::TOMMY: passportIndex = 3; break;
        case PersonID::DINA:  passportIndex = 4; break;
    }

    passport_texture = make_unique<sf::Texture>();

    const string& imagePath = *base_name.at(passportIndex);
    if (!passport_texture->loadFromFile(imagePath))
    {
        std::cout << "Failed to load passport: " << imagePath << std::endl;
        return;
    }

    passport = make_unique<GameObject>(*passport_texture);
}

void Passport::generate(PersonID person, sf::Font& font) {
	this->font = &font;

	makePassport(person);
	setName(font);
	illegal_symbol = isIllegal();
}

void Passport::setPosition(sf::Vector2f position) {
	passportPosition = position;

	if (passport) {
		passport->GetSprite().setPosition(position);
	}

	if (name_text && name_text->getText()) {
		name_text->getText()->setPosition({
			position.x + 100000.f * passportScale.x,
			position.y + 100000.f * passportScale.y
		});
	}

	if (illegal_image) {
		illegal_image->GetSprite().setPosition({
			position.x + 250.f * passportScale.x,
			position.y + 400.f * passportScale.y
		});
	}
}

void Passport::setScale(sf::Vector2f scale) {
	passportScale = scale;

	if (passport) {
		passport->GetSprite().setScale(scale);
	}

	if (name_text && name_text->getText()) {
		name_text->getText()->setScale(scale);
	}

	if (illegal_image) {
		illegal_image->GetSprite().setScale(scale);
	}
 
	setPosition(passportPosition);
}

void Passport::draw(sf::RenderWindow& window) {
	if (!passport) {
		return;
	}

	window.draw(passport->GetSprite());

	if (name_text && name_text->getText()) {
		name_text->getText()->setPosition({
			passport->GetSprite().getPosition().x + 235.f * passportScale.x,
			passport->GetSprite().getPosition().y + 360.f * passportScale.y
		});
		window.draw(*name_text->getText());
	}

	if (illegal_image) {
		illegal_image->GetSprite().setPosition({
			passport->GetSprite().getPosition().x + 160.f * passportScale.x,
			passport->GetSprite().getPosition().y + 400.f * passportScale.y
		});
        illegal_image->GetSprite().setScale({0.5f * passportScale.x, 0.5f * passportScale.y});
		window.draw(illegal_image->GetSprite());
	}
}