#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticAction : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x206f030
    const char * GetDiplomaticActionType() const;
    // XP2 declaration 0x2096f30
    const GameCore::Definition::DiplomaticStateReferenceCollection & GetValidStates() const;
    // XP2 declaration 0x2112ec0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21f23a0
    void SetCivilopediaKey(const char * civilopediaKey);
    // XP2 declaration 0x21f2400
    void SetDescription(const char * description);
    // XP2 declaration 0x21f2460
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x21f24a0
    void SetInitiatorObsoleteCivic(const char * initiatorObsoleteCivic);
    // XP2 declaration 0x21f2500
    void SetInitiatorPrereqCivic(const char * initiatorPrereqCivic);
    // XP2 declaration 0x21f2560
    void SetInitiatorPrereqTech(const char * initiatorPrereqTech);
    // XP2 declaration 0x21f25c0
    void SetName(const char * name);
    // XP2 declaration 0x21f2630
    void SetTargetPrereqCivic(const char * targetPrereqCivic);
    // XP2 declaration 0x21f26a0
    void SetTargetPrereqTech(const char * targetPrereqTech);
    // XP2 declaration 0x21f2710
    void SetUIGroup(const char * uIGroup);
    // XP2 declaration 0x222b850
    DiplomaticAction();
    // XP2 declaration 0x222b9d0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222b9e0
    void SetIsAgreement(bool agreement);
    // XP2 declaration 0x222ba00
    void SetCaptureWarmongerPercent(int32_t captureWarmongerPercent);
    // XP2 declaration 0x222ba10
    void SetCost(int32_t cost);
    // XP2 declaration 0x222ba20
    void SetDenouncementTurnsRequired(int32_t denouncementTurnsRequired);
    // XP2 declaration 0x222ba30
    void SetDuration(int32_t duration);
    // XP2 declaration 0x222ba40
    void SetIsNoCurrentDefensivePact(bool noCurrentDefensivePact);
    // XP2 declaration 0x222ba60
    void SetIsNoCurrentDelegation(bool noCurrentDelegation);
    // XP2 declaration 0x222ba80
    void SetIsNoCurrentDenunciation(bool noCurrentDenunciation);
    // XP2 declaration 0x222baa0
    void SetIsNoCurrentDOF(bool noCurrentDOF);
    // XP2 declaration 0x222bac0
    void SetIsNoCurrentEmbassy(bool noCurrentEmbassy);
    // XP2 declaration 0x222bae0
    void SetIsNoCurrentOpenBorders(bool noCurrentOpenBorders);
    // XP2 declaration 0x222bb00
    void SetIsNoCurrentResearchAgreement(bool noCurrentResearchAgreement);
    // XP2 declaration 0x222bb20
    void SetRazeWarmongerPercent(int32_t razeWarmongerPercent);
    // XP2 declaration 0x222bb30
    void SetIsRequiresAdjacentEmpires(bool requiresAdjacentEmpires);
    // XP2 declaration 0x222bb50
    void SetIsRequiresAlliance(bool requiresAlliance);
    // XP2 declaration 0x222bb70
    void SetIsRequiresArchaeologyIntrusion(bool requiresArchaeologyIntrusion);
    // XP2 declaration 0x222bb90
    void SetIsRequiresCapitalPath(bool requiresCapitalPath);
    // XP2 declaration 0x222bbb0
    void SetIsRequiresConvertedCity(bool requiresConvertedCity);
    // XP2 declaration 0x222bbd0
    void SetIsRequiresEspionageIntrusion(bool requiresEspionageIntrusion);
    // XP2 declaration 0x222bbf0
    void SetRequiresLeadXEras(int32_t requiresLeadXEras);
    // XP2 declaration 0x222bc00
    void SetIsRequiresOccupiedCity(bool requiresOccupiedCity);
    // XP2 declaration 0x222bc20
    void SetIsRequiresOccupiedFriendlyCity(bool requiresOccupiedFriendlyCity);
    // XP2 declaration 0x222bc40
    void SetIsRequiresTeamMembership(bool requiresTeamMembership);
    // XP2 declaration 0x222bc60
    void SetIsRequiresWarOnAlliedCityState(bool requiresWarOnAlliedCityState);
    // XP2 declaration 0x222bc80
    void SetWarmongerPercent(int32_t warmongerPercent);
    // XP2 declaration 0x227a640
    // XP2 declaration 0x227a6d0
    virtual ~DiplomaticAction();
    // XP2 declaration 0x228bc10
    void SetInitiatorObsoleteCivicReference(const GameCore::Definition::Civic * initiatorObsoleteCivicReference);
    // XP2 declaration 0x228bc40
    void SetInitiatorPrereqCivicReference(const GameCore::Definition::Civic * initiatorPrereqCivicReference);
    // XP2 declaration 0x228bc70
    void SetInitiatorPrereqTechReference(const GameCore::Definition::Technology * initiatorPrereqTechReference);
    // XP2 declaration 0x228bca0
    void SetTargetPrereqCivicReference(const GameCore::Definition::Civic * targetPrereqCivicReference);
    // XP2 declaration 0x228bcd0
    void SetTargetPrereqTechReference(const GameCore::Definition::Technology * targetPrereqTechReference);
    // XP2 declaration 0x228bfc0
    void SetValidStates(GameCore::Definition::DiplomaticStateReferenceCollection && validStates);
    // XP2 declaration 0x22bdb90
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b7c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_DiplomaticActionTypeHash;  // 0x18
    int32_t m_CaptureWarmongerPercent;  // 0x1c
    int32_t m_Cost;  // 0x20
    int32_t m_DenouncementTurnsRequired;  // 0x24
    int32_t m_Duration;  // 0x28
    int32_t m_RazeWarmongerPercent;  // 0x2c
    int32_t m_RequiresLeadXEras;  // 0x30
    int32_t m_WarmongerPercent;  // 0x34
    String::Basic m_DiplomaticActionType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_CivilopediaKey;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InitiatorObsoleteCivic;  // 0x60
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InitiatorPrereqCivic;  // 0x70
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_InitiatorPrereqTech;  // 0x80
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Name;  // 0x90
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TargetPrereqCivic;  // 0xa0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TargetPrereqTech;  // 0xb0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_UIGroup;  // 0xc0
    bool m_Agreement;  // 0xd0
    bool m_NoCurrentDefensivePact;  // 0xd0
    bool m_NoCurrentDelegation;  // 0xd0
    bool m_NoCurrentDenunciation;  // 0xd0
    bool m_NoCurrentDOF;  // 0xd0
    bool m_NoCurrentEmbassy;  // 0xd0
    bool m_NoCurrentOpenBorders;  // 0xd0
    bool m_NoCurrentResearchAgreement;  // 0xd0
    bool m_RequiresAdjacentEmpires;  // 0xd1
    bool m_RequiresAlliance;  // 0xd1
    bool m_RequiresArchaeologyIntrusion;  // 0xd1
    bool m_RequiresCapitalPath;  // 0xd1
    bool m_RequiresConvertedCity;  // 0xd1
    bool m_RequiresEspionageIntrusion;  // 0xd1
    bool m_RequiresOccupiedCity;  // 0xd1
    bool m_RequiresOccupiedFriendlyCity;  // 0xd1
    bool m_RequiresTeamMembership;  // 0xd2
    bool m_RequiresWarOnAlliedCityState;  // 0xd2
    const GameCore::Definition::Civic * m_InitiatorObsoleteCivicReference;  // 0xd8
    const GameCore::Definition::Civic * m_InitiatorPrereqCivicReference;  // 0xe0
    const GameCore::Definition::Technology * m_InitiatorPrereqTechReference;  // 0xe8
    const GameCore::Definition::Civic * m_TargetPrereqCivicReference;  // 0xf0
    const GameCore::Definition::Technology * m_TargetPrereqTechReference;  // 0xf8
    GameCore::Definition::DiplomaticStateReferenceCollection m_ValidStates;  // 0x100
};

} // namespace xp2::GameCore::Definition
