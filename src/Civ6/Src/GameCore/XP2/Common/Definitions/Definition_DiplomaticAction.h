#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class DiplomaticAction final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DiplomaticActionTypeHash;
    int32 m_CaptureWarmongerPercent;
    int32 m_Cost;
    int32 m_DenouncementTurnsRequired;
    int32 m_Duration;
    int32 m_RazeWarmongerPercent;
    int32 m_RequiresLeadXEras;
    int32 m_WarmongerPercent;
    ::String::Basic m_DiplomaticActionType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CivilopediaKey;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InitiatorObsoleteCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InitiatorPrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InitiatorPrereqTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Name;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TargetPrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TargetPrereqTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_UIGroup;
    bool m_Agreement : 1;
    bool m_NoCurrentDefensivePact : 1;
    bool m_NoCurrentDelegation : 1;
    bool m_NoCurrentDenunciation : 1;
    bool m_NoCurrentDOF : 1;
    bool m_NoCurrentEmbassy : 1;
    bool m_NoCurrentOpenBorders : 1;
    bool m_NoCurrentResearchAgreement : 1;
    bool m_RequiresAdjacentEmpires : 1;
    bool m_RequiresAlliance : 1;
    bool m_RequiresArchaeologyIntrusion : 1;
    bool m_RequiresCapitalPath : 1;
    bool m_RequiresConvertedCity : 1;
    bool m_RequiresEspionageIntrusion : 1;
    bool m_RequiresOccupiedCity : 1;
    bool m_RequiresOccupiedFriendlyCity : 1;
    bool m_RequiresTeamMembership : 1;
    bool m_RequiresWarOnAlliedCityState : 1;
    const GameCore::Definition::Civic * m_InitiatorObsoleteCivicReference;
    const GameCore::Definition::Civic * m_InitiatorPrereqCivicReference;
    const GameCore::Definition::Technology * m_InitiatorPrereqTechReference;
    const GameCore::Definition::Civic * m_TargetPrereqCivicReference;
    const GameCore::Definition::Technology * m_TargetPrereqTechReference;
    GameCore::Definition::DiplomaticStateReferenceCollection m_ValidStates;
