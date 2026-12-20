#include "GameCore/Diplomacy/Deal/Item/GreatWork.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "lua_State.hpp"

// Linux XP2 RVA 0x2c71ce0
bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleValues() const {
    return false;
}

// Linux XP2 RVA 0x2c71cf0
bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c71d00
bool GameCore::Diplomacy::Deal::Item::GreatWork::HasPossibleAmounts() const {
    return true;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c71730
bool GreatWork::IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & other) const { return IsEquivalent(other); }

} // namespace GameCore::Diplomacy::Deal::Item
