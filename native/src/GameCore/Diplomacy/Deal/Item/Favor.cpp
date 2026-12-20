#include "GameCore/Diplomacy/Deal/Item/Favor.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2c70310
bool GameCore::Diplomacy::Deal::Item::Favor::HasPossibleAmounts() const {
    return true;
}

// Linux XP2 RVA 0x2c70480
bool GameCore::Diplomacy::Deal::Item::Favor::HasPossibleValues() const {
    return false;
}

// Linux XP2 RVA 0x2c70490
bool GameCore::Diplomacy::Deal::Item::Favor::HasPossibleDurations() const {
    return false;
}
