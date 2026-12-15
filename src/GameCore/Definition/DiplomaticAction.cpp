#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x206f030
const char* DiplomaticAction::GetDiplomaticActionType() const {
    return m_DiplomaticActionType.c_str();
}

// Linux XP2 RVA 0x21f23a0
void DiplomaticAction::SetCivilopediaKey(const char* civilopediaKey) {
    if (civilopediaKey) m_CivilopediaKey = civilopediaKey;
    else m_CivilopediaKey.reset();
}

// Linux XP2 RVA 0x21f2400
void DiplomaticAction::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21f2460
void DiplomaticAction::SetDiplomaticActionType(const char* diplomaticActionType) {
    m_DiplomaticActionType = diplomaticActionType ? diplomaticActionType : "";
    m_DiplomaticActionTypeHash = diplomaticActionType ? GameCore::Utilities::MakeHash(diplomaticActionType) : 0;
}

// Linux XP2 RVA 0x21f24a0
void DiplomaticAction::SetInitiatorObsoleteCivic(const char* initiatorObsoleteCivic) {
    if (initiatorObsoleteCivic) m_InitiatorObsoleteCivic = initiatorObsoleteCivic;
    else m_InitiatorObsoleteCivic.reset();
}

// Linux XP2 RVA 0x21f2500
void DiplomaticAction::SetInitiatorPrereqCivic(const char* initiatorPrereqCivic) {
    if (initiatorPrereqCivic) m_InitiatorPrereqCivic = initiatorPrereqCivic;
    else m_InitiatorPrereqCivic.reset();
}

// Linux XP2 RVA 0x21f2560
void DiplomaticAction::SetInitiatorPrereqTech(const char* initiatorPrereqTech) {
    if (initiatorPrereqTech) m_InitiatorPrereqTech = initiatorPrereqTech;
    else m_InitiatorPrereqTech.reset();
}

// Linux XP2 RVA 0x21f25c0
void DiplomaticAction::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x21f2630
void DiplomaticAction::SetTargetPrereqCivic(const char* targetPrereqCivic) {
    if (targetPrereqCivic) m_TargetPrereqCivic = targetPrereqCivic;
    else m_TargetPrereqCivic.reset();
}

// Linux XP2 RVA 0x21f26a0
void DiplomaticAction::SetTargetPrereqTech(const char* targetPrereqTech) {
    if (targetPrereqTech) m_TargetPrereqTech = targetPrereqTech;
    else m_TargetPrereqTech.reset();
}

// Linux XP2 RVA 0x21f2710
void DiplomaticAction::SetUIGroup(const char* uIGroup) {
    if (uIGroup) m_UIGroup = uIGroup;
    else m_UIGroup.reset();
}

// Linux XP2 RVA 0x222b850
DiplomaticAction::DiplomaticAction() = default;

// Linux XP2 RVA 0x227a640
// Linux XP2 RVA 0x227a6d0
DiplomaticAction::~DiplomaticAction() = default;

