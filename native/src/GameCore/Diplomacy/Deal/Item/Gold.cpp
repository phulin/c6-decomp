#include "GameCore/Diplomacy/Deal/Item/Gold.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2c70c50
bool GameCore::Diplomacy::Deal::Item::Gold::HasPossibleDurations() const {
    return true;
}

// Linux XP2 RVA 0x2c70c60
bool GameCore::Diplomacy::Deal::Item::Gold::HasPossibleAmounts() const {
    return true;
}

// Linux XP2 RVA 0x2c70ef0
bool GameCore::Diplomacy::Deal::Item::Gold::HasPossibleValues() const {
    return false;
}
