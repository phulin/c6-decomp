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

// Linux XP2 RVA 0x27cdee0
void GameCore::Cache::Player::Diplomacy::Uninitialize() {
}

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

// Linux XP2 RVA 0x27cf020
int Diplomacy::ComputeCityWarmongerPoints(GameCore::Player::ComponentID kCityID, GameCore::PlayerTypes ePreviousOwner, bool bRazeCity) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().ComputeCityWarmongerPoints(GameCore::City::CManager::GetCity(kCityID), ePreviousOwner, static_cast<GameCore::WarTypes>(-1), bRazeCity);
}

// Linux XP2 RVA 0x27cf0b0
int Diplomacy::ComputeDOWWarmongerPoints(GameCore::PlayerTypes eWarRecipient, GameCore::WarTypes warType) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().ComputeDOWWarmongerPoints(eWarRecipient, warType);
}

// Linux XP2 RVA 0x27ceff0
int Diplomacy::ComputeResearchAgreementTurns(GameCore::PlayerTypes eOtherPlayer, GameCore::TechTypes eTech) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().ComputeResearchAgreementTurns(eOtherPlayer, eTech);
}

// Linux XP2 RVA 0x27cef40
int Diplomacy::GetCountSpyMissions() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetMissionHistories().size();
}

// Linux XP2 RVA 0x27cea10
int Diplomacy::GetDeclaredFriendshipTurn(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().GetDeclaredFriendshipTurn(ePlayer);
}

// Linux XP2 RVA 0x27ce9e0
int Diplomacy::GetDenounceTurn(GameCore::PlayerTypes ePlayer) const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().GetDenouncedTurn(ePlayer);
}

// Linux XP2 RVA 0x27cede0
uint Diplomacy::GetNextEscapingSpyID() {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNextEscapingSpy()->GetID();
}

// Linux XP2 RVA 0x27cee10
uint Diplomacy::GetNextPursuedSpyID() {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNextPursuedSpy()->GetID();
}

// Linux XP2 RVA 0x27cee70
const GameCore::Player::CapturedSpy * Diplomacy::GetNthCapturedSpy(int iIndex) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNthCapturedSpy(iIndex);
}

// Linux XP2 RVA 0x27ceed0
const GameCore::Player::OffMapSpy * Diplomacy::GetNthOffMapSpy(int iIndex) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNthOffMapSpy(iIndex);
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

// Linux XP2 RVA 0x27ceea0
int Diplomacy::GetNumSpiesOffMap() const {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetNumSpiesOffMap();
}

// Linux XP2 RVA 0x27cefc0
GameCore::TechTypes Diplomacy::GetResearchAgreementTech(GameCore::PlayerTypes ePlayer) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetDiplomacy().GetResearchAgreementTech(ePlayer);
}

// Linux XP2 RVA 0x27cef00
int Diplomacy::GetSourceTurnsRemaining(GameCore::City::Instance * pkCity) {
    return GameCore::Context::Globals::GetPlayer(m_pkPlayer->GetID()).GetEspionage().GetSourceTurnsRemaining(pkCity);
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