// Linux XP2 RVA 0x231b7c0
void DiplomaticAction::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2112ec0
    [[nodiscard]] std::int32_t DiplomaticAction::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222b9d0
    void DiplomaticAction::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22bdb90
    void DiplomaticAction::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x222b9e0
    void DiplomaticAction::SetIsAgreement(bool agreement) { m_Agreement = agreement; }

    // Linux XP2 RVA 0x222ba00
    void DiplomaticAction::SetCaptureWarmongerPercent(std::int32_t captureWarmongerPercent) { m_CaptureWarmongerPercent = captureWarmongerPercent; }

    // Linux XP2 RVA 0x222ba10
    void DiplomaticAction::SetCost(std::int32_t cost) { m_Cost = cost; }

    // Linux XP2 RVA 0x222ba20
    void DiplomaticAction::SetDenouncementTurnsRequired(std::int32_t denouncementTurnsRequired) { m_DenouncementTurnsRequired = denouncementTurnsRequired; }

    // Linux XP2 RVA 0x222ba30
    void DiplomaticAction::SetDuration(std::int32_t duration) { m_Duration = duration; }

    // Linux XP2 RVA 0x222ba40
    void DiplomaticAction::SetIsNoCurrentDefensivePact(bool noCurrentDefensivePact) { m_NoCurrentDefensivePact = noCurrentDefensivePact; }

    // Linux XP2 RVA 0x222ba60
    void DiplomaticAction::SetIsNoCurrentDelegation(bool noCurrentDelegation) { m_NoCurrentDelegation = noCurrentDelegation; }

    // Linux XP2 RVA 0x222ba80
    void DiplomaticAction::SetIsNoCurrentDenunciation(bool noCurrentDenunciation) { m_NoCurrentDenunciation = noCurrentDenunciation; }

    // Linux XP2 RVA 0x222baa0
    void DiplomaticAction::SetIsNoCurrentDOF(bool noCurrentDOF) { m_NoCurrentDOF = noCurrentDOF; }

    // Linux XP2 RVA 0x222bac0
    void DiplomaticAction::SetIsNoCurrentEmbassy(bool noCurrentEmbassy) { m_NoCurrentEmbassy = noCurrentEmbassy; }

    // Linux XP2 RVA 0x222bae0
    void DiplomaticAction::SetIsNoCurrentOpenBorders(bool noCurrentOpenBorders) { m_NoCurrentOpenBorders = noCurrentOpenBorders; }

    // Linux XP2 RVA 0x222bb00
    void DiplomaticAction::SetIsNoCurrentResearchAgreement(bool noCurrentResearchAgreement) { m_NoCurrentResearchAgreement = noCurrentResearchAgreement; }

    // Linux XP2 RVA 0x222bb20
    void DiplomaticAction::SetRazeWarmongerPercent(std::int32_t razeWarmongerPercent) { m_RazeWarmongerPercent = razeWarmongerPercent; }

    // Linux XP2 RVA 0x222bb30
    void DiplomaticAction::SetIsRequiresAdjacentEmpires(bool requiresAdjacentEmpires) { m_RequiresAdjacentEmpires = requiresAdjacentEmpires; }

    // Linux XP2 RVA 0x222bb50
    void DiplomaticAction::SetIsRequiresAlliance(bool requiresAlliance) { m_RequiresAlliance = requiresAlliance; }

    // Linux XP2 RVA 0x222bb70
    void DiplomaticAction::SetIsRequiresArchaeologyIntrusion(bool requiresArchaeologyIntrusion) { m_RequiresArchaeologyIntrusion = requiresArchaeologyIntrusion; }

    // Linux XP2 RVA 0x222bb90
    void DiplomaticAction::SetIsRequiresCapitalPath(bool requiresCapitalPath) { m_RequiresCapitalPath = requiresCapitalPath; }

    // Linux XP2 RVA 0x222bbb0
    void DiplomaticAction::SetIsRequiresConvertedCity(bool requiresConvertedCity) { m_RequiresConvertedCity = requiresConvertedCity; }

    // Linux XP2 RVA 0x222bbd0
    void DiplomaticAction::SetIsRequiresEspionageIntrusion(bool requiresEspionageIntrusion) { m_RequiresEspionageIntrusion = requiresEspionageIntrusion; }

    // Linux XP2 RVA 0x222bbf0
    void DiplomaticAction::SetRequiresLeadXEras(std::int32_t requiresLeadXEras) { m_RequiresLeadXEras = requiresLeadXEras; }

    // Linux XP2 RVA 0x222bc00
    void DiplomaticAction::SetIsRequiresOccupiedCity(bool requiresOccupiedCity) { m_RequiresOccupiedCity = requiresOccupiedCity; }

    // Linux XP2 RVA 0x222bc20
    void DiplomaticAction::SetIsRequiresOccupiedFriendlyCity(bool requiresOccupiedFriendlyCity) { m_RequiresOccupiedFriendlyCity = requiresOccupiedFriendlyCity; }

    // Linux XP2 RVA 0x222bc40
    void DiplomaticAction::SetIsRequiresTeamMembership(bool requiresTeamMembership) { m_RequiresTeamMembership = requiresTeamMembership; }

    // Linux XP2 RVA 0x222bc60
    void DiplomaticAction::SetIsRequiresWarOnAlliedCityState(bool requiresWarOnAlliedCityState) { m_RequiresWarOnAlliedCityState = requiresWarOnAlliedCityState; }

    // Linux XP2 RVA 0x222bc80
    void DiplomaticAction::SetWarmongerPercent(std::int32_t warmongerPercent) { m_WarmongerPercent = warmongerPercent; }

    // Linux XP2 RVA 0x228bc10
    void DiplomaticAction::SetInitiatorObsoleteCivicReference(const Civic* initiatorObsoleteCivicReference) { m_InitiatorObsoleteCivicReference = initiatorObsoleteCivicReference; }

    // Linux XP2 RVA 0x228bc40
    void DiplomaticAction::SetInitiatorPrereqCivicReference(const Civic* initiatorPrereqCivicReference) { m_InitiatorPrereqCivicReference = initiatorPrereqCivicReference; }

    // Linux XP2 RVA 0x228bc70
    void DiplomaticAction::SetInitiatorPrereqTechReference(const Technology* initiatorPrereqTechReference) { m_InitiatorPrereqTechReference = initiatorPrereqTechReference; }

    // Linux XP2 RVA 0x228bca0
    void DiplomaticAction::SetTargetPrereqCivicReference(const Civic* targetPrereqCivicReference) { m_TargetPrereqCivicReference = targetPrereqCivicReference; }

    // Linux XP2 RVA 0x228bcd0
    void DiplomaticAction::SetTargetPrereqTechReference(const Technology* targetPrereqTechReference) { m_TargetPrereqTechReference = targetPrereqTechReference; }

    // Linux XP2 RVA 0x2096f30
    [[nodiscard]] const DiplomaticStateReferenceCollection& DiplomaticAction::GetValidStates() const { return m_ValidStates; }

    // Linux XP2 RVA 0x228bfc0
    void DiplomaticAction::SetValidStates(DiplomaticStateReferenceCollection&& validStates) { m_ValidStates = std::move(validStates); }

    // Linux XP2 RVA 0x2ab6f10
    [[nodiscard]] const char* DiplomaticAction::GetInitiatorPrereqTech() const { return m_InitiatorPrereqTech ? m_InitiatorPrereqTech->c_str() : nullptr; }

    // Linux XP2 RVA 0x2c6daa0
    [[nodiscard]] bool DiplomaticAction::IsAgreement() const { return m_Agreement; }

    // Linux XP2 RVA 0x2ab6ee0
    [[nodiscard]] const char* DiplomaticAction::GetInitiatorObsoleteCivic() const { return m_InitiatorObsoleteCivic ? m_InitiatorObsoleteCivic->c_str() : nullptr; }

    // Linux XP2 RVA 0x2ab6e80
    [[nodiscard]] const char* DiplomaticAction::GetInitiatorPrereqCivic() const { return m_InitiatorPrereqCivic ? m_InitiatorPrereqCivic->c_str() : nullptr; }

    // Linux XP2 RVA 0x295c650
    [[nodiscard]] const char* DiplomaticAction::GetName() const { return m_Name ? m_Name->c_str() : nullptr; }

    // Linux XP2 RVA 0x2ab6eb0
    [[nodiscard]] const char* DiplomaticAction::GetTargetPrereqCivic() const { return m_TargetPrereqCivic ? m_TargetPrereqCivic->c_str() : nullptr; }

    // Linux XP2 RVA 0x2ab6f40
    [[nodiscard]] const char* DiplomaticAction::GetTargetPrereqTech() const { return m_TargetPrereqTech ? m_TargetPrereqTech->c_str() : nullptr; }

    // Linux XP2 RVA 0x231b7f0
    [[nodiscard]] const char* DiplomaticAction::GetTypeName() const { return m_DiplomaticActionType.c_str(); }

    // Linux XP2 RVA 0x2ab6fb0
    [[nodiscard]] bool DiplomaticAction::IsNoCurrentDOF() const { return m_NoCurrentDOF; }

    // Linux XP2 RVA 0x2ab6fd0
    [[nodiscard]] bool DiplomaticAction::IsNoCurrentDefensivePact() const { return m_NoCurrentDefensivePact; }

    // Linux XP2 RVA 0x2ab6f70
    [[nodiscard]] bool DiplomaticAction::IsNoCurrentDelegation() const { return m_NoCurrentDelegation; }

    // Linux XP2 RVA 0x2ab6fa0
    [[nodiscard]] bool DiplomaticAction::IsNoCurrentDenunciation() const { return m_NoCurrentDenunciation; }

    // Linux XP2 RVA 0x2ab6f80
    [[nodiscard]] bool DiplomaticAction::IsNoCurrentEmbassy() const { return m_NoCurrentEmbassy; }

    // Linux XP2 RVA 0x2ab6f90
    [[nodiscard]] bool DiplomaticAction::IsNoCurrentOpenBorders() const { return m_NoCurrentOpenBorders; }

    // Linux XP2 RVA 0x2ab6fc0
    [[nodiscard]] bool DiplomaticAction::IsNoCurrentResearchAgreement() const { return m_NoCurrentResearchAgreement; }

    // Linux XP2 RVA 0x2ab7090
    [[nodiscard]] bool DiplomaticAction::IsRequiresAdjacentEmpires() const { return m_RequiresAdjacentEmpires; }

    // Linux XP2 RVA 0x2ab6fe0
    [[nodiscard]] bool DiplomaticAction::IsRequiresAlliance() const { return m_RequiresAlliance; }

    // Linux XP2 RVA 0x2ab7050
    [[nodiscard]] bool DiplomaticAction::IsRequiresConvertedCity() const { return m_RequiresConvertedCity; }

    // Linux XP2 RVA 0x2ab7060
    [[nodiscard]] bool DiplomaticAction::IsRequiresOccupiedCity() const { return m_RequiresOccupiedCity; }

    // Linux XP2 RVA 0x2ab7070
    [[nodiscard]] bool DiplomaticAction::IsRequiresOccupiedFriendlyCity() const { return m_RequiresOccupiedFriendlyCity; }

    // Linux XP2 RVA 0x2ab7030
    [[nodiscard]] bool DiplomaticAction::IsRequiresTeamMembership() const { return m_RequiresTeamMembership; }

    // Linux XP2 RVA 0x2ab7080
    [[nodiscard]] bool DiplomaticAction::IsRequiresWarOnAlliedCityState() const { return m_RequiresWarOnAlliedCityState; }

    // Linux XP2 RVA 0x2ab7460
    [[nodiscard]] std::int32_t DiplomaticAction::GetCaptureWarmongerPercent() const { return m_CaptureWarmongerPercent; }

    // Linux XP2 RVA 0x2017fb0
    [[nodiscard]] std::uint32_t DiplomaticAction::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x206f950
    [[nodiscard]] std::int32_t DiplomaticAction::GetCost() const { return m_Cost; }

    // Linux XP2 RVA 0x2ab6d60
    [[nodiscard]] std::int32_t DiplomaticAction::GetDenouncementTurnsRequired() const { return m_DenouncementTurnsRequired; }

    // Linux XP2 RVA 0x208c4f0
    [[nodiscard]] std::uint32_t DiplomaticAction::GetDiplomaticActionTypeHash() const { return m_DiplomaticActionTypeHash; }

    // Linux XP2 RVA 0x2ab6dd0
    [[nodiscard]] std::int32_t DiplomaticAction::GetDuration() const { return m_Duration; }

    // Linux XP2 RVA 0x2ab7450
    [[nodiscard]] std::int32_t DiplomaticAction::GetRazeWarmongerPercent() const { return m_RazeWarmongerPercent; }

    // Linux XP2 RVA 0x2ab6d90
    [[nodiscard]] std::int32_t DiplomaticAction::GetRequiresLeadXEras() const { return m_RequiresLeadXEras; }

    // Linux XP2 RVA 0x2018070
    [[nodiscard]] std::uint32_t DiplomaticAction::GetTypeHash() const { return m_DiplomaticActionTypeHash; }

    // Linux XP2 RVA 0x2ab7410
    [[nodiscard]] std::int32_t DiplomaticAction::GetWarmongerPercent() const { return m_WarmongerPercent; }

}
