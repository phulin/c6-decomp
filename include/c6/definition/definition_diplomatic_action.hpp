#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticAction : public IProperties {
public:
    std::optional<std::string> m_InitiatorPrereqTech{};
    bool m_Agreement{};

    // Linux XP2 RVA 0x2ab6f10
    [[nodiscard]] const char* GetInitiatorPrereqTech() const { return m_InitiatorPrereqTech ? m_InitiatorPrereqTech->c_str() : nullptr; }
    // Linux XP2 RVA 0x2c6daa0
    [[nodiscard]] bool IsAgreement() const { return m_Agreement; }

    std::string m_DiplomaticActionType{};
    std::optional<std::string> m_InitiatorObsoleteCivic{};
    std::optional<std::string> m_InitiatorPrereqCivic{};
    std::optional<std::string> m_Name{};
    std::optional<std::string> m_TargetPrereqCivic{};
    std::optional<std::string> m_TargetPrereqTech{};
    bool m_NoCurrentDelegation{};
    bool m_NoCurrentEmbassy{};
    bool m_NoCurrentOpenBorders{};
    bool m_NoCurrentDenunciation{};
    bool m_NoCurrentDOF{};
    bool m_NoCurrentResearchAgreement{};
    bool m_NoCurrentDefensivePact{};
    bool m_RequiresAlliance{};
    bool m_RequiresConvertedCity{};
    bool m_RequiresOccupiedCity{};
    bool m_RequiresOccupiedFriendlyCity{};
    bool m_RequiresAdjacentEmpires{};
    bool m_RequiresTeamMembership{};
    bool m_RequiresWarOnAlliedCityState{};

    // Linux XP2 RVA 0x2ab6ee0
    [[nodiscard]] const char* GetInitiatorObsoleteCivic() const { return m_InitiatorObsoleteCivic ? m_InitiatorObsoleteCivic->c_str() : nullptr; }
    // Linux XP2 RVA 0x2ab6e80
    [[nodiscard]] const char* GetInitiatorPrereqCivic() const { return m_InitiatorPrereqCivic ? m_InitiatorPrereqCivic->c_str() : nullptr; }
    // Linux XP2 RVA 0x295c650
    [[nodiscard]] const char* GetName() const { return m_Name ? m_Name->c_str() : nullptr; }
    // Linux XP2 RVA 0x2ab6eb0
    [[nodiscard]] const char* GetTargetPrereqCivic() const { return m_TargetPrereqCivic ? m_TargetPrereqCivic->c_str() : nullptr; }
    // Linux XP2 RVA 0x2ab6f40
    [[nodiscard]] const char* GetTargetPrereqTech() const { return m_TargetPrereqTech ? m_TargetPrereqTech->c_str() : nullptr; }
    // Linux XP2 RVA 0x231b7f0
    [[nodiscard]] const char* GetTypeName() const { return m_DiplomaticActionType.c_str(); }
    // Linux XP2 RVA 0x2ab6fb0
    [[nodiscard]] bool IsNoCurrentDOF() const { return m_NoCurrentDOF; }
    // Linux XP2 RVA 0x2ab6fd0
    [[nodiscard]] bool IsNoCurrentDefensivePact() const { return m_NoCurrentDefensivePact; }
    // Linux XP2 RVA 0x2ab6f70
    [[nodiscard]] bool IsNoCurrentDelegation() const { return m_NoCurrentDelegation; }
    // Linux XP2 RVA 0x2ab6fa0
    [[nodiscard]] bool IsNoCurrentDenunciation() const { return m_NoCurrentDenunciation; }
    // Linux XP2 RVA 0x2ab6f80
    [[nodiscard]] bool IsNoCurrentEmbassy() const { return m_NoCurrentEmbassy; }
    // Linux XP2 RVA 0x2ab6f90
    [[nodiscard]] bool IsNoCurrentOpenBorders() const { return m_NoCurrentOpenBorders; }
    // Linux XP2 RVA 0x2ab6fc0
    [[nodiscard]] bool IsNoCurrentResearchAgreement() const { return m_NoCurrentResearchAgreement; }
    // Linux XP2 RVA 0x2ab7090
    [[nodiscard]] bool IsRequiresAdjacentEmpires() const { return m_RequiresAdjacentEmpires; }
    // Linux XP2 RVA 0x2ab6fe0
    [[nodiscard]] bool IsRequiresAlliance() const { return m_RequiresAlliance; }
    // Linux XP2 RVA 0x2ab7050
    [[nodiscard]] bool IsRequiresConvertedCity() const { return m_RequiresConvertedCity; }
    // Linux XP2 RVA 0x2ab7060
    [[nodiscard]] bool IsRequiresOccupiedCity() const { return m_RequiresOccupiedCity; }
    // Linux XP2 RVA 0x2ab7070
    [[nodiscard]] bool IsRequiresOccupiedFriendlyCity() const { return m_RequiresOccupiedFriendlyCity; }
    // Linux XP2 RVA 0x2ab7030
    [[nodiscard]] bool IsRequiresTeamMembership() const { return m_RequiresTeamMembership; }
    // Linux XP2 RVA 0x2ab7080
    [[nodiscard]] bool IsRequiresWarOnAlliedCityState() const { return m_RequiresWarOnAlliedCityState; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DiplomaticActionTypeHash{};
    std::int32_t m_CaptureWarmongerPercent{};
    std::int32_t m_Cost{};
    std::int32_t m_DenouncementTurnsRequired{};
    std::int32_t m_Duration{};
    std::int32_t m_RazeWarmongerPercent{};
    std::int32_t m_RequiresLeadXEras{};
    std::int32_t m_WarmongerPercent{};

    // Linux XP2 RVA 0x2ab7460
    [[nodiscard]] std::int32_t GetCaptureWarmongerPercent() const { return m_CaptureWarmongerPercent; }
    // Linux XP2 RVA 0x2017fb0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x206f950
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x2ab6d60
    [[nodiscard]] std::int32_t GetDenouncementTurnsRequired() const { return m_DenouncementTurnsRequired; }
    // Linux XP2 RVA 0x208c4f0
    [[nodiscard]] std::uint32_t GetDiplomaticActionTypeHash() const { return m_DiplomaticActionTypeHash; }
    // Linux XP2 RVA 0x2ab6dd0
    [[nodiscard]] std::int32_t GetDuration() const { return m_Duration; }
    // Linux XP2 RVA 0x2ab7450
    [[nodiscard]] std::int32_t GetRazeWarmongerPercent() const { return m_RazeWarmongerPercent; }
    // Linux XP2 RVA 0x2ab6d90
    [[nodiscard]] std::int32_t GetRequiresLeadXEras() const { return m_RequiresLeadXEras; }
    // Linux XP2 RVA 0x2018070
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_DiplomaticActionTypeHash; }
    // Linux XP2 RVA 0x2ab7410
    [[nodiscard]] std::int32_t GetWarmongerPercent() const { return m_WarmongerPercent; }

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticAction
    // XP2 declaration 0x222b850
    DiplomaticAction();
    // XP2 declaration 0x227a640
    // XP2 declaration 0x227a6d0
    virtual ~DiplomaticAction();  // virtual slot 0
    // No separate body
    DiplomaticAction(const GameCore::Definition::DiplomaticAction &);
    // No separate body
    DiplomaticAction(GameCore::Definition::DiplomaticAction &&);
    // No separate body
    GameCore::Definition::DiplomaticAction & operator=(const GameCore::Definition::DiplomaticAction &);
    // No separate body
    GameCore::Definition::DiplomaticAction & operator=(GameCore::Definition::DiplomaticAction &&);
    // XP2 declaration 0x2112ec0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b9d0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x22bdb90
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x222b9e0
    void SetIsAgreement(bool agreement);
    // XP2 declaration 0x222ba00
    void SetCaptureWarmongerPercent(int32 captureWarmongerPercent);
    // No separate body
    const char * GetCivilopediaKey() const;
    // XP2 declaration 0x21f23a0
    void SetCivilopediaKey(const char * civilopediaKey);
    // XP2 declaration 0x222ba10
    void SetCost(int32 cost);
    // XP2 declaration 0x222ba20
    void SetDenouncementTurnsRequired(int32 denouncementTurnsRequired);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x21f2400
    void SetDescription(const char * description);
    // XP2 declaration 0x206f030
    const char * GetDiplomaticActionType() const;
    // XP2 declaration 0x21f2460
    void SetDiplomaticActionType(const char * diplomaticActionType);
    // XP2 declaration 0x222ba30
    void SetDuration(int32 duration);
    // XP2 declaration 0x21f24a0
    void SetInitiatorObsoleteCivic(const char * initiatorObsoleteCivic);
    // XP2 declaration 0x21f2500
    void SetInitiatorPrereqCivic(const char * initiatorPrereqCivic);
    // XP2 declaration 0x21f2560
    void SetInitiatorPrereqTech(const char * initiatorPrereqTech);
    // XP2 declaration 0x21f25c0
    void SetName(const char * name);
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
    void SetRazeWarmongerPercent(int32 razeWarmongerPercent);
    // XP2 declaration 0x222bb30
    void SetIsRequiresAdjacentEmpires(bool requiresAdjacentEmpires);
    // XP2 declaration 0x222bb50
    void SetIsRequiresAlliance(bool requiresAlliance);
    // No separate body
    bool IsRequiresArchaeologyIntrusion() const;
    // XP2 declaration 0x222bb70
    void SetIsRequiresArchaeologyIntrusion(bool requiresArchaeologyIntrusion);
    // No separate body
    bool IsRequiresCapitalPath() const;
    // XP2 declaration 0x222bb90
    void SetIsRequiresCapitalPath(bool requiresCapitalPath);
    // XP2 declaration 0x222bbb0
    void SetIsRequiresConvertedCity(bool requiresConvertedCity);
    // No separate body
    bool IsRequiresEspionageIntrusion() const;
    // XP2 declaration 0x222bbd0
    void SetIsRequiresEspionageIntrusion(bool requiresEspionageIntrusion);
    // XP2 declaration 0x222bbf0
    void SetRequiresLeadXEras(int32 requiresLeadXEras);
    // XP2 declaration 0x222bc00
    void SetIsRequiresOccupiedCity(bool requiresOccupiedCity);
    // XP2 declaration 0x222bc20
    void SetIsRequiresOccupiedFriendlyCity(bool requiresOccupiedFriendlyCity);
    // XP2 declaration 0x222bc40
    void SetIsRequiresTeamMembership(bool requiresTeamMembership);
    // XP2 declaration 0x222bc60
    void SetIsRequiresWarOnAlliedCityState(bool requiresWarOnAlliedCityState);
    // XP2 declaration 0x21f2630
    void SetTargetPrereqCivic(const char * targetPrereqCivic);
    // XP2 declaration 0x21f26a0
    void SetTargetPrereqTech(const char * targetPrereqTech);
    // No separate body
    const char * GetUIGroup() const;
    // XP2 declaration 0x21f2710
    void SetUIGroup(const char * uIGroup);
    // XP2 declaration 0x222bc80
    void SetWarmongerPercent(int32 warmongerPercent);
    // No separate body
    const GameCore::Definition::Civic * GetInitiatorObsoleteCivicReference() const;
    // XP2 declaration 0x228bc10
    void SetInitiatorObsoleteCivicReference(const GameCore::Definition::Civic * initiatorObsoleteCivicReference);
    // No separate body
    const GameCore::Definition::Civic * GetInitiatorPrereqCivicReference() const;
    // XP2 declaration 0x228bc40
    void SetInitiatorPrereqCivicReference(const GameCore::Definition::Civic * initiatorPrereqCivicReference);
    // No separate body
    const GameCore::Definition::Technology * GetInitiatorPrereqTechReference() const;
    // XP2 declaration 0x228bc70
    void SetInitiatorPrereqTechReference(const GameCore::Definition::Technology * initiatorPrereqTechReference);
    // No separate body
    const GameCore::Definition::Civic * GetTargetPrereqCivicReference() const;
    // XP2 declaration 0x228bca0
    void SetTargetPrereqCivicReference(const GameCore::Definition::Civic * targetPrereqCivicReference);
    // No separate body
    const GameCore::Definition::Technology * GetTargetPrereqTechReference() const;
    // XP2 declaration 0x228bcd0
    void SetTargetPrereqTechReference(const GameCore::Definition::Technology * targetPrereqTechReference);
    // XP2 declaration 0x2096f30
    const GameCore::Definition::DiplomaticStateReferenceCollection & GetValidStates() const;
    // XP2 declaration 0x228bfc0
    void SetValidStates(GameCore::Definition::DiplomaticStateReferenceCollection && validStates);
    // XP2 declaration 0x231b7c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_CivilopediaKey;  // offset 0x40
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0x50
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_UIGroup;  // offset 0xc0
    bool m_RequiresArchaeologyIntrusion : 1;  // offset 0xd1
    bool m_RequiresCapitalPath : 1;  // offset 0xd1
    bool m_RequiresEspionageIntrusion : 1;  // offset 0xd1
    const GameCore::Definition::Civic * m_InitiatorObsoleteCivicReference;  // offset 0xd8
    const GameCore::Definition::Civic * m_InitiatorPrereqCivicReference;  // offset 0xe0
    const GameCore::Definition::Technology * m_InitiatorPrereqTechReference;  // offset 0xe8
    const GameCore::Definition::Civic * m_TargetPrereqCivicReference;  // offset 0xf0
    const GameCore::Definition::Technology * m_TargetPrereqTechReference;  // offset 0xf8
    GameCore::Definition::DiplomaticStateReferenceCollection m_ValidStates;  // offset 0x100
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionCollectionBuilder
namespace GameCore::Definition {
class DiplomaticActionCollectionBuilder {
public:
    // XP2 declaration 0x21f2780
    static GameCore::Definition::DiplomaticAction * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2cc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2cd0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bbd0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc00
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorObsoleteCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bc20
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc30
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * initiatorPrereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionInitiatorPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bc50
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc60
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * initiatorPrereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticActionTargetPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionTargetPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bc80
    static const char * GetPropertySql();
    // XP2 declaration 0x228bc90
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Civic * targetPrereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class DiplomaticActionTargetPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::DiplomaticActionTargetPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228bcb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bcc0
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, const GameCore::Definition::Technology * targetPrereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder
namespace GameCore::Definition {
class DiplomaticActionValidStatesPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::DiplomaticActionValidStatesPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DiplomaticState> > {
public:
    // XP2 declaration 0x228bce0
    static const char * GetPropertySql();
    // XP2 declaration 0x228bd70
    static void AssignProperty(GameCore::Definition::DiplomaticAction * diplomaticAction, GameCore::Definition::DiplomaticStateReferenceCollection && validStates);
};
}
#endif // XP2 scaffold
