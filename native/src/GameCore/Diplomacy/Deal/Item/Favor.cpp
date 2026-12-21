#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Congress.hpp"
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

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c703c0
int Favor::GetMaxAmount() const {
    if (!Player::Manager::GetInstance().IsValid(m_eFromPlayer)) return 0;
    const auto& player = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    return Player::Congress::Get(player).GetDiplomaticFavor();
}

} // namespace GameCore::Diplomacy::Deal::Item
