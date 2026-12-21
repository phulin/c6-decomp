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

// Linux XP2 RVA 0x2b099e0
void GameCore::Player::Governors::Uninitialize() {
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b09560
GameCore::Player::Governors * Governors::Create() { return new Governors; }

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
    Reporting::Event::Type event(0xda3ef23du);
    Reporting::Event::Send(event, static_cast<int>(m_pPlayer->GetID()), iDelta);
}

// Linux XP2 RVA 0x2b0af40
void Governors::SetTitleConsidered(bool bConsidered) {
    m_bTitleConsidered = bConsidered;
    Processor::UpdateEndTurnBlockingState(*m_pPlayer);
}

} // namespace GameCore::Player
