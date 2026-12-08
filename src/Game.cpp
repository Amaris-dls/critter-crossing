#include "Game.h"
#include <filesystem>
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

Game::Game(sf::RenderWindow& game_window)
  : window(game_window)
{
  srand(time(NULL)); //seeds random number generator with the current time
}

Game::~Game()
{
	delete font;
}

// We call this once after the game class is instantiated
bool Game::init()
{
	if (!font->openFromFile("Data/Fonts/ff-din/Barlow/Barlow-Regular.ttf"))
	{
		std::cout << "Failed to load font" << std::endl;
		return false;
	}

	start_button.makeText("START", font, 30, window.getSize().x / 2 - 100, window.getSize().y / 2);
	quit_button.makeText("QUIT", font, 30, window.getSize().x / 2 - 100, window.getSize().y / 2 + 100);

	peoples = std::make_unique<sf::Texture[]>(8);
	passports = std::make_unique<sf::Texture[]>(5);
/*	peoples[0].loadFromFile("Data/Images/TLOU/ellie-best.png");
	peoples[1].loadFromFile("Data/Images/TLOU/abby-best.png");
	peoples[2].loadFromFile("Data/Images/TLOU/joel-best.png");
	peoples[3].loadFromFile("Data/Images/TLOU/tommy-good.png");
	peoples[4].loadFromFile("Data/Images/TLOU/dina-good.png");
	peoples[5].loadFromFile("Data/Images/TLOU/ellie-bad.png");
	peoples[6].loadFromFile("Data/Images/TLOU/abby-worst.png");
	peoples[7].loadFromFile("Data/Images/TLOU/tommy-bad.png");*/

	character = std::make_unique<Characters>();
	passport = std::make_unique<Passport>();
	if(!passport->init(*font)){
		cout << "Failed to init passport" << endl;
		return false;
	}
	background = std::make_unique<GameObject>();
	background->initialiseSprite("Data/Images/TLOU/background.png");

	accept_button = make_unique<GameObject>();
	accept_button->initialiseSprite("Data/Images/TLOU/green-stamper.png");
	accept_button->GetSprite().setScale(sf::Vector2f(0.3f, 0.3f));
	reject_button = make_unique<GameObject>();
	reject_button->initialiseSprite("Data/Images/TLOU/red-stamper.png");
	reject_button->GetSprite().setScale(sf::Vector2f(0.3f, 0.3f));
	accept_button->GetSprite().setPosition(sf::Vector2f(window.getSize().x/2 +300, window.getSize().y - 200));
	reject_button->GetSprite().setPosition(sf::Vector2f(window.getSize().x/2 + 150, window.getSize().y - 200));
	context_show = false;
	dragged = nullptr;

	accept_sprite = make_unique<GameObject>();
	accept_sprite->initialiseSprite("Data/Images/TLOU/accept_tlou.png");
	accept_sprite->GetSprite().setScale(sf::Vector2f(0.1f, 0.1f));
	reject_sprite = make_unique<GameObject>();
	reject_sprite->initialiseSprite("Data/Images/TLOU/reject_tlou.png");
	reject_sprite->GetSprite().setScale(sf::Vector2f(0.1f, 0.1f));
	passport_accepted = false;
	passport_rejected = false;
	clicked_button = false;
	show_text = false;
	table = std::make_unique<GameObject>();
	table->initialiseSprite("Data/Images/TLOU/table.png");
	table->GetSprite().setPosition(sf::Vector2f(-50, window.getSize().y - 160));
	
	result_text.makeText("You have guessed correctly!", font, 30, window.getSize().x / 2 - 100, window.getSize().y / 2 + 100);

	stamp_chosen = false;

	should_accept = false;
	newAnimal();

	timer_text.makeText("Time: 100", font, 30, 50, 50);
	restart_button.makeText( "RESTART", font, 30, window.getSize().x / 2 - 100, window.getSize().y / 2);
	game_over_text.makeText("GAME OVER", font, 30, window.getSize().x / 2 - 100, window.getSize().y / 2 + 100);

	instruction_screen = std::make_unique<GameObject>();
	instruction_screen->initialiseSprite("Data/Images/TLOU/instructions_picked.png");
	instruction_table = std::make_unique<GameObject>();
	instruction_table->initialiseSprite("Data/Images/TLOU/instructions_down.png");
	instruction_table->GetSprite().setPosition(sf::Vector2f(50, window.getSize().y - 100));
	instruction_table->GetSprite().setScale({0.5f, 0.5f});
	
	tasks = std::make_unique<GameObject>();
	tasks->initialiseSprite("Data/Images/TLOU/tasks.png");
	tasks->GetSprite().setScale({1.5f, 1.5f});
	tasks->GetSprite().setPosition(sf::Vector2f(window.getSize().x / 2 - tasks->GetSprite().getGlobalBounds().size.x / 2, window.getSize().y / 2 - tasks->GetSprite().getGlobalBounds().size.y / 2));

	if (soundManager.loadMusic("Data/Images/TLOU/background_music.mp3")) {
		soundManager.playMusic(true);
	}
	soundManager.loadSound("button", "Data/Images/TLOU/button_click.mp3");
	soundManager.loadSound("stamp", "Data/Images/TLOU/stamp_sound.mp3");
	soundManager.loadSound("reload", "Data/Images/TLOU/reload.mp3");
	soundManager.loadSound("shot", "Data/Images/TLOU/shot.mp3");

	soldiers = std::make_unique<Enemy>();
	soldiers_texture = std::make_unique<sf::Texture>();
	soldiers->initialiseSprite(*soldiers_texture);
	soldiers->GetSprite().setPosition(sf::Vector2f(window.getSize().x, 150));
	soldiers->GetSprite().setScale(sf::Vector2f(0.9f, 0.9f));
	soldiers->setSpeed(100);
	soldiers->setDirection(DirVector(-1, 0));
	killing = false;

	entry_limit = 1;
	entry_tracker = 0;
	entry_tracker_text = std::make_unique<TextClass>();
	entry_tracker_text->makeText(std::to_string(entry_tracker), font, 30, window.getSize().x - 100, 50);

  return true;
}

