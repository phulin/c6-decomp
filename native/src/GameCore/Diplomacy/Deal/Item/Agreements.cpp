#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Diplomacy/Deal/Item/Cities.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "lua_State.hpp"

// Linux XP2 RVA 0x2c6d440
bool GameCore::Diplomacy::Deal::Item::Agreements::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6d450
bool GameCore::Diplomacy::Deal::Item::Agreements::HasPossibleAmounts() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6b260
// Linux XP2 RVA 0x2c6b0c0
Agreements::~Agreements() { Revoke(); }

// Linux XP2 RVA 0x2c6d3f0
bool Agreements::HasPossibleValues() const {
    return GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT ||
           GetAgreementType() == AgreementTypes::JOINT_WAR ||
           GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR ||
           GetAgreementType() == AgreementTypes::ALLIANCE;
}

// Linux XP2 RVA 0x2c6b100
void Agreements::Revoke() {
    if (!Game::GetInstance().IsInitialized() || m_iEnactTurn < 0) return;
    m_iEnactTurn = -1;
    auto& from = Context::Globals::GetPlayer(GetFromPlayer());
    auto& to = Context::Globals::GetPlayer(GetToPlayer());
    const auto type = GetAgreementType();
    if (type == AgreementTypes::RESEARCH_AGREEMENT) {
        to.EditDiplomacy().SetResearchAgreementTech(from.GetID(), TechTypes::NO_TECH);
        return;
    }
    if (type == AgreementTypes::JOINT_WAR) {
        const auto target = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
        to.EditDiplomacy().SetFightingJointWar(target, PlayerTypes::NO_PLAYER);
        return;
    }
    if (type == AgreementTypes::DEFENSIVE_PACT) {
        to.EditDiplomacy().SetHasDefensivePact(from.GetID(), false);
        return;
    }
    if (type == AgreementTypes::THIRD_PARTY_WAR) {
        const auto target = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
        from.EditDiplomacy().SetFightingJointWar(target, PlayerTypes::NO_PLAYER);
        to.EditDiplomacy().SetFightingJointWar(target, PlayerTypes::NO_PLAYER);
        return;
    }
    if (type == AgreementTypes::OPEN_BORDERS)
        to.EditDiplomacy().SetHasOpenBordersFrom(from.GetID(), false);
}

// Linux XP2 RVA 0x2c6bcc0
bool Agreements::IsEquivalent(const Instance& other) const {
    bool equivalent = true;
    if (!Instance::IsEquivalent(other) &&
        (!IsBidirectional() || GetType() != other.GetType() || GetSubType() != other.GetSubType()))
        equivalent = false;
    return equivalent;
}

// Linux XP2 RVA 0x2c6bd30
bool Agreements::IsMutuallyExclusiveWith(const Instance& other) const {
    return IsBidirectional() && IsEquivalent(other) &&
           other.GetSubType() != static_cast<uint>(AgreementTypes::MAKE_PEACE);
}

// Linux XP2 RVA 0x2c6d840
bool Agreements::IsAssociatedWith(const Instance& other) const {
    if (other.GetType() == GetType() && other.IsBidirectional() &&
        other.GetToPlayer() == GetFromPlayer() && other.GetFromPlayer() == GetToPlayer() &&
        static_cast<const Agreements&>(other).GetAgreementType() == GetAgreementType())
        return true;

    if (GetAgreementType() == AgreementTypes::MAKE_PEACE &&
        other.GetType() == static_cast<uint>(Types::CITIES)) {
        if (static_cast<const Cities&>(other).GetCity()->IsOccupied(true)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c6d900
bool Agreements::ValidateAssociated(Instance& other) const {
    if (other.GetType() != GetType())
        return GetAgreementType() == AgreementTypes::MAKE_PEACE &&
               other.GetType() == static_cast<uint>(Types::CITIES) &&
               static_cast<const Cities&>(other).GetCity()->IsOccupied(true);

    auto& reverse = static_cast<Agreements&>(other);
    reverse.SetPlayers(GetToPlayer(), GetFromPlayer());
    reverse.EditParameters().Copy(GetParameters(), nullptr, false);
    reverse.SetAgreementType(GetAgreementType());
    reverse.SetValueType(GetValueType());
    reverse.SetDuration(GetDuration());
    reverse.SetLocked(IsLocked());
    return true;
}

} // namespace GameCore::Diplomacy::Deal::Item
