 #include "Characters.h"
#include <iostream>

Characters::Characters() {       
    characters.push_back(make_unique<Character>(Character{PersonID::ELLIE, "../Data/Images/TLOU/ellie-best.png", false}));
    characters.push_back(make_unique<Character>(Character{PersonID::ABBY, "../Data/Images/TLOU/abby-best.png", false}));
    characters.push_back(make_unique<Character>(Character{PersonID::JOEL, "../Data/Images/TLOU/joel-best.png", false}));
    characters.push_back(make_unique<Character>(Character{PersonID::TOMMY, "../Data/Images/TLOU/tommy-good.png", false}));
    characters.push_back(  make_unique<Character>(Character{PersonID::DINA, "../Data/Images/TLOU/dina-good.png", false}));
    characters.push_back(make_unique<Character>(Character{PersonID::ELLIE, "../Data/Images/TLOU/ellie-bad.png", true}));
    characters.push_back(make_unique<Character>(Character{PersonID::ABBY, "../Data/Images/TLOU/abby-worst.png", true}));
    characters.push_back(make_unique<Character>(Character{PersonID::TOMMY, "../Data/Images/TLOU/tommy-bad.png", true}));
    characters.push_back(make_unique<Character>(Character{PersonID::JOEL, "../Data/Images/TLOU/joel-bad.png", true}));
    characters.push_back(make_unique<Character>(Character{PersonID::DINA, "../Data/Images/TLOU/dina-bad.png", true}));
}

Character Characters::generate(PersonID person, bool illegal_chosen){
    for(unique_ptr<Character>& candidate : characters){
        if(candidate->person == person && candidate->illegal == illegal_chosen){
            initialiseSprite(candidate->imagePath);
            return *candidate;
        }
    }
}
