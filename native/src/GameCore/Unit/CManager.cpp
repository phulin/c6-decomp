#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Manager.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c15810
const Instance* CManager::GetUnit(const Player::ComponentID& kUnitID) {
    if (!kUnitID.IsValid()) return nullptr;
    const auto* player = Player::Manager::Get().GetValidPlayer(kUnitID.GetPlayer());
    return player ? player->GetUnits().Find(kUnitID.GetID()) : nullptr;
}

// Linux XP2 RVA 0x2c15870
Instance* CManager::EditUnit(const Player::ComponentID& kUnitID) {
    if (!kUnitID.IsValid()) return nullptr;
    auto* player = Player::Manager::Edit().EditValidPlayer(kUnitID.GetPlayer());
    return player ? player->GetUnits().Find(kUnitID.GetID()) : nullptr;
}

} // namespace GameCore::Unit
