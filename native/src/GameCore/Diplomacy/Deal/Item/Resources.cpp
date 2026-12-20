#include "GameCore/Diplomacy/Deal/Item/Resources.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Messages/DiplomacyDeal.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "lua_State.hpp"

// Linux XP2 RVA 0x2c73a20
bool GameCore::Diplomacy::Deal::Item::Resources::HasPossibleValues() const {
    return false;
}

// Linux XP2 RVA 0x2c73a30
bool GameCore::Diplomacy::Deal::Item::Resources::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c73a40
bool GameCore::Diplomacy::Deal::Item::Resources::HasPossibleAmounts() const {
    return true;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c72d70
// Linux XP2 RVA 0x2c72c40
Resources::~Resources() {
    Revoke();
}

} // namespace GameCore::Diplomacy::Deal::Item
