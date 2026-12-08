#ifndef SFML_GAME_H
#define SFML_GAME_H

#include <SFML/Graphics.hpp>
#include <string>
#include <format>
#include "TextClass.h"
#include "GameObject.h"
#include "Passport.h"
#include "SoundManager.h"
#include "Characters.h"
#include "Enemy.h"
#include <array>
#include <iostream>
using namespace std;

class Game
{
 public:
  Game(sf::RenderWindow& window);
  ~Game();
  bool init();
  void update(float dt);
  void render();
  void mouseButtonPressed(const sf::Event::MouseButtonPressed* event);
  void mouseButtonReleased(const sf::Event::MouseButtonReleased* event);
  void keyPressed(const sf::Event::KeyPressed* event);
  void keyReleased(const sf::Event::KeyReleased* event);
  void newAnimal();
  void dragSprite(sf::Sprite* sprite);
  void killPlayer();
  enum GameState{MENU, INFO, PLAY, LOSE, WIN, PAUSE, KILL};
  void checkEntries();

 private:
  sf::RenderWindow& window;
  sf::Font* font = new sf::Font();
  
  std::unique_ptr<sf::Texture> background_texture;
  std::unique_ptr<GameObject> background;

  std::unique_ptr<Characters> character;
  std::unique_ptr<Passport> passport;
  std::unique_ptr<sf::Texture[]> peoples;
  std::unique_ptr<sf::Texture[]> passports;
  //sf::Texture* passports = new sf::Texture[5];
  TextClass start_button;
  TextClass quit_button;
  GameState state = MENU;
  bool killing;

  unique_ptr<GameObject> accept_button;
  unique_ptr<GameObject> reject_button;
  std::unique_ptr<GameObject> accept_sprite;
  std::unique_ptr<GameObject> reject_sprite;
  bool context_show = false;
  sf::Vector2f clickr;
  bool passport_accepted;
  bool passport_rejected;
  sf::Vector2f click_accept;
  sf::Vector2f click_reject;
  sf::Vector2i mouse_position_control;

  unique_ptr<GameObject> table;

  sf::Sprite* dragged = nullptr;
  sf::Vector2i mouse_position;
  sf::Vector2f mouse_positionf;
  sf::Vector2f drag_offset;
  sf::Vector2f drag_position;
  sf::Vector2f click;
  bool should_accept;
  bool clicked_button = false;  

  TextClass result_text;
  bool show_text = false;

  bool stamp_chosen;

  TextClass timer_text;
  float time_remaining = 10.0f;

  TextClass game_over_text;
  TextClass restart_button;

  unique_ptr<GameObject> instruction_screen;
  unique_ptr<GameObject> instruction_table;
  unique_ptr<GameObject> tasks;

  SoundManager soundManager;
  unique_ptr<Enemy> soldiers;
  unique_ptr<sf::Texture> soldiers_texture;
  int entry_limit = 1;
  int entry_tracker = 0;
  std::unique_ptr<TextClass> entry_tracker_text;
  bool correct = true;



  //sf::Text* image_names = new sf::Text[8];
  

};

#endif // SFML_GAME_H
