 #pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <array>
#include <memory>
#include <vector>
#include "GameObject.h"
using namespace std;
using namespace sf;

enum class PersonID{ELLIE, ABBY, JOEL, TOMMY, DINA};
struct Character{PersonID person; string imagePath; bool illegal;};

class Characters : public GameObject{
    public:
        Characters();
        ~Characters() = default;
        Character generate(PersonID person, bool illegal_chosen);

    private:
        vector<unique_ptr<Character>> characters;
    


};