#include "GameCore/Diplomacy/Deal/Item/Captive.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "lua_State.hpp"

// Linux XP2 RVA 0x2c6e4e0
bool GameCore::Diplomacy::Deal::Item::Captive::HasPossibleValues() const {
    return true;
}

// Linux XP2 RVA 0x2c6e4f0
bool GameCore::Diplomacy::Deal::Item::Captive::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6e500
bool GameCore::Diplomacy::Deal::Item::Captive::HasPossibleAmounts() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6dfd0
bool Captive::IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & other) const { return IsEquivalent(other); }

// Linux XP2 RVA 0x2c6dbf0
void Captive::SetCapturedSpyIndex(int index) {
    SetValueType(::Data::TypedVariant(index));
}

} // namespace GameCore::Diplomacy::Deal::Item
