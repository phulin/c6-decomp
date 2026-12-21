#include "GameCore/Diplomacy/Deal/Item/Cities.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Manager.hpp"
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

// Linux XP2 RVA 0x2c6e8d0
City::Instance* Cities::EditCity() {
    if ((GetSubType() == 0 || GetSubType() == 2) && Player::Manager::GetInstance().IsValid(m_eFromPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eFromPlayer).GetCities().Find(GetCityID());
    if (GetSubType() == 1 && Player::Manager::GetInstance().IsValid(m_eToPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eToPlayer).GetCities().Find(GetCityID());
    return nullptr;
}

// Linux XP2 RVA 0x2c6ea00
const City::Instance* Cities::GetCity() const {
    if ((GetSubType() == 0 || GetSubType() == 2) && Player::Manager::GetInstance().IsValid(m_eFromPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eFromPlayer).GetCities().Find(GetCityID());
    if (GetSubType() == 1 && Player::Manager::GetInstance().IsValid(m_eToPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eToPlayer).GetCities().Find(GetCityID());
    return nullptr;
}

// Linux XP2 RVA 0x2c6f600
bool Cities::IsEquivalent(const Instance& other) const {
    return GetType() == other.GetType() &&
           GetCityComponentID() == static_cast<const Cities&>(other).GetCityComponentID();
}

// Linux XP2 RVA 0x2c6fe00
bool Cities::ValidateAssociated(Instance& child) const {
    if (child.GetParentID() != GetID()) return false;
    child.SetLocked(true);
    return true;
}

} // namespace GameCore::Diplomacy::Deal::Item
