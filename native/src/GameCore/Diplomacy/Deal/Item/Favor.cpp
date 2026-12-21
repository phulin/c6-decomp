#include "GameCore/Player/Manager.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Diplomacy/Deal/Item/Favor.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include <algorithm>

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

// Linux XP2 RVA 0x2c6ff10
void Favor::DoTransfer() {
    if (!Player::Manager::GetInstance().IsAlive(m_eFromPlayer) ||
        !Player::Manager::GetInstance().IsAlive(m_eToPlayer)) return;
    auto& from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    auto& to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    const int balance = Player::Congress::Get(from).GetDiplomaticFavor();
    const int payment = std::min(balance, m_iAmount);
    Player::Congress::Edit(from).ChangeDiplomaticFavor(static_cast<int>(0u - payment), FavorChangeReason::TRADE);
    Player::Congress::Edit(to).ChangeDiplomaticFavor(payment, FavorChangeReason::TRADE);
    from.GetDiplomaticAI().TrackTradedFavor(payment);
}

// Linux XP2 RVA 0x2c70350
bool Favor::IsMutuallyExclusiveWith(const Instance& other) const {
    return GetType() == other.GetType() && m_uiSubType == other.GetSubType() &&
           m_iDuration == 0 && other.GetDuration() == 0;
}

} // namespace GameCore::Diplomacy::Deal::Item
