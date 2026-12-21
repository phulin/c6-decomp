#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Processor.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Manager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/IInstance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "RecycledIDContainer.hpp"
#include "Platform/Memory.hpp"

// Linux XP2 RVA 0x2b099e0
void GameCore::Player::Governors::Uninitialize() {
}

#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/ParentPtr.inl"
#include "RecycledIDContainer.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b09560
GameCore::Player::Governors * Governors::Create() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Player_Governors.cpp",
        127, 51, 0) Governors;
}

// Linux XP2 RVA 0x2b0c910
bool Governors::IsGovernorEstablished(GameCore::Governor::Instance * governor) {
    return governor && governor->IsEstablished();
}

} // namespace GameCore::Player

namespace GameCore::Player {

// Linux XP2 RVA 0x211e090
GameCore::Player::Governors::const_iterator Governors::begin() const {
    return m_aPlayerGovernors.begin();
}

// Linux XP2 RVA 0x211e0a0
GameCore::Player::Governors::const_iterator Governors::end() const {
    return m_aPlayerGovernors.end();
}

// Linux XP2 RVA 0x2428070
const GameCore::Player::GovernorList & Governors::GetGovernors() const {
    return m_aPlayerGovernors;
}

// Linux XP2 RVA 0x242bd00
void Governors::SetTargetGovernor(GameCore::GovernorTypes eGovernor) {
    m_eFavoredGovernor = eGovernor;
}

// Linux XP2 RVA 0x242bd30
void Governors::ChangeDiplomaticFavor(int iDelta) {
    m_iDiplomaticFavor = m_iDiplomaticFavor.get() + iDelta;
}

// Linux XP2 RVA 0x27d80d0
const int Governors::GetGovernorPoints() const {
    return m_iGovernorPoints.get();
}

// Linux XP2 RVA 0x27d8170
bool Governors::HasTitleBeenConsidered() const {
    return m_bTitleConsidered.get();
}

// Linux XP2 RVA 0x29077a0
const int Governors::GetNumGovernors() const {
    return m_aPlayerGovernors.Size();
}

// Linux XP2 RVA 0x2a37f80
bool Governors::GetNeutralizedIndefinitely() const {
    return m_iNeutralizedIndefinitely.get() > 0;
}

// Linux XP2 RVA 0x2b0d860
GameCore::GovernorTypes Governors::GetTargetGovernor() {
    return m_eFavoredGovernor.get();
}

// Linux XP2 RVA 0x2b0d870
int Governors::GetDiplomaticFavor() {
    return m_iDiplomaticFavor.get();
}

// Linux XP2 RVA 0x2b09410
const GameCore::Player::Governors & Governors::Get(GameCore::PlayerTypes ePlayer) {
    return *static_cast<const Governors *>(Manager::GetInstance().GetPlayer(ePlayer).GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b09440
const GameCore::Player::Governors & Governors::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Governors *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b09460
const GameCore::Player::Governors & Governors::Get(const GameCore::Player::IInstance & kPlayer) {
    return *static_cast<const Governors *>(kPlayer.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b09480
GameCore::Player::Governors & Governors::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Governors *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b094b0
GameCore::Player::Governors & Governors::Edit(GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<Governors *>(pkPlayer->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b094d0
GameCore::Player::Governors & Governors::Edit(GameCore::Player::IInstance & kPlayer) {
    return *static_cast<Governors *>(kPlayer.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2b0cbd0
const int Governors::GetBaseTurnsUntilEstablished() const {
    return Context::Globals::GetParameters()->GOVERNOR_BASE_TURNS_TO_ESTABLISH();
}

// Linux XP2 RVA 0x2b099f0
void Governors::Reset() {
    m_iGovernorPoints = 0;
    m_aPlayerGovernors.Clear();
    m_iNeutralizedIndefinitely = 0;
    m_bTitleConsidered = false;
    m_eFavoredGovernor = GovernorTypes::NO_GOVERNOR;
    m_iDiplomaticFavor = 0;
    Definitions::GetGovernorDefinitions();
    m_iMaxGovernorTitles = Definitions::GetGovernorPromotionDefinitions().size();
}

// Linux XP2 RVA 0x2b0c6e0
void Governors::ChangeGovernorPoints(int iDelta) {
    if (!m_pPlayer->IsMajor()) return;
    if (iDelta > 0) {
        m_iGovernorPoints = m_iGovernorPoints.get() + iDelta;
        if (m_iGovernorPoints.get() > m_iMaxGovernorTitles)
            m_iGovernorPoints = m_iMaxGovernorTitles;
        HandleGovernorTitleMessaging();
    }
    Reporting::Event::Send(Reporting::Event::Type(0xda3ef23du),
        static_cast<int>(m_pPlayer->GetID()), iDelta);
}

// Linux XP2 RVA 0x2b0af40
void Governors::SetTitleConsidered(bool bConsidered) {
    m_bTitleConsidered = bConsidered;
    Processor::UpdateEndTurnBlockingState(*m_pPlayer);
}

// Linux XP2 RVA 0x2b0c5e0
void Governors::NeutralizeGovernor(Governor::Instance* governor, int duration) {
    if (governor) {
        if (!HasGovernor(governor->GetType())) return;
        if (governor->GetAssignedCity()) UnassignGovernor(governor, false, true);
        governor->ChangeNeutralizedTurns(duration);
    } else if (duration < 0) {
        for (auto it = m_aPlayerGovernors.Begin(); it != m_aPlayerGovernors.End(); ++it)
            UnassignGovernor(&*it, false, true);
    }
}

// Linux XP2 RVA 0x2b0c790
void Governors::HandleGovernorTitleMessaging() {
    SetTitleConsidered(false);
    m_pPlayer->GetID();
    const bool appoint = CanAppoint();
    const bool promote = CanPromote();
    if (appoint) {
        if (promote) {
            const auto id = m_pPlayer->GetID();
            Reporting::Notification::Send(id, Reporting::Notification::Type(0x66b458a0u));
        } else {
            const int cities = static_cast<int>(m_pPlayer->GetCities().GetCount());
            if (GetNumGovernors() >= cities) return;
            const auto id = m_pPlayer->GetID();
            Reporting::Notification::Send(id, Reporting::Notification::Type(0x77af5297u));
        }
        Processor::UpdateEndTurnBlockingState(*m_pPlayer);
    } else if (promote) {
        const auto id = m_pPlayer->GetID();
        Reporting::Notification::Send(id, Reporting::Notification::Type(0xe713cfb6u));
    }
}

// Linux XP2 RVA 0x2b0c920
bool Governors::HaveIdleGovernors() const {
    const int cities = static_cast<int>(m_pPlayer->GetCities().GetCount());
    int assigned = 0;
    bool idle = false;
    auto envoy = GovernorTypes::NO_GOVERNOR;
    for (auto it = m_aPlayerGovernors.Begin(); it != m_aPlayerGovernors.End(); ++it) {
        if (const auto* city = it->GetAssignedCity()) {
            const auto owner = city->GetOwner();
            if (owner == m_pPlayer->GetID()) ++assigned;
        } else if (it->GetNeutralizedTurns() <= 0) {
            idle = true;
            if (it->IsGovernCityState()) envoy = it->GetType();
        }
    }
    if (idle && cities > assigned) return true;
    if (envoy == GovernorTypes::NO_GOVERNOR) return false;
    for (auto* const& minor : Manager::GetInstance().GetAliveMinors()) {
        if (!minor->GetInfluence().CanReceiveInfluence() ||
            !m_pPlayer->GetDiplomacy().HasMet(minor->GetID())) continue;
        for (const auto& city : minor->GetCities())
            if (CanAssignGovernor(envoy, city.GetComponentID(), nullptr)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b0cbe0
void Governors::ChangeNeutralizedIndefinitely(int delta) {
    auto& count = m_iNeutralizedIndefinitely.edit();
    count = static_cast<int>(static_cast<unsigned>(count) + delta);
    for (auto it = m_aPlayerGovernors.Begin(); it != m_aPlayerGovernors.End(); ++it) {
        Reporting::Event::Type event(0xcb6c9e05u);
        const auto id = m_pPlayer->GetID();
        Reporting::Event::Send(event, static_cast<int>(id), static_cast<int>(it->GetType()));
    }
}

} // namespace GameCore::Player
