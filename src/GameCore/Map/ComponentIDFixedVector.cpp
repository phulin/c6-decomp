#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "au/GameCore/Map/ComponentIDFixedVector.cpp.h"

namespace GameCore::Map {



// Linux XP2 RVA 0x2a4ed80
bool ComponentIDFixedVector::Remove(const GameCore::Player::ComponentID & id) {
    for (auto* entry = begin(); entry != end(); ++entry) {
        if (*entry == id) {
            erase(entry);
            return true;
        }
    }
    return false;
}





} // namespace GameCore::Map