// Update runs after event polling and before rendering
// use it for everything that needs to update between frames
void Game::update(float dt)
{
	switch(state)
	{
		case PLAY:
			time_remaining -= dt;
			timer_text.getText()->setString(std::to_string(static_cast<int>(time_remaining)));

			if (time_remaining < 0.0f) {
				time_remaining = 0.0f;
				game_over_text.getText()->setString("Time's up! You win!");
				state = WIN;
			}
			break;
		case KILL:
			soldiers->GetSprite().move({soldiers->getDirection().x * soldiers->getSpeed() * dt, 0.f});
			if(soldiers->GetSprite().getPosition().x < 500){
				soldiers->GetSprite().setPosition(sf::Vector2f(500, 150));
				soundManager.playSound("shot", false);
				state = LOSE;
			}
			break;

	}
	
	
	dragSprite(dragged);
      
}

// Runs after update, use it to tell the window what to draw this frame
void Game::render()
{
	window.draw(background->GetSprite());
	switch (state) {
		case INFO:
			window.draw(tasks->GetSprite());
			break;
		case PLAY :
			window.draw(character->GetSprite());
			passport->draw(window);
			window.draw(table->GetSprite());
			if(passport_accepted == true){
				accept_sprite->GetSprite().setPosition(sf::Vector2f(passport->GetSprite().getPosition().x, passport->GetSprite().getPosition().y));
				window.draw(accept_sprite->GetSprite());
			}
			if(passport_rejected == true){
				reject_sprite->GetSprite().setPosition(sf::Vector2f(passport->GetSprite().getPosition().x, passport->GetSprite().getPosition().y));
				window.draw(reject_sprite->GetSprite());
			}
			if(show_text == true){
				window.draw(*result_text.getText());
			}
			window.draw(*timer_text.getText());
			if(clicked_button == false){
				window.draw(accept_button->GetSprite());
				window.draw(reject_button->GetSprite());
			}
			window.draw(instruction_table->GetSprite());
			window.draw(*entry_tracker_text->getText());
			break;
		case MENU:
			window.draw(*start_button.getText());
			window.draw(*quit_button.getText());
			
			break;
		case LOSE:
				window.draw(*game_over_text.getText());
				window.draw(*restart_button.getText());
				window.draw(*result_text.getText());
				/*passport_accepted = false;
				passport_rejected = false;
				clicked_button = false;
				show_text = false;
				stamp_chosen = false;
				should_accept = false;
				context_show = false;*/
				break;
		case PAUSE:
			window.draw(character->GetSprite());
			window.draw(table->GetSprite());
			instruction_screen->GetSprite().setPosition(sf::Vector2f(250, 100));
			window.draw(instruction_screen->GetSprite());
			
			break;
		case KILL:
			window.draw(soldiers->GetSprite());
			window.draw(character->GetSprite());
			window.draw(table->GetSprite());
			break;
		case WIN:
			window.draw(*game_over_text.getText());
			window.draw(*restart_button.getText());
			break;
	}
}