public:
    // XP2 declaration 0x222b850
    DiplomaticAction() = default;
    // XP2 declaration 0x227a640
    // XP2 declaration 0x227a6d0
    DiplomaticAction(const GameCore::Definition::DiplomaticAction &);
    DiplomaticAction(GameCore::Definition::DiplomaticAction &&);
    GameCore::Definition::DiplomaticAction & operator=(const GameCore::Definition::DiplomaticAction &);
    GameCore::Definition::DiplomaticAction & operator=(GameCore::Definition::DiplomaticAction &&);
    // XP2 declaration 0x2112ec0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222b9d0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2017fb0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bdb90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2018070
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b7f0
    const char * GetTypeName() const;
    // XP2 declaration 0x2c6daa0
    bool IsAgreement() const;
    // XP2 declaration 0x222b9e0
    void SetIsAgreement(bool agreement);
    // XP2 declaration 0x2ab7460
    int32 GetCaptureWarmongerPercent() const;
    // XP2 declaration 0x222ba00
    void SetCaptureWarmongerPercent(int32 captureWarmongerPercent);
    const char * GetCivilopediaKey() const;
    // XP2 declaration 0x21f23a0
    void SetCivilopediaKey(const char * civilopediaKey);
    // XP2 declaration 0x206f950
    int32 GetCost() const;
    // XP2 declaration 0x222ba10
    void SetCost(int32 cost);
    // XP2 declaration 0x2ab6d60
    int32 GetDenouncementTurnsRequired() const;
    // XP2 declaration 0x222ba20
    void SetDenouncementTurnsRequired(int32 denouncementTurnsRequired);
    const char * GetDescription() const;
    // XP2 declaration 0x21f2400
    void SetDescription(const char * description);
    // XP2 declaration 0x206f030
    const char * GetDiplomaticActionType() const;
    // XP2 declaration 0x208c4f0
    uint32 GetDiplomaticActionTypeHash() const;
    // XP2 declaration 0x21f2460
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x2ab6dd0
    int32 GetDuration() const;
    // XP2 declaration 0x222ba30
    void SetDuration(int32 duration);
    // XP2 declaration 0x2ab6ee0
    const char * GetInitiatorObsoleteCivic() const;
    // XP2 declaration 0x21f24a0
    void SetInitiatorObsoleteCivic(const char * initiatorObsoleteCivic);
    // XP2 declaration 0x2ab6e80
    const char * GetInitiatorPrereqCivic() const;
    // XP2 declaration 0x21f2500
    void SetInitiatorPrereqCivic(const char * initiatorPrereqCivic);
    // XP2 declaration 0x2ab6f10
    const char * GetInitiatorPrereqTech() const;
    // XP2 declaration 0x21f2560
    void SetInitiatorPrereqTech(const char * initiatorPrereqTech);
    // XP2 declaration 0x295c650
    const char * GetName() const;
    // XP2 declaration 0x21f25c0
    void SetName(const char * name);
    // XP2 declaration 0x2ab6fd0
    bool IsNoCurrentDefensivePact() const;
    // XP2 declaration 0x222ba40
    void SetIsNoCurrentDefensivePact(bool noCurrentDefensivePact);
    // XP2 declaration 0x2ab6f70
    bool IsNoCurrentDelegation() const;
    // XP2 declaration 0x222ba60
    void SetIsNoCurrentDelegation(bool noCurrentDelegation);
    // XP2 declaration 0x2ab6fa0
    bool IsNoCurrentDenunciation() const;
    // XP2 declaration 0x222ba80
    void SetIsNoCurrentDenunciation(bool noCurrentDenunciation);
    // XP2 declaration 0x2ab6fb0
    bool IsNoCurrentDOF() const;
    // XP2 declaration 0x222baa0
    void SetIsNoCurrentDOF(bool noCurrentDOF);
    // XP2 declaration 0x2ab6f80
    bool IsNoCurrentEmbassy() const;
    // XP2 declaration 0x222bac0
    void SetIsNoCurrentEmbassy(bool noCurrentEmbassy);
    // XP2 declaration 0x2ab6f90
    bool IsNoCurrentOpenBorders() const;
    // XP2 declaration 0x222bae0
    void SetIsNoCurrentOpenBorders(bool noCurrentOpenBorders);
    // XP2 declaration 0x2ab6fc0
    bool IsNoCurrentResearchAgreement() const;
    // XP2 declaration 0x222bb00
    void SetIsNoCurrentResearchAgreement(bool noCurrentResearchAgreement);
    // XP2 declaration 0x2ab7450
    int32 GetRazeWarmongerPercent() const;
    // XP2 declaration 0x222bb20
    void SetRazeWarmongerPercent(int32 razeWarmongerPercent);
    // XP2 declaration 0x2ab7090
    bool IsRequiresAdjacentEmpires() const;
    // XP2 declaration 0x222bb30
    void SetIsRequiresAdjacentEmpires(bool requiresAdjacentEmpires);
    // XP2 declaration 0x2ab6fe0
    bool IsRequiresAlliance() const;
    // XP2 declaration 0x222bb50
    void SetIsRequiresAlliance(bool requiresAlliance);
    bool IsRequiresArchaeologyIntrusion() const;
    // XP2 declaration 0x222bb70
    void SetIsRequiresArchaeologyIntrusion(bool requiresArchaeologyIntrusion);
    bool IsRequiresCapitalPath() const;
    // XP2 declaration 0x222bb90
    void SetIsRequiresCapitalPath(bool requiresCapitalPath);
    // XP2 declaration 0x2ab7050
    bool IsRequiresConvertedCity() const;
    // XP2 declaration 0x222bbb0
    void SetIsRequiresConvertedCity(bool requiresConvertedCity);
    bool IsRequiresEspionageIntrusion() const;
    // XP2 declaration 0x222bbd0
    void SetIsRequiresEspionageIntrusion(bool requiresEspionageIntrusion);
    // XP2 declaration 0x2ab6d90
    int32 GetRequiresLeadXEras() const;
    // XP2 declaration 0x222bbf0
    void SetRequiresLeadXEras(int32 requiresLeadXEras);
    // XP2 declaration 0x2ab7060
    bool IsRequiresOccupiedCity() const;
    // XP2 declaration 0x222bc00
    void SetIsRequiresOccupiedCity(bool requiresOccupiedCity);
    // XP2 declaration 0x2ab7070
    bool IsRequiresOccupiedFriendlyCity() const;
    // XP2 declaration 0x222bc20
    void SetIsRequiresOccupiedFriendlyCity(bool requiresOccupiedFriendlyCity);
    // XP2 declaration 0x2ab7030
    bool IsRequiresTeamMembership() const;
    // XP2 declaration 0x222bc40
    void SetIsRequiresTeamMembership(bool requiresTeamMembership);
    // XP2 declaration 0x2ab7080
    bool IsRequiresWarOnAlliedCityState() const;
    // XP2 declaration 0x222bc60
    void SetIsRequiresWarOnAlliedCityState(bool requiresWarOnAlliedCityState);
    // XP2 declaration 0x2ab6eb0
    const char * GetTargetPrereqCivic() const;
    // XP2 declaration 0x21f2630
    void SetTargetPrereqCivic(const char * targetPrereqCivic);
    // XP2 declaration 0x2ab6f40
    const char * GetTargetPrereqTech() const;
    // XP2 declaration 0x21f26a0
    void SetTargetPrereqTech(const char * targetPrereqTech);
    const char * GetUIGroup() const;
    // XP2 declaration 0x21f2710
    void SetUIGroup(const char * uIGroup);
    // XP2 declaration 0x2ab7410
    int32 GetWarmongerPercent() const;
    // XP2 declaration 0x222bc80
    void SetWarmongerPercent(int32 warmongerPercent);
    const GameCore::Definition::Civic * GetInitiatorObsoleteCivicReference() const;
    // XP2 declaration 0x228bc10
    void SetInitiatorObsoleteCivicReference(const GameCore::Definition::Civic * initiatorObsoleteCivicReference);
    const GameCore::Definition::Civic * GetInitiatorPrereqCivicReference() const;
    // XP2 declaration 0x228bc40
    void SetInitiatorPrereqCivicReference(const GameCore::Definition::Civic * initiatorPrereqCivicReference);
    const GameCore::Definition::Technology * GetInitiatorPrereqTechReference() const;
    // XP2 declaration 0x228bc70
    void SetInitiatorPrereqTechReference(const GameCore::Definition::Technology * initiatorPrereqTechReference);
    const GameCore::Definition::Civic * GetTargetPrereqCivicReference() const;
    // XP2 declaration 0x228bca0
    void SetTargetPrereqCivicReference(const GameCore::Definition::Civic * targetPrereqCivicReference);
    const GameCore::Definition::Technology * GetTargetPrereqTechReference() const;
    // XP2 declaration 0x228bcd0
    void SetTargetPrereqTechReference(const GameCore::Definition::Technology * targetPrereqTechReference);
    // XP2 declaration 0x2096f30
    const GameCore::Definition::DiplomaticStateReferenceCollection & GetValidStates() const;
    // XP2 declaration 0x228bfc0
    void SetValidStates(GameCore::Definition::DiplomaticStateReferenceCollection && validStates);
    // XP2 declaration 0x231b7c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticAction; }

