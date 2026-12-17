#pragma once
#include <SFML/Graphics.hpp>
#include "GameObject.h"
#include "TextClass.h"
#include <memory>
#include <string>
#include <vector>
#include "Characters.h"

using namespace sf; 
using namespace std;

class Passport {
public:
	Passport();
	~Passport() = default;

	bool init(sf::Font& font);
	void generate(PersonID person, sf::Font& font);
	void setPosition(sf::Vector2f position);
	void setScale(sf::Vector2f scale);
	void draw(sf::RenderWindow& window);
	sf::Sprite& GetSprite();
	string getName() const;
	bool isIllegal();
	bool getIllegalTrue();

private:
	sf::Font* font = nullptr;
	int name_index = 0;
	int ill_index = 0;
	string name;
	bool illegal_symbol = false;

	unique_ptr<GameObject> passport;
	unique_ptr<Texture> passport_texture;

	unique_ptr<GameObject> illegal_image;
	unique_ptr<Texture> illegal_image_texture;
	unique_ptr<TextClass> name_text; 

	vector<unique_ptr<string>> names;
	vector<string> nameList = { "Ellie", "Abby", "Dina", "Joel", "Tommy" };

	vector<unique_ptr<string>> base_name;
	vector<string> base_name_list = {
		"../Data/Images/TLOU/ellie-passport.png",
		"../Data/Images/TLOU/abby-passport.png",
		"../Data/Images/TLOU/joel-passport.png",
		"../Data/Images/TLOU/tommy-passport.png",
		"../Data/Images/TLOU/dina-passport.png"
	};

	vector<unique_ptr<string>> illegal_images;
	vector<string> illegal_list = {
		"../Data/Images/TLOU/seraphites.png",
		"../Data/Images/TLOU/firefly2.png"
	};

	sf::Vector2f passportPosition;
	sf::Vector2f passportScale = { 1.f, 1.f };

	void setNamesList();
	void setImageList();
	void setIllegalList();
	void setName(sf::Font& font);
	void makePassport(PersonID person);

	bool fail = false;
};