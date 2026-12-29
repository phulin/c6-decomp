#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::DiplomaticAction::GetTypeHash() const {
    return m_DiplomaticActionTypeHash;
}
inline int32 GameCore::Definition::DiplomaticAction::GetCost() const {
    return m_Cost;
}
inline uint32 GameCore::Definition::DiplomaticAction::GetDiplomaticActionTypeHash() const {
    return m_DiplomaticActionTypeHash;
}
inline int32 GameCore::Definition::DiplomaticAction::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::DiplomaticAction::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DiplomaticAction::SetIsAgreement(bool agreement) {
    this->m_Agreement = agreement;
}
inline void GameCore::Definition::DiplomaticAction::SetCaptureWarmongerPercent(int32 captureWarmongerPercent) {
    this->m_CaptureWarmongerPercent = captureWarmongerPercent;
}
inline void GameCore::Definition::DiplomaticAction::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::DiplomaticAction::SetDenouncementTurnsRequired(int32 denouncementTurnsRequired) {
    this->m_DenouncementTurnsRequired = denouncementTurnsRequired;
}
inline void GameCore::Definition::DiplomaticAction::SetDuration(int32 duration) {
    this->m_Duration = duration;
}
inline void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDefensivePact(bool noCurrentDefensivePact) {
    this->m_NoCurrentDefensivePact = noCurrentDefensivePact;
}
inline void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDelegation(bool noCurrentDelegation) {
    this->m_NoCurrentDelegation = noCurrentDelegation;
}
inline void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDenunciation(bool noCurrentDenunciation) {
    this->m_NoCurrentDenunciation = noCurrentDenunciation;
}
inline void GameCore::Definition::DiplomaticAction::SetIsNoCurrentDOF(bool noCurrentDOF) {
    this->m_NoCurrentDOF = noCurrentDOF;
}
inline void GameCore::Definition::DiplomaticAction::SetIsNoCurrentEmbassy(bool noCurrentEmbassy) {
    this->m_NoCurrentEmbassy = noCurrentEmbassy;
}
inline void GameCore::Definition::DiplomaticAction::SetIsNoCurrentOpenBorders(bool noCurrentOpenBorders) {
    this->m_NoCurrentOpenBorders = noCurrentOpenBorders;
}
inline void GameCore::Definition::DiplomaticAction::SetIsNoCurrentResearchAgreement(bool noCurrentResearchAgreement) {
    this->m_NoCurrentResearchAgreement = noCurrentResearchAgreement;
}
inline void GameCore::Definition::DiplomaticAction::SetRazeWarmongerPercent(int32 razeWarmongerPercent) {
    this->m_RazeWarmongerPercent = razeWarmongerPercent;
}
inline void GameCore::Definition::DiplomaticAction::SetIsRequiresAdjacentEmpires(bool requiresAdjacentEmpires) {
    this->m_RequiresAdjacentEmpires = requiresAdjacentEmpires;
}
inline void GameCore::Definition::DiplomaticAction::SetIsRequiresAlliance(bool requiresAlliance) {
    this->m_RequiresAlliance = requiresAlliance;
}
inline void GameCore::Definition::DiplomaticAction::SetIsRequiresArchaeologyIntrusion(bool requiresArchaeologyIntrusion) {
    this->m_RequiresArchaeologyIntrusion = requiresArchaeologyIntrusion;
}
inline void GameCore::Definition::DiplomaticAction::SetIsRequiresCapitalPath(bool requiresCapitalPath) {
    this->m_RequiresCapitalPath = requiresCapitalPath;
}
inline void GameCore::Definition::DiplomaticAction::SetIsRequiresConvertedCity(bool requiresConvertedCity) {
    this->m_RequiresConvertedCity = requiresConvertedCity;
}
inline void GameCore::Definition::DiplomaticAction::SetIsRequiresEspionageIntrusion(bool requiresEspionageIntrusion) {
    this->m_RequiresEspionageIntrusion = requiresEspionageIntrusion;
}
inline void GameCore::Definition::DiplomaticAction::SetRequiresLeadXEras(int32 requiresLeadXEras) {
    this->m_RequiresLeadXEras = requiresLeadXEras;
}
inline void GameCore::Definition::DiplomaticAction::SetIsRequiresOccupiedCity(bool requiresOccupiedCity) {
    this->m_RequiresOccupiedCity = requiresOccupiedCity;
}
inline void GameCore::Definition::DiplomaticAction::SetIsRequiresOccupiedFriendlyCity(bool requiresOccupiedFriendlyCity) {
    this->m_RequiresOccupiedFriendlyCity = requiresOccupiedFriendlyCity;
}
inline void GameCore::Definition::DiplomaticAction::SetIsRequiresTeamMembership(bool requiresTeamMembership) {
    this->m_RequiresTeamMembership = requiresTeamMembership;
}
inline void GameCore::Definition::DiplomaticAction::SetIsRequiresWarOnAlliedCityState(bool requiresWarOnAlliedCityState) {
    this->m_RequiresWarOnAlliedCityState = requiresWarOnAlliedCityState;
}
inline void GameCore::Definition::DiplomaticAction::SetWarmongerPercent(int32 warmongerPercent) {
    this->m_WarmongerPercent = warmongerPercent;
}
inline void GameCore::Definition::DiplomaticAction::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::DiplomaticAction::GetDenouncementTurnsRequired() const {
    return m_DenouncementTurnsRequired;
}
inline int32 GameCore::Definition::DiplomaticAction::GetRequiresLeadXEras() const {
    return m_RequiresLeadXEras;
}
inline bool GameCore::Definition::DiplomaticAction::IsNoCurrentDelegation() const {
    return m_NoCurrentDelegation;
}
inline bool GameCore::Definition::DiplomaticAction::IsNoCurrentEmbassy() const {
    return m_NoCurrentEmbassy;
}
inline bool GameCore::Definition::DiplomaticAction::IsNoCurrentOpenBorders() const {
    return m_NoCurrentOpenBorders;
}
inline bool GameCore::Definition::DiplomaticAction::IsNoCurrentDenunciation() const {
    return m_NoCurrentDenunciation;
}
inline bool GameCore::Definition::DiplomaticAction::IsNoCurrentDOF() const {
    return m_NoCurrentDOF;
}
inline bool GameCore::Definition::DiplomaticAction::IsNoCurrentDefensivePact() const {
    return m_NoCurrentDefensivePact;
}
inline bool GameCore::Definition::DiplomaticAction::IsRequiresAlliance() const {
    return m_RequiresAlliance;
}
inline bool GameCore::Definition::DiplomaticAction::IsRequiresTeamMembership() const {
    return m_RequiresTeamMembership;
}
inline bool GameCore::Definition::DiplomaticAction::IsRequiresConvertedCity() const {
    return m_RequiresConvertedCity;
}
inline bool GameCore::Definition::DiplomaticAction::IsRequiresOccupiedCity() const {
    return m_RequiresOccupiedCity;
}
inline bool GameCore::Definition::DiplomaticAction::IsRequiresWarOnAlliedCityState() const {
    return m_RequiresWarOnAlliedCityState;
}
inline bool GameCore::Definition::DiplomaticAction::IsRequiresAdjacentEmpires() const {
    return m_RequiresAdjacentEmpires;
}
inline int32 GameCore::Definition::DiplomaticAction::GetWarmongerPercent() const {
    return m_WarmongerPercent;
}
inline int32 GameCore::Definition::DiplomaticAction::GetRazeWarmongerPercent() const {
    return m_RazeWarmongerPercent;
}
inline int32 GameCore::Definition::DiplomaticAction::GetCaptureWarmongerPercent() const {
    return m_CaptureWarmongerPercent;
}
namespace GameCore::Definition {
inline const char * DiplomaticAction::GetDiplomaticActionType() const {
    return m_DiplomaticActionType.c_str();
}
}
namespace GameCore::Definition {
inline void DiplomaticAction::SetDiplomaticActionType(const char * diplomaticActionType) {
    if (diplomaticActionType) {
        m_DiplomaticActionType = diplomaticActionType;
        m_DiplomaticActionTypeHash = GameCore::Utilities::MakeHash(diplomaticActionType);
    } else {
        m_DiplomaticActionType.Empty();
        m_DiplomaticActionTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void DiplomaticAction::SetInitiatorObsoleteCivicReference(const GameCore::Definition::Civic * initiatorObsoleteCivicReference) { m_InitiatorObsoleteCivicReference = initiatorObsoleteCivicReference; }
}
namespace GameCore::Definition {
inline void DiplomaticAction::SetInitiatorPrereqCivicReference(const GameCore::Definition::Civic * initiatorPrereqCivicReference) { m_InitiatorPrereqCivicReference = initiatorPrereqCivicReference; }
}
namespace GameCore::Definition {
inline void DiplomaticAction::SetInitiatorPrereqTechReference(const GameCore::Definition::Technology * initiatorPrereqTechReference) { m_InitiatorPrereqTechReference = initiatorPrereqTechReference; }
}
namespace GameCore::Definition {
inline void DiplomaticAction::SetTargetPrereqCivicReference(const GameCore::Definition::Civic * targetPrereqCivicReference) { m_TargetPrereqCivicReference = targetPrereqCivicReference; }
}
namespace GameCore::Definition {
inline void DiplomaticAction::SetTargetPrereqTechReference(const GameCore::Definition::Technology * targetPrereqTechReference) { m_TargetPrereqTechReference = targetPrereqTechReference; }
}
namespace GameCore::Definition {
inline void DiplomaticAction::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DiplomaticAction::GetTypeName() const { return m_DiplomaticActionType.c_str(); }
}
namespace GameCore::Definition {
inline const char * DiplomaticAction::GetName() const { return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * DiplomaticAction::GetInitiatorPrereqCivic() const { return m_InitiatorPrereqCivic.IsValid() ? m_InitiatorPrereqCivic.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * DiplomaticAction::GetTargetPrereqCivic() const { return m_TargetPrereqCivic.IsValid() ? m_TargetPrereqCivic.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * DiplomaticAction::GetInitiatorObsoleteCivic() const { return m_InitiatorObsoleteCivic.IsValid() ? m_InitiatorObsoleteCivic.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * DiplomaticAction::GetInitiatorPrereqTech() const { return m_InitiatorPrereqTech.IsValid() ? m_InitiatorPrereqTech.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * DiplomaticAction::GetTargetPrereqTech() const { return m_TargetPrereqTech.IsValid() ? m_TargetPrereqTech.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline bool DiplomaticAction::IsNoCurrentResearchAgreement() const { return m_NoCurrentResearchAgreement; }
}
namespace GameCore::Definition {
inline bool DiplomaticAction::IsRequiresOccupiedFriendlyCity() const { return m_RequiresOccupiedFriendlyCity; }
}
namespace GameCore::Definition {
inline bool DiplomaticAction::IsAgreement() const { return m_Agreement; }
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline const DiplomaticStateReferenceCollection & DiplomaticAction::GetValidStates() const {
    return m_ValidStates;
}
}
namespace GameCore::Definition {
inline void DiplomaticAction::SetValidStates(DiplomaticStateReferenceCollection && validStates) {
    m_ValidStates = std::move(validStates);
}
}
