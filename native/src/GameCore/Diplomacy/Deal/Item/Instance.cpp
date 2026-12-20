#include "GameCore/Diplomacy/Deal/Item/Instance.hpp"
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

// Linux XP2 RVA 0x2c6e4d0
bool GameCore::Diplomacy::Deal::Item::Instance::IsBidirectional() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c725c0
bool Instance::IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance &) const { return false; }

// Linux XP2 RVA 0x2c72620
bool Instance::ValidateAssociated(GameCore::Diplomacy::Deal::Item::Instance &) const { return true; }

} // namespace GameCore::Diplomacy::Deal::Item
