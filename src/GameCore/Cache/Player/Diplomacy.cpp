#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/Cache/Player/Manager.inl"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Cache/Player/Functions.hpp"
#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/WarTypes.hpp"
#include "GameCore/Player/EspionageAccess.inl"
#include "GameCore/Unit/IInstanceID.inl"
#include "auto/GameCore/Player/Espionage.inl"
#include "GameCore/DiplomaticVisibilityTypes.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Entry.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/CapturedSpy.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/MissionHistoryRecord.hpp"
#include "GameCore/Player/OffMapSpy.hpp"
#include "au/GameCore/Cache/Player/Diplomacy.cpp.h"



namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27cde40
Diplomacy::Diplomacy(GameCore::Cache::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer) {}

// Linux XP2 RVA 0x27ce620
void Diplomacy::Update(const GameCore::Cache::PlayerDiplomacy::EventStream::Entry & kEventData, bool) {
    m_kValues = kEventData.m_kValues;
}

// Linux XP2 RVA 0x27cef30
int Diplomacy::GetSpyCapacity() const {
    return m_kValues.m_iSpyCapacity;
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {


} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {
Diplomacy::~Diplomacy() = default;
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27cf080
int Diplomacy::CalcFavorPerTurnFromAlliances() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().CalcFavorPerTurnFromAlliances();
}

// Linux XP2 RVA 0x27cf0b0
int Diplomacy::ComputeDOWWarmongerPoints(GameCore::PlayerTypes eWarRecipient, GameCore::WarTypes warType) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().ComputeDOWWarmongerPoints(eWarRecipient, warType);
}

// Linux XP2 RVA 0x27ceff0
int Diplomacy::ComputeResearchAgreementTurns(GameCore::PlayerTypes eOtherPlayer, GameCore::TechTypes eTech) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().ComputeResearchAgreementTurns(eOtherPlayer, eTech);
}

// Linux XP2 RVA 0x27cea10
int Diplomacy::GetDeclaredFriendshipTurn(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().GetDeclaredFriendshipTurn(ePlayer);
}

// Linux XP2 RVA 0x27ce9e0
int Diplomacy::GetDenounceTurn(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().GetDenouncedTurn(ePlayer);
}

// Linux XP2 RVA 0x27cefc0
GameCore::TechTypes Diplomacy::GetResearchAgreementTech(GameCore::PlayerTypes ePlayer) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().GetResearchAgreementTech(ePlayer);
}

// Linux XP2 RVA 0x27ce8d0
bool Diplomacy::HasDefensivePact(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().HasDefensivePact(ePlayer);
}

// Linux XP2 RVA 0x27ce870
bool Diplomacy::HasDelegationAt(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().HasDelegationAt(ePlayer);
}

// Linux XP2 RVA 0x27ce8a0
bool Diplomacy::HasEmbassyAt(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().HasEmbassyAt(ePlayer);
}

// Linux XP2 RVA 0x27ce970
bool Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().HasOpenBordersFrom(ePlayer);
}

// Linux XP2 RVA 0x27ce940
bool Diplomacy::IsFightingAnyJointWarWith(GameCore::PlayerTypes ePartner) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().IsFightingAnyJointWarWith(ePartner);
}

// Linux XP2 RVA 0x27ce900
bool Diplomacy::IsFightingJointWarAgainst(GameCore::PlayerTypes eTarget, GameCore::PlayerTypes ePartner) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().IsFightingJointWarAgainst(eTarget) == ePartner;
}

// Linux XP2 RVA 0x27cf0e0
bool Diplomacy::IsPromiseMade(GameCore::PlayerTypes eOtherPlayer, GameCore::PromiseTypes ePromiseType) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().IsPromiseMade(eOtherPlayer, ePromiseType, nullptr, nullptr, nullptr);
}

// Linux XP2 RVA 0x27cedb0
bool Diplomacy::IsVisibilitySourceActive(GameCore::PlayerTypes eTargetPlayer, GameCore::DiplomaticVisibilitySources eSource) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().IsVisibilitySourceActive(eTargetPlayer, eSource);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27cf020
int Diplomacy::ComputeCityWarmongerPoints(GameCore::Player::ComponentID kCityID, GameCore::PlayerTypes ePreviousOwner, bool bRazeCity) {
    auto* city = GameCore::City::CManager::GetCity(kCityID);
    auto& diplomacy = GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy();
    return diplomacy.ComputeCityWarmongerPoints(city, ePreviousOwner, static_cast<GameCore::WarTypes>(-1), bRazeCity);
}

// Linux XP2 RVA 0x27cede0
uint Diplomacy::GetNextEscapingSpyID() {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNextEscapingSpy()->GetID();
}

// Linux XP2 RVA 0x27cee10
uint Diplomacy::GetNextPursuedSpyID() {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNextPursuedSpy()->GetID();
}

// Linux XP2 RVA 0x27ceed0
const GameCore::Player::OffMapSpy * Diplomacy::GetNthOffMapSpy(int iIndex) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNthOffMapSpy(iIndex);
}

// Linux XP2 RVA 0x27ceea0
int Diplomacy::GetNumSpiesOffMap() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNumSpiesOffMap();
}

// Linux XP2 RVA 0x27cef00
int Diplomacy::GetSourceTurnsRemaining(GameCore::City::Instance * pkCity) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetSourceTurnsRemaining(pkCity);
}

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

} // namespace GameCore::Cache::Player

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ce720
bool Diplomacy::CanDeclareWarOn(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_bCanDeclareWarOn[static_cast<size_t>(ePlayer)];
    return false;
}

// Linux XP2 RVA 0x27ce760
bool Diplomacy::CanLiberateCityTo(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_bCanLiberateCityTo[static_cast<size_t>(ePlayer)];
    return false;
}

// Linux XP2 RVA 0x27ce7a0
bool Diplomacy::CanMakePeaceWith(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_bCanMakePeaceWith[static_cast<size_t>(ePlayer)];
    return false;
}

// Linux XP2 RVA 0x27ceb50
int Diplomacy::GetAllianceLevel(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAllianceLevel[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cec50
int Diplomacy::GetAlliancePointsPerTurn(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAlliancePointsPerTurn[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cec10
int Diplomacy::GetAllianceTurnsThisLevel(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAlliancePoints[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cebd0
int Diplomacy::GetAllianceTurnsToNextLevel(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAlliancePointsForLevel[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27ced30
int Diplomacy::GetAllianceTurnsUntilExpiration(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAllianceTurnsToExpiration[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27ceb90
int Diplomacy::GetAllianceType(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAllianceType[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27ce9a0
int Diplomacy::GetAtWarChangeTurn(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iAtWarChangeTurn[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cef40
int Diplomacy::GetCountSpyMissions() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetMissionHistories().size();
}

// Linux XP2 RVA 0x27cecf0
int Diplomacy::GetGrievancesWithPlayer(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iGrievances[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cea80
int Diplomacy::GetMetTurn(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iMetTurn[static_cast<size_t>(ePlayer)];
    return -1;
}

// Linux XP2 RVA 0x27cee70
const GameCore::Player::CapturedSpy * Diplomacy::GetNthCapturedSpy(int iIndex) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNthCapturedSpy(iIndex);
}

// Linux XP2 RVA 0x27cef70
const GameCore::Player::MissionHistoryRecord * Diplomacy::GetNthSpyMission(int iIndex) const {
    if (GetCountSpyMissions() > iIndex) return &GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetMissionHistories()[iIndex];
    return nullptr;
}

// Linux XP2 RVA 0x27cee40
int Diplomacy::GetNumSpiesCaptured() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNumSpiesCaptured();
}

// Linux XP2 RVA 0x27ced70
GameCore::DiplomaticVisibilityTypes Diplomacy::GetVisibilityOn(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_diplomaticVisibility[static_cast<size_t>(ePlayer)];
    return static_cast<GameCore::DiplomaticVisibilityTypes>(-1);
}

// Linux XP2 RVA 0x27cea40
bool Diplomacy::HasMet(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_iMetTurn[static_cast<size_t>(ePlayer)] != -1;
    return false;
}

// Linux XP2 RVA 0x27ce6e0
bool Diplomacy::IsAtWarWith(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_bAtWarWith[static_cast<size_t>(ePlayer)];
    return false;
}

// Linux XP2 RVA 0x27ce640
bool Diplomacy::IsAtWarWithHumans() const {
    for (auto& instance : GameCore::Cache::Player::Manager::GetInstance().GetAlive()) {
        if (instance->GetID() != m_pkPlayer->GetID() && instance->IsHuman() && IsAtWarWith(instance->GetID())) return true;
    }
    return false;
}

// Linux XP2 RVA 0x27ce820
bool Diplomacy::IsDiplomaticActionValid(GameCore::AI::DiplomaticActions action, GameCore::PlayerTypes eTargetPlayer, ::Data::TypedVariantMap * pkResults) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().IsDiplomaticActionValid(action, eTargetPlayer, true, false, false, pkResults, true);
}

// Linux XP2 RVA 0x27ce7e0
bool Diplomacy::IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const {
    if (GameCore::Cache::Player::Manager::GetInstance().IsValid(ePlayer)) return m_kValues.m_bIsEnforcingBorders[static_cast<size_t>(ePlayer)];
    return false;
}

} // namespace GameCore::Cache::Player

void GameCore::Cache::Player::Diplomacy::Uninitialize() {
}

namespace GameCore::Cache::Player {

// Linux XP2 RVA 0x27ceac0
int Diplomacy::GetNumPlayersMet() const {
    int result;
    auto& aliveIDs = GameCore::Cache::Player::Manager::GetInstance().GetAliveIDs();
    auto* begin2 = aliveIDs.begin();
    auto* end2 = aliveIDs.end();
    if (begin2 != end2) {
        GameCore::PlayerTypes * it2 = const_cast<GameCore::PlayerTypes *>(begin2);
        int i2 = 0;
        do {
            if (*it2 != m_pkPlayer->GetID()) {
                result = (HasMet(*it2) ? i2 + (!GameCore::Cache::Player::Manager::GetInstance().IsBarbarian(*it2)) : i2);
            } else {
                result = i2;
            }
            ++it2;
            i2 = result;
        } while (end2 != it2);
        return i2;
    }
    return 0;
}

} // namespace GameCore::Cache::Player

#ifdef _MSC_VER

namespace GameCore::Cache::Player {

::String::Basic Diplomacy::GetAlliancePointsTooltip(PlayerTypes player) const {
    if (Manager::GetInstance().IsValid(player))
        return m_kValues.m_sAlliancePointTooltips[static_cast<size_t>(player)];
    return "";
}

} // namespace GameCore::Cache::Player
#endif
