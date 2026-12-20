#include "GameCore/Map/Feature/NaturalWonderVolcano.hpp"
#include "AutoVariableString.hpp"

// Linux XP2 RVA 0x2dd9a80
bool GameCore::Map::Feature::NaturalWonderVolcano::IsNaturalWonder() const {
    return true;
}

// Linux XP2 RVA 0x2dd9a90
bool GameCore::Map::Feature::NaturalWonderVolcano::IsActive() const {
    return true;
}