void Game::newAnimal() {
	PersonID passport_person = static_cast<PersonID>(rand()%5);
	bool illegal = rand() % 2;
	//eg returns, ELLIE
	passport->generate(passport_person, *font);
	passport->setScale({ 0.6f, 0.6f });
	//passport->setPosition(sf::Vector2(window.getSize().x / 2, window.getSize().y / 2));
	passport->setPosition(sf::Vector2f(window.getSize().x / 2 , window.getSize().y / 2 -200));
	if(illegal){
		should_accept = false;
	}
	else if(!illegal){
		should_accept = true;
	}
	character->generate(passport_person, illegal);
	//character->GetSprite().setTexture(peoples[passport_index], true);
	character->GetSprite().setScale({ 0.9f, 0.9f });

	const sf::FloatRect bounds = character->GetSprite().getGlobalBounds();
	float characterHeight = bounds.size.y;
	character->GetSprite().setPosition(sf::Vector2f(
		window.getSize().x / 12.f - 50.f,
		window.getSize().y - characterHeight - 50.f
	));

	
}

void Game::dragSprite(sf::Sprite* sprite) {
	if (sprite != nullptr) {
		mouse_position = sf::Mouse::getPosition(window);
		mouse_positionf = static_cast<sf::Vector2f>(mouse_position);
		drag_position = mouse_positionf - drag_offset;
		sprite->setPosition({drag_position.x, drag_position.y});
	}
}


//Called by event polling when a MouseButtonPressed event is found
void Game::mouseButtonPressed(const sf::Event::MouseButtonPressed* event)
{
	// Event contains mouse position and which button was clicked
	// Don't need to extract position to a variable like this, this is just to show you it's a Vector2i
	sf::Vector2i position = event->position;
	std::cout << "Mouse button pressed"<< std::endl;
	// You can tell which button was pressed by comparing it to SFML's definitions of mouse buttons
	if (event->button == sf::Mouse::Button::Left)
	{
		const GameState now_state = state;
		std::cout << "Left button pressed"<< std::endl;
		click = static_cast<sf::Vector2f>(position);
		//mouse_position = sf::Mouse::getPosition(window);
		click_reject = static_cast<sf::Vector2f>(position);
		click_accept = static_cast<sf::Vector2f>(position);
		mouse_position_control = sf::Mouse::getPosition(window);
		if(passport->GetSprite().getGlobalBounds().contains(click)){
			std::cout << "Passport clicked" << std::endl;
			dragged = &passport->GetSprite();
			drag_offset = click - passport->GetSprite().getPosition();
		}
		 if(accept_button->GetSprite().getGlobalBounds().contains(click_accept)){
			dragged = &accept_button->GetSprite();
			drag_offset = click_accept - accept_button->GetSprite().getPosition();
			//clicked_button = true;
			//passport_accepted = true;
		}
		 if(reject_button->GetSprite().getGlobalBounds().contains(click_reject)){
			dragged = &reject_button->GetSprite();
			drag_offset = click_reject - reject_button->GetSprite().getPosition();
			//clicked_button = true;
			//passport_rejected = true;
		}
		 if (start_button.getText()->getGlobalBounds().contains(click) && now_state == MENU){
			soundManager.playSound("button", false);
			 time_remaining = 100.0f;
			 passport_accepted = false;
			 passport_rejected = false;
			 show_text = false;
			 entry_tracker = 0;
			 entry_tracker_text->getText()->setString("0");
			 newAnimal();
			 state = INFO;
		 }
		 if (quit_button.getText()->getGlobalBounds().contains(click)){
			soundManager.playSound("button", false);
			 window.close();
		 }
		 if (restart_button.getText()->getGlobalBounds().contains(click) &&
			 (now_state == LOSE || now_state == WIN)) {
			soundManager.playSound("button", false);
			time_remaining = 100.0f;
			passport_accepted = false;
			passport_rejected = false;
			show_text = false;
			entry_tracker = 0;
			entry_tracker_text->getText()->setString("0");
			newAnimal();
			std::cout << "restart clicked" << std::endl;
			state = PLAY;
		 }
		 if(instruction_table->GetSprite().getGlobalBounds().contains(click) && now_state == PLAY){
			soundManager.playSound("button", false);
			 state = PAUSE; 
		 }
		 if(instruction_screen->GetSprite().getGlobalBounds().contains(click) && now_state == PAUSE){
			soundManager.playSound("button", false);
			state = PLAY;
		 }
		 if(tasks->GetSprite().getGlobalBounds().contains(click) && now_state == INFO){
			soundManager.playSound("button", false);
			state = PLAY;
		 }

			
		
	}
	/*if (event->button == sf::Mouse::Button::Right){
		clickr = static_cast<sf::Vector2f>(position);
		context_show = true;
		if(clicked_button == false){
			accept_button->setPosition(sf::Vector2f(window.getSize().x/2 +300, window.getSize().y/2 - 300));
			reject_button->setPosition(sf::Vector2f(window.getSize().x/2 - 50, window.getSize().y/2 -300));
		}	
	}*/
}

//Called by event polling when a MouseButtonReleased event is found
void Game::mouseButtonReleased(const sf::Event::MouseButtonReleased* event)
{
	sf::Vector2i position = event->position;
	//Works the same as MouseButtonPressed
	if (event->button == sf::Mouse::Button::Left)
	{
		if(dragged == &passport->GetSprite() && passport->GetSprite().getPosition().x + passport->GetSprite().getGlobalBounds().size.x < character->GetSprite().getPosition().x + character->GetSprite().getGlobalBounds().size.x){
			if(passport_accepted == true){
				if(should_accept || passport->getIllegalTrue() == false){
					//result_text.getText()->setString("You have guessed correctly!");	
					show_text = true;
					checkEntries();
					newAnimal();
				}
				else if (!should_accept || passport->getIllegalTrue()){
					std::cout << "You have guessed incorrectly!" << std::endl;
					killPlayer();
				 show_text = true;
				}
				accept_button->GetSprite().setPosition(sf::Vector2f(window.getSize().x/2 +300, window.getSize().y - 200));
				reject_button->GetSprite().setPosition(sf::Vector2f(window.getSize().x/2 + 150, window.getSize().y - 200));
				passport_accepted = false;
				passport_rejected = false;
				clicked_button = false;
			} 
			if (passport_rejected == true){
				if(!should_accept || passport->getIllegalTrue()){
					//result_text.getText()->setString("You have guessed correctly!");
					show_text = true;
					newAnimal();
				}
				else if (should_accept || passport->getIllegalTrue() == false){
					if(entry_tracker < entry_limit){
						killPlayer();
						std::cout << "You have guessed incorrectly!" << std::endl;
					}
					else if(entry_tracker == entry_limit){
						newAnimal();
					}
					//result_text.getText()->setString("You have guessed incorrectly!");
					//show_text = true;
				}	
			}
				accept_button->GetSprite().setPosition(sf::Vector2f(window.getSize().x/2 +300, window.getSize().y - 200));
				reject_button->GetSprite().setPosition(sf::Vector2f(window.getSize().x/2 + 150, window.getSize().y - 200));
				passport_accepted = false;
				passport_rejected = false;
				clicked_button = false;
		}
		if(dragged == &accept_button->GetSprite() || dragged == &reject_button->GetSprite()){
			click = static_cast<sf::Vector2f>(position);
			if(passport->GetSprite().getGlobalBounds().contains(click)){
				soundManager.playSound("stamp", false);
				if(dragged == &accept_button->GetSprite() && !passport_rejected){
					passport_accepted = true;
				}
				else if (dragged == &reject_button->GetSprite() && !passport_accepted){
					passport_rejected = true;
				}
			}
		}
		dragged = nullptr;
	}
}

void Game::killPlayer(){

	soldiers->GetSprite().setPosition(sf::Vector2f(window.getSize().x, 150));
	soundManager.playSound("reload", false);
	state = KILL;
}

void Game::checkEntries(){
	entry_tracker++;
	entry_tracker_text->getText()->setString(std::to_string(entry_tracker));
	if(entry_tracker > entry_limit){
		killPlayer();
	}
}

// Called by event polling when a KeyPressed event is found
void Game::keyPressed(const sf::Event::KeyPressed* event)
{
	// You can tell which button was pressed by the scancode to SFML's definitions of keyboard keys
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
		// W was pressed
	}

}

// Called by event polling when a KeyReleased event is found
void Game::keyReleased(const sf::Event::KeyReleased* event)
{
	// Works the same way as KeyPressed
	if (event->scancode == sf::Keyboard::Scancode::W)
	{
		// W was released
	}

}
