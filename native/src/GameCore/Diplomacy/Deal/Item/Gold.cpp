#include "GameCore/Player/Manager.hpp"
#include "FixedPointT.inl"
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

// Linux XP2 RVA 0x2c706c0
void Gold::DoTransfer() {
    if (!Player::Manager::GetInstance().IsAlive(m_eFromPlayer) ||
        !Player::Manager::GetInstance().IsAlive(m_eToPlayer)) return;
    auto& from = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    auto& to = Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    const int balance = from.GetTreasury().GetGoldBalance().AsInt();
    const int payment = balance < m_iAmount ? from.GetTreasury().GetGoldBalance().AsInt() : m_iAmount;
    from.EditTreasury().ChangeGoldBalance(FixedPointT<8>(static_cast<int>(0u - payment)));
    to.EditTreasury().ChangeGoldBalance(FixedPointT<8>(payment));
}

// Linux XP2 RVA 0x2c70ca0
bool Gold::IsMutuallyExclusiveWith(const Instance& other) const {
    return GetType() == other.GetType() && m_uiSubType == other.GetSubType() &&
           m_eFromPlayer == other.GetFromPlayer() && m_eToPlayer == other.GetToPlayer() &&
           ((m_iDuration != 0 && other.GetDuration() != 0) ||
            (m_iDuration == 0 && other.GetDuration() == 0));
}

} // namespace GameCore::Diplomacy::Deal::Item
