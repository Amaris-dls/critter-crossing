#include "Passport.h"
#include <filesystem>
#include <iostream>
#include <fstream>
#include <string>
#include <SFML/Graphics.hpp>

Passport::Passport() {

}
Passport::~Passport() {
    delete textSprite;
}

bool Passport::init() {
    setNamesList();
    return true;
}

void Passport::setNamesList() {
    for (string name : nameList) {
        names.push_back(make_unique<string>(name));
    }
    setName();
}

void Passport::setName() {
    name_index = rand() % 5;
    name = names.at(name_index);
    name_text = make_unique<TextClass>();
    name_text.makeText(name, 30);
}

string Passport::getName() {
    return *name;
}

void Passport::setImageList() {
    for (string image : base_name_list) {
        base_name.push_back(make_unique<string>(image));
    }

}

void Passport::setIllegalList() {
    for (string image : illegal_list) {
        illegal_images.push_back(make_unique<string>(image));
    }
    setIllegal();
}

bool Passport::isIllegal() {
    ill_index = rand() % 3;
    if (ill_index == 0) {
        return false;
    }
    else if (ill_index == 1) {
        illegal_image_texture = make_unique<sf::Texture>();
        illegal_image_texture->loadFromFile(illegal_images.at(1);
        illegal_image = make_unique<GameObject>(*illegal_image_texture);
        return true;
    }
    else {
        illegal_image_texture = make_unique<sf::Texture>();
        illegal_image_texture->loadFromFile(illegal_images.at(2);
        illegal_image = make_unique<GameObject>(*illegal_image_texture);
        return true;
    }
}

void Passport::makePassport() {
    passport_texture = make_unique<sf::Texture>();
    passport_texture->loadFromFile(base_name.at(1);
    passport = make_unique<GameObject>(*passport_texture);
}

