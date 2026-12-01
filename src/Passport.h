#pragma once
#include <SFML/Graphics.hpp>
#include "GameObject.h"
#include "TextClass.h"
using namespace sf

class Passport : GameObject {
	public:
		Passport();
		~Passport();

		bool init();
		bool getCanReturn();
		bool setCanReturn();
		void setNamesList();
		void setImageList();
		void setIllegalList();
		void setIllegal();
		void setName();
		void getName();
		bool test_date;
		bool illegal_symbol;
		void compilePassport();
		unique_ptr<sf::Sprite> sprite;

		vector<unique_ptr<string>> names;
		vector<string> nameList = { "Ellie", "Abby", "Dina", "Joel", "Tommy" };

		vector<unique_ptr<string>> base_name;
		vector<string> base_name_list = { "../Data/Images/TLOU/ellie-passport.png", "../Data/Images/TLOU/abby-passport.png", "../Data/Images/TLOU/joel-passport.png", "../Data/Images/TLOU/tommy-passport.png", "../Data/Images/TLOU/dina-passport.png" };

		vector<unique_ptr<string>> illegal_images;
		vector<string> illegal_list = {};

		unique_ptr<GameObject> passport;
		unique_ptr<Texture> passport_texture;


	private:
		int name_index;
		int ill_index;
		sf::String& name;
		unique_ptr<GameObject> illegal_image;
		unique_ptr<Texture> illegal_image_texture;
		unique_ptr<TextClass> name_text;




};