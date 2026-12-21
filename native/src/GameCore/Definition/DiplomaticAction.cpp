#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2017fb0
uint32 GameCore::Definition::DiplomaticAction::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2018070
uint32 GameCore::Definition::DiplomaticAction::GetTypeHash() const {
    return m_DiplomaticActionTypeHash;
}

// Linux XP2 RVA 0x206f950
int32 GameCore::Definition::DiplomaticAction::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x208c4f0
uint32 GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const {
    return m_DiplomaticActionTypeHash;
}

// Linux XP2 RVA 0x2112ec0
int32 GameCore::Definition::DiplomaticAction::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x222b9d0
void GameCore::Definition::DiplomaticAction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222b9e0
void GameCore::Definition::DiplomaticAction::SetIsAgreement(bool agreement) {
    this->m_Agreement = agreement;
}

// Linux XP2 RVA 0x222ba00
void GameCore::Definition::DiplomaticAction::SetCaptureWarmongerPercent(int32 captureWarmongerPercent) {
    this->m_CaptureWarmongerPercent = captureWarmongerPercent;
}

// Linux XP2 RVA 0x222ba10
void GameCore::Definition::DiplomaticAction::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x222ba20
void GameCore::Definition::DiplomaticAction::SetDenouncementTurnsRequired(int32 denouncementTurnsRequired) {
    this->m_DenouncementTurnsRequired = denouncementTurnsRequired;
}

// Linux XP2 RVA 0x222ba30
void GameCore::Definition::DiplomaticAction::SetDuration(int32 duration) {
    this->m_Duration = duration;
}

// Linux XP2 RVA 0x222ba40
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDefensivePact(bool noCurrentDefensivePact) {
    this->m_NoCurrentDefensivePact = noCurrentDefensivePact;
}

// Linux XP2 RVA 0x222ba60
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDelegation(bool noCurrentDelegation) {
    this->m_NoCurrentDelegation = noCurrentDelegation;
}

// Linux XP2 RVA 0x222ba80
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDenunciation(bool noCurrentDenunciation) {
    this->m_NoCurrentDenunciation = noCurrentDenunciation;
}

// Linux XP2 RVA 0x222baa0
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDOF(bool noCurrentDOF) {
    this->m_NoCurrentDOF = noCurrentDOF;
}

// Linux XP2 RVA 0x222bac0
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentEmbassy(bool noCurrentEmbassy) {
    this->m_NoCurrentEmbassy = noCurrentEmbassy;
}

// Linux XP2 RVA 0x222bae0
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentOpenBorders(bool noCurrentOpenBorders) {
    this->m_NoCurrentOpenBorders = noCurrentOpenBorders;
}

// Linux XP2 RVA 0x222bb00
void GameCore::Definition::DiplomaticAction::SetIsNoCurrentResearchAgreement(bool noCurrentResearchAgreement) {
    this->m_NoCurrentResearchAgreement = noCurrentResearchAgreement;
}

// Linux XP2 RVA 0x222bb20
void GameCore::Definition::DiplomaticAction::SetRazeWarmongerPercent(int32 razeWarmongerPercent) {
    this->m_RazeWarmongerPercent = razeWarmongerPercent;
}

// Linux XP2 RVA 0x222bb30
void GameCore::Definition::DiplomaticAction::SetIsRequiresAdjacentEmpires(bool requiresAdjacentEmpires) {
    this->m_RequiresAdjacentEmpires = requiresAdjacentEmpires;
}

// Linux XP2 RVA 0x222bb50
void GameCore::Definition::DiplomaticAction::SetIsRequiresAlliance(bool requiresAlliance) {
    this->m_RequiresAlliance = requiresAlliance;
}

// Linux XP2 RVA 0x222bb70
void GameCore::Definition::DiplomaticAction::SetIsRequiresArchaeologyIntrusion(bool requiresArchaeologyIntrusion) {
    this->m_RequiresArchaeologyIntrusion = requiresArchaeologyIntrusion;
}

// Linux XP2 RVA 0x222bb90
void GameCore::Definition::DiplomaticAction::SetIsRequiresCapitalPath(bool requiresCapitalPath) {
    this->m_RequiresCapitalPath = requiresCapitalPath;
}

// Linux XP2 RVA 0x222bbb0
void GameCore::Definition::DiplomaticAction::SetIsRequiresConvertedCity(bool requiresConvertedCity) {
    this->m_RequiresConvertedCity = requiresConvertedCity;
}

// Linux XP2 RVA 0x222bbd0
void GameCore::Definition::DiplomaticAction::SetIsRequiresEspionageIntrusion(bool requiresEspionageIntrusion) {
    this->m_RequiresEspionageIntrusion = requiresEspionageIntrusion;
}

// Linux XP2 RVA 0x222bbf0
void GameCore::Definition::DiplomaticAction::SetRequiresLeadXEras(int32 requiresLeadXEras) {
    this->m_RequiresLeadXEras = requiresLeadXEras;
}

// Linux XP2 RVA 0x222bc00
void GameCore::Definition::DiplomaticAction::SetIsRequiresOccupiedCity(bool requiresOccupiedCity) {
    this->m_RequiresOccupiedCity = requiresOccupiedCity;
}

// Linux XP2 RVA 0x222bc20
void GameCore::Definition::DiplomaticAction::SetIsRequiresOccupiedFriendlyCity(bool requiresOccupiedFriendlyCity) {
    this->m_RequiresOccupiedFriendlyCity = requiresOccupiedFriendlyCity;
}

// Linux XP2 RVA 0x222bc40
void GameCore::Definition::DiplomaticAction::SetIsRequiresTeamMembership(bool requiresTeamMembership) {
    this->m_RequiresTeamMembership = requiresTeamMembership;
}

// Linux XP2 RVA 0x222bc60
void GameCore::Definition::DiplomaticAction::SetIsRequiresWarOnAlliedCityState(bool requiresWarOnAlliedCityState) {
    this->m_RequiresWarOnAlliedCityState = requiresWarOnAlliedCityState;
}

// Linux XP2 RVA 0x222bc80
void GameCore::Definition::DiplomaticAction::SetWarmongerPercent(int32 warmongerPercent) {
    this->m_WarmongerPercent = warmongerPercent;
}

// Linux XP2 RVA 0x22bdb90
void GameCore::Definition::DiplomaticAction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2ab6d60
int32 GameCore::Definition::DiplomaticAction::GetDenouncementTurnsRequired() const {
    return m_DenouncementTurnsRequired;
}

// Linux XP2 RVA 0x2ab6d90
int32 GameCore::Definition::DiplomaticAction::GetRequiresLeadXEras() const {
    return m_RequiresLeadXEras;
}

// Linux XP2 RVA 0x2ab6dd0
int32 GameCore::Definition::DiplomaticAction::GetDuration() const {
    return m_Duration;
}

// Linux XP2 RVA 0x2ab6f70
bool GameCore::Definition::DiplomaticAction::IsNoCurrentDelegation() const {
    return m_NoCurrentDelegation;
}

// Linux XP2 RVA 0x2ab6f80
bool GameCore::Definition::DiplomaticAction::IsNoCurrentEmbassy() const {
    return m_NoCurrentEmbassy;
}

// Linux XP2 RVA 0x2ab6f90
bool GameCore::Definition::DiplomaticAction::IsNoCurrentOpenBorders() const {
    return m_NoCurrentOpenBorders;
}

// Linux XP2 RVA 0x2ab6fa0
bool GameCore::Definition::DiplomaticAction::IsNoCurrentDenunciation() const {
    return m_NoCurrentDenunciation;
}

// Linux XP2 RVA 0x2ab6fb0
bool GameCore::Definition::DiplomaticAction::IsNoCurrentDOF() const {
    return m_NoCurrentDOF;
}

// Linux XP2 RVA 0x2ab6fd0
bool GameCore::Definition::DiplomaticAction::IsNoCurrentDefensivePact() const {
    return m_NoCurrentDefensivePact;
}

// Linux XP2 RVA 0x2ab6fe0
bool GameCore::Definition::DiplomaticAction::IsRequiresAlliance() const {
    return m_RequiresAlliance;
}

// Linux XP2 RVA 0x2ab7030
bool GameCore::Definition::DiplomaticAction::IsRequiresTeamMembership() const {
    return m_RequiresTeamMembership;
}

// Linux XP2 RVA 0x2ab7050
bool GameCore::Definition::DiplomaticAction::IsRequiresConvertedCity() const {
    return m_RequiresConvertedCity;
}

// Linux XP2 RVA 0x2ab7060
bool GameCore::Definition::DiplomaticAction::IsRequiresOccupiedCity() const {
    return m_RequiresOccupiedCity;
}

// Linux XP2 RVA 0x2ab7080
bool GameCore::Definition::DiplomaticAction::IsRequiresWarOnAlliedCityState() const {
    return m_RequiresWarOnAlliedCityState;
}

// Linux XP2 RVA 0x2ab7090
bool GameCore::Definition::DiplomaticAction::IsRequiresAdjacentEmpires() const {
    return m_RequiresAdjacentEmpires;
}

// Linux XP2 RVA 0x2ab7410
int32 GameCore::Definition::DiplomaticAction::GetWarmongerPercent() const {
    return m_WarmongerPercent;
}

// Linux XP2 RVA 0x2ab7450
int32 GameCore::Definition::DiplomaticAction::GetRazeWarmongerPercent() const {
    return m_RazeWarmongerPercent;
}

// Linux XP2 RVA 0x2ab7460
int32 GameCore::Definition::DiplomaticAction::GetCaptureWarmongerPercent() const {
    return m_CaptureWarmongerPercent;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x206f030
const char * DiplomaticAction::GetDiplomaticActionType() const {
    return m_DiplomaticActionType.c_str();
}

// Linux XP2 RVA 0x21f23a0
void DiplomaticAction::SetCivilopediaKey(const char * civilopediaKey) {
    if (civilopediaKey) m_CivilopediaKey = civilopediaKey;
    else m_CivilopediaKey.Clear();
}

// Linux XP2 RVA 0x21f2400
void DiplomaticAction::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21f2460
void DiplomaticAction::SetDiplomaticActionType(const char * diplomaticActionType) {
    if (diplomaticActionType) m_DiplomaticActionType = diplomaticActionType;
    else m_DiplomaticActionType.Empty();
    m_DiplomaticActionTypeHash = diplomaticActionType ? GameCore::Utilities::MakeHash(diplomaticActionType) : 0;
}

// Linux XP2 RVA 0x21f24a0
void DiplomaticAction::SetInitiatorObsoleteCivic(const char * initiatorObsoleteCivic) {
    if (initiatorObsoleteCivic) m_InitiatorObsoleteCivic = initiatorObsoleteCivic;
    else m_InitiatorObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x21f2500
void DiplomaticAction::SetInitiatorPrereqCivic(const char * initiatorPrereqCivic) {
    if (initiatorPrereqCivic) m_InitiatorPrereqCivic = initiatorPrereqCivic;
    else m_InitiatorPrereqCivic.Clear();
}

// Linux XP2 RVA 0x21f2560
void DiplomaticAction::SetInitiatorPrereqTech(const char * initiatorPrereqTech) {
    if (initiatorPrereqTech) m_InitiatorPrereqTech = initiatorPrereqTech;
    else m_InitiatorPrereqTech.Clear();
}

// Linux XP2 RVA 0x21f25c0
void DiplomaticAction::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}

// Linux XP2 RVA 0x21f2630
void DiplomaticAction::SetTargetPrereqCivic(const char * targetPrereqCivic) {
    if (targetPrereqCivic) m_TargetPrereqCivic = targetPrereqCivic;
    else m_TargetPrereqCivic.Clear();
}

// Linux XP2 RVA 0x21f26a0
void DiplomaticAction::SetTargetPrereqTech(const char * targetPrereqTech) {
    if (targetPrereqTech) m_TargetPrereqTech = targetPrereqTech;
    else m_TargetPrereqTech.Clear();
}

// Linux XP2 RVA 0x21f2710
void DiplomaticAction::SetUIGroup(const char * uIGroup) {
    if (uIGroup) m_UIGroup = uIGroup;
    else m_UIGroup.Clear();
}

// Linux XP2 RVA 0x228bc10
void DiplomaticAction::SetInitiatorObsoleteCivicReference(const GameCore::Definition::Civic * initiatorObsoleteCivicReference) { m_InitiatorObsoleteCivicReference = initiatorObsoleteCivicReference; }

// Linux XP2 RVA 0x228bc40
void DiplomaticAction::SetInitiatorPrereqCivicReference(const GameCore::Definition::Civic * initiatorPrereqCivicReference) { m_InitiatorPrereqCivicReference = initiatorPrereqCivicReference; }

// Linux XP2 RVA 0x228bc70
void DiplomaticAction::SetInitiatorPrereqTechReference(const GameCore::Definition::Technology * initiatorPrereqTechReference) { m_InitiatorPrereqTechReference = initiatorPrereqTechReference; }

// Linux XP2 RVA 0x228bca0
void DiplomaticAction::SetTargetPrereqCivicReference(const GameCore::Definition::Civic * targetPrereqCivicReference) { m_TargetPrereqCivicReference = targetPrereqCivicReference; }

// Linux XP2 RVA 0x228bcd0
void DiplomaticAction::SetTargetPrereqTechReference(const GameCore::Definition::Technology * targetPrereqTechReference) { m_TargetPrereqTechReference = targetPrereqTechReference; }

// Linux XP2 RVA 0x231b7c0
void DiplomaticAction::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b7f0
const char * DiplomaticAction::GetTypeName() const { return m_DiplomaticActionType.c_str(); }

// Linux XP2 RVA 0x295c650
const char * DiplomaticAction::GetName() const { return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2ab6e80
const char * DiplomaticAction::GetInitiatorPrereqCivic() const { return m_InitiatorPrereqCivic.IsValid() ? m_InitiatorPrereqCivic.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2ab6eb0
const char * DiplomaticAction::GetTargetPrereqCivic() const { return m_TargetPrereqCivic.IsValid() ? m_TargetPrereqCivic.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2ab6ee0
const char * DiplomaticAction::GetInitiatorObsoleteCivic() const { return m_InitiatorObsoleteCivic.IsValid() ? m_InitiatorObsoleteCivic.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2ab6f10
const char * DiplomaticAction::GetInitiatorPrereqTech() const { return m_InitiatorPrereqTech.IsValid() ? m_InitiatorPrereqTech.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2ab6f40
const char * DiplomaticAction::GetTargetPrereqTech() const { return m_TargetPrereqTech.IsValid() ? m_TargetPrereqTech.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2ab6fc0
bool DiplomaticAction::IsNoCurrentResearchAgreement() const { return m_NoCurrentResearchAgreement; }

// Linux XP2 RVA 0x2ab7070
bool DiplomaticAction::IsRequiresOccupiedFriendlyCity() const { return m_RequiresOccupiedFriendlyCity; }

// Linux XP2 RVA 0x2c6daa0
bool DiplomaticAction::IsAgreement() const { return m_Agreement; }

// Linux XP2 RVA 0x222b850
DiplomaticAction::DiplomaticAction() = default;

// Linux XP2 RVA 0x227a640
// Linux XP2 RVA 0x227a6d0
DiplomaticAction::~DiplomaticAction() = default;

// Linux XP2 RVA 0x2096f30
const DiplomaticStateReferenceCollection & DiplomaticAction::GetValidStates() const {
    return m_ValidStates;
}

// Linux XP2 RVA 0x228bfc0
void DiplomaticAction::SetValidStates(DiplomaticStateReferenceCollection && validStates) {
    m_ValidStates = std::move(validStates);
}

} // namespace GameCore::Definition
