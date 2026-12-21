#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Treasury.hpp"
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

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c70d50
int Gold::GetMaxAmount() const {
    if (!Player::Manager::GetInstance().IsValid(m_eFromPlayer)) return 0;
    const auto& player = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    if (!GetDuration()) return player.GetTreasury().GetGoldBalance().AsInt();
    const auto income = player.GetTreasury().GetGoldYield();
    return (income - player.GetTreasury().GetTotalMaintenance()).AsInt();
}

} // namespace GameCore::Diplomacy::Deal::Item
