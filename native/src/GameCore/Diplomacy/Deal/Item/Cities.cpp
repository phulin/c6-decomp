#include "GameCore/Diplomacy/Deal/Item/Cities.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "lua_State.hpp"

// Linux XP2 RVA 0x2c6fe80
bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleValues() const {
    return true;
}

// Linux XP2 RVA 0x2c6fe90
bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6fea0
bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleAmounts() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6f6f0
bool Cities::IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & other) const { return IsEquivalent(other); }

} // namespace GameCore::Diplomacy::Deal::Item