namespace GameCore::Definition {

class DiplomaticActionCollectionBuilder {
public:
    // XP2 declaration 0x21f2780
    static GameCore::Definition::DiplomaticAction * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2cc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2cd0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x2017fb0
inline uint32 DiplomaticAction::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2ab6dd0
inline int32 DiplomaticAction::GetDuration() const {
    return m_Duration;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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
inline const DiplomaticStateReferenceCollection & DiplomaticAction::GetValidStates() const {
    return m_ValidStates;
}
}
namespace GameCore::Definition {
inline void DiplomaticAction::SetValidStates(DiplomaticStateReferenceCollection && validStates) {
    m_ValidStates = std::move(validStates);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x21f2ce0
void ResolveReferences_DiplomaticActionInitiatorObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & diplomaticAction, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21f2cf0
void ResolveReferences_DiplomaticActionInitiatorPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & diplomaticAction, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21f2d00
void ResolveReferences_DiplomaticActionInitiatorPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & diplomaticAction, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21f2d10
void ResolveReferences_DiplomaticActionTargetPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & diplomaticAction, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x21f2d20
void ResolveReferences_DiplomaticActionTargetPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & diplomaticAction, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x21f2d30
void ResolveReferences_DiplomaticActionValidStates(::Database::IDatabaseConnection1 * db, GameCore::Definition::DiplomaticActionCollection & diplomaticAction, const GameCore::Definition::DiplomaticStateCollection & diplomaticStateDefinitions);

} // namespace GameCore::Definition
