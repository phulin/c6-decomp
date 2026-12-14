#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticAction : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    bool m_RequiresArchaeologyIntrusion{};
    bool m_RequiresCapitalPath{};
    bool m_RequiresEspionageIntrusion{};
    const Civic* m_InitiatorObsoleteCivicReference{};
    const Civic* m_InitiatorPrereqCivicReference{};
    const Technology* m_InitiatorPrereqTechReference{};
    const Civic* m_TargetPrereqCivicReference{};
    const Technology* m_TargetPrereqTechReference{};
    DiplomaticStateReferenceCollection m_ValidStates{};

    // Linux XP2 RVA 0x2112ec0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222b9d0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22bdb90
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x222b9e0
    void SetIsAgreement(bool agreement) { m_Agreement = agreement; }
    // Linux XP2 RVA 0x222ba00
    void SetCaptureWarmongerPercent(std::int32_t captureWarmongerPercent) { m_CaptureWarmongerPercent = captureWarmongerPercent; }
    // Linux XP2 RVA 0x222ba10
    void SetCost(std::int32_t cost) { m_Cost = cost; }
    // Linux XP2 RVA 0x222ba20
    void SetDenouncementTurnsRequired(std::int32_t denouncementTurnsRequired) { m_DenouncementTurnsRequired = denouncementTurnsRequired; }
    // Linux XP2 RVA 0x222ba30
    void SetDuration(std::int32_t duration) { m_Duration = duration; }
    // Linux XP2 RVA 0x222ba40
    void SetIsNoCurrentDefensivePact(bool noCurrentDefensivePact) { m_NoCurrentDefensivePact = noCurrentDefensivePact; }
    // Linux XP2 RVA 0x222ba60
    void SetIsNoCurrentDelegation(bool noCurrentDelegation) { m_NoCurrentDelegation = noCurrentDelegation; }
    // Linux XP2 RVA 0x222ba80
    void SetIsNoCurrentDenunciation(bool noCurrentDenunciation) { m_NoCurrentDenunciation = noCurrentDenunciation; }
    // Linux XP2 RVA 0x222baa0
    void SetIsNoCurrentDOF(bool noCurrentDOF) { m_NoCurrentDOF = noCurrentDOF; }
    // Linux XP2 RVA 0x222bac0
    void SetIsNoCurrentEmbassy(bool noCurrentEmbassy) { m_NoCurrentEmbassy = noCurrentEmbassy; }
    // Linux XP2 RVA 0x222bae0
    void SetIsNoCurrentOpenBorders(bool noCurrentOpenBorders) { m_NoCurrentOpenBorders = noCurrentOpenBorders; }
    // Linux XP2 RVA 0x222bb00
    void SetIsNoCurrentResearchAgreement(bool noCurrentResearchAgreement) { m_NoCurrentResearchAgreement = noCurrentResearchAgreement; }
    // Linux XP2 RVA 0x222bb20
    void SetRazeWarmongerPercent(std::int32_t razeWarmongerPercent) { m_RazeWarmongerPercent = razeWarmongerPercent; }
    // Linux XP2 RVA 0x222bb30
    void SetIsRequiresAdjacentEmpires(bool requiresAdjacentEmpires) { m_RequiresAdjacentEmpires = requiresAdjacentEmpires; }
    // Linux XP2 RVA 0x222bb50
    void SetIsRequiresAlliance(bool requiresAlliance) { m_RequiresAlliance = requiresAlliance; }
    // Linux XP2 RVA 0x222bb70
    void SetIsRequiresArchaeologyIntrusion(bool requiresArchaeologyIntrusion) { m_RequiresArchaeologyIntrusion = requiresArchaeologyIntrusion; }
    // Linux XP2 RVA 0x222bb90
    void SetIsRequiresCapitalPath(bool requiresCapitalPath) { m_RequiresCapitalPath = requiresCapitalPath; }
    // Linux XP2 RVA 0x222bbb0
    void SetIsRequiresConvertedCity(bool requiresConvertedCity) { m_RequiresConvertedCity = requiresConvertedCity; }
    // Linux XP2 RVA 0x222bbd0
    void SetIsRequiresEspionageIntrusion(bool requiresEspionageIntrusion) { m_RequiresEspionageIntrusion = requiresEspionageIntrusion; }
    // Linux XP2 RVA 0x222bbf0
    void SetRequiresLeadXEras(std::int32_t requiresLeadXEras) { m_RequiresLeadXEras = requiresLeadXEras; }
    // Linux XP2 RVA 0x222bc00
    void SetIsRequiresOccupiedCity(bool requiresOccupiedCity) { m_RequiresOccupiedCity = requiresOccupiedCity; }
    // Linux XP2 RVA 0x222bc20
    void SetIsRequiresOccupiedFriendlyCity(bool requiresOccupiedFriendlyCity) { m_RequiresOccupiedFriendlyCity = requiresOccupiedFriendlyCity; }
    // Linux XP2 RVA 0x222bc40
    void SetIsRequiresTeamMembership(bool requiresTeamMembership) { m_RequiresTeamMembership = requiresTeamMembership; }
    // Linux XP2 RVA 0x222bc60
    void SetIsRequiresWarOnAlliedCityState(bool requiresWarOnAlliedCityState) { m_RequiresWarOnAlliedCityState = requiresWarOnAlliedCityState; }
    // Linux XP2 RVA 0x222bc80
    void SetWarmongerPercent(std::int32_t warmongerPercent) { m_WarmongerPercent = warmongerPercent; }
    // Linux XP2 RVA 0x228bc10
    void SetInitiatorObsoleteCivicReference(const Civic* initiatorObsoleteCivicReference) { m_InitiatorObsoleteCivicReference = initiatorObsoleteCivicReference; }
    // Linux XP2 RVA 0x228bc40
    void SetInitiatorPrereqCivicReference(const Civic* initiatorPrereqCivicReference) { m_InitiatorPrereqCivicReference = initiatorPrereqCivicReference; }
    // Linux XP2 RVA 0x228bc70
    void SetInitiatorPrereqTechReference(const Technology* initiatorPrereqTechReference) { m_InitiatorPrereqTechReference = initiatorPrereqTechReference; }
    // Linux XP2 RVA 0x228bca0
    void SetTargetPrereqCivicReference(const Civic* targetPrereqCivicReference) { m_TargetPrereqCivicReference = targetPrereqCivicReference; }
    // Linux XP2 RVA 0x228bcd0
    void SetTargetPrereqTechReference(const Technology* targetPrereqTechReference) { m_TargetPrereqTechReference = targetPrereqTechReference; }
    // Linux XP2 RVA 0x2096f30
    [[nodiscard]] const DiplomaticStateReferenceCollection& GetValidStates() const { return m_ValidStates; }
    // Linux XP2 RVA 0x228bfc0
    void SetValidStates(DiplomaticStateReferenceCollection&& validStates) { m_ValidStates = std::move(validStates); }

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

    // XP2 declaration 0x206f030
    const char * GetDiplomaticActionType() const;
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
    static void Construct();
    // XP2 declaration 0x227a640
    // XP2 declaration 0x227a6d0
    void Destruct();
    // XP2 declaration 0x231b7c0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
