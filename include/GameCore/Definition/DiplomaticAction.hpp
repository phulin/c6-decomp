#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticAction : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_DiplomaticActionTypeHash{};
    std::int32_t m_CaptureWarmongerPercent{};
    std::int32_t m_Cost{};
    std::int32_t m_DenouncementTurnsRequired{};
    std::int32_t m_Duration{};
    std::int32_t m_RazeWarmongerPercent{};
    std::int32_t m_RequiresLeadXEras{};
    std::int32_t m_WarmongerPercent{};
    std::string m_DiplomaticActionType{};
    std::optional<std::string> m_CivilopediaKey{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_InitiatorObsoleteCivic{};
    std::optional<std::string> m_InitiatorPrereqCivic{};
    std::optional<std::string> m_InitiatorPrereqTech{};
    std::optional<std::string> m_Name{};
    std::optional<std::string> m_TargetPrereqCivic{};
    std::optional<std::string> m_TargetPrereqTech{};
    std::optional<std::string> m_UIGroup{};
    bool m_Agreement{};
    bool m_NoCurrentDefensivePact{};
    bool m_NoCurrentDelegation{};
    bool m_NoCurrentDenunciation{};
    bool m_NoCurrentDOF{};
    bool m_NoCurrentEmbassy{};
    bool m_NoCurrentOpenBorders{};
    bool m_NoCurrentResearchAgreement{};
    bool m_RequiresAdjacentEmpires{};
    bool m_RequiresAlliance{};
    bool m_RequiresArchaeologyIntrusion{};
    bool m_RequiresCapitalPath{};
    bool m_RequiresConvertedCity{};
    bool m_RequiresEspionageIntrusion{};
    bool m_RequiresOccupiedCity{};
    bool m_RequiresOccupiedFriendlyCity{};
    bool m_RequiresTeamMembership{};
    bool m_RequiresWarOnAlliedCityState{};
    const Civic* m_InitiatorObsoleteCivicReference{};
    const Civic* m_InitiatorPrereqCivicReference{};
    const Technology* m_InitiatorPrereqTechReference{};
    const Civic* m_TargetPrereqCivicReference{};
    const Technology* m_TargetPrereqTechReference{};
    DiplomaticStateReferenceCollection m_ValidStates{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsAgreement(bool agreement);
    void SetCaptureWarmongerPercent(std::int32_t captureWarmongerPercent);
    void SetCost(std::int32_t cost);
    void SetDenouncementTurnsRequired(std::int32_t denouncementTurnsRequired);
    void SetDuration(std::int32_t duration);
    void SetIsNoCurrentDefensivePact(bool noCurrentDefensivePact);
    void SetIsNoCurrentDelegation(bool noCurrentDelegation);
    void SetIsNoCurrentDenunciation(bool noCurrentDenunciation);
    void SetIsNoCurrentDOF(bool noCurrentDOF);
    void SetIsNoCurrentEmbassy(bool noCurrentEmbassy);
    void SetIsNoCurrentOpenBorders(bool noCurrentOpenBorders);
    void SetIsNoCurrentResearchAgreement(bool noCurrentResearchAgreement);
    void SetRazeWarmongerPercent(std::int32_t razeWarmongerPercent);
    void SetIsRequiresAdjacentEmpires(bool requiresAdjacentEmpires);
    void SetIsRequiresAlliance(bool requiresAlliance);
    void SetIsRequiresArchaeologyIntrusion(bool requiresArchaeologyIntrusion);
    void SetIsRequiresCapitalPath(bool requiresCapitalPath);
    void SetIsRequiresConvertedCity(bool requiresConvertedCity);
    void SetIsRequiresEspionageIntrusion(bool requiresEspionageIntrusion);
    void SetRequiresLeadXEras(std::int32_t requiresLeadXEras);
    void SetIsRequiresOccupiedCity(bool requiresOccupiedCity);
    void SetIsRequiresOccupiedFriendlyCity(bool requiresOccupiedFriendlyCity);
    void SetIsRequiresTeamMembership(bool requiresTeamMembership);
    void SetIsRequiresWarOnAlliedCityState(bool requiresWarOnAlliedCityState);
    void SetWarmongerPercent(std::int32_t warmongerPercent);
    void SetInitiatorObsoleteCivicReference(const Civic* initiatorObsoleteCivicReference);
    void SetInitiatorPrereqCivicReference(const Civic* initiatorPrereqCivicReference);
    void SetInitiatorPrereqTechReference(const Technology* initiatorPrereqTechReference);
    void SetTargetPrereqCivicReference(const Civic* targetPrereqCivicReference);
    void SetTargetPrereqTechReference(const Technology* targetPrereqTechReference);
    [[nodiscard]] const DiplomaticStateReferenceCollection& GetValidStates() const;
    void SetValidStates(DiplomaticStateReferenceCollection&& validStates);

    [[nodiscard]] const char* GetInitiatorPrereqTech() const;
    [[nodiscard]] bool IsAgreement() const;

    [[nodiscard]] const char* GetInitiatorObsoleteCivic() const;
    [[nodiscard]] const char* GetInitiatorPrereqCivic() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const char* GetTargetPrereqCivic() const;
    [[nodiscard]] const char* GetTargetPrereqTech() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsNoCurrentDOF() const;
    [[nodiscard]] bool IsNoCurrentDefensivePact() const;
    [[nodiscard]] bool IsNoCurrentDelegation() const;
    [[nodiscard]] bool IsNoCurrentDenunciation() const;
    [[nodiscard]] bool IsNoCurrentEmbassy() const;
    [[nodiscard]] bool IsNoCurrentOpenBorders() const;
    [[nodiscard]] bool IsNoCurrentResearchAgreement() const;
    [[nodiscard]] bool IsRequiresAdjacentEmpires() const;
    [[nodiscard]] bool IsRequiresAlliance() const;
    [[nodiscard]] bool IsRequiresConvertedCity() const;
    [[nodiscard]] bool IsRequiresOccupiedCity() const;
    [[nodiscard]] bool IsRequiresOccupiedFriendlyCity() const;
    [[nodiscard]] bool IsRequiresTeamMembership() const;
    [[nodiscard]] bool IsRequiresWarOnAlliedCityState() const;

    [[nodiscard]] std::int32_t GetCaptureWarmongerPercent() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetCost() const;
    [[nodiscard]] std::int32_t GetDenouncementTurnsRequired() const;
    [[nodiscard]] std::uint32_t GetDiplomaticActionTypeHash() const;
    [[nodiscard]] std::int32_t GetDuration() const;
    [[nodiscard]] std::int32_t GetRazeWarmongerPercent() const;
    [[nodiscard]] std::int32_t GetRequiresLeadXEras() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetWarmongerPercent() const;

    const char * GetDiplomaticActionType() const;
    void SetCivilopediaKey(const char * civilopediaKey);
    void SetDescription(const char * description);
    void SetDiplomaticActionType(const char * diplomaticActionType);
    void SetInitiatorObsoleteCivic(const char * initiatorObsoleteCivic);
    void SetInitiatorPrereqCivic(const char * initiatorPrereqCivic);
    void SetInitiatorPrereqTech(const char * initiatorPrereqTech);
    void SetName(const char * name);
    void SetTargetPrereqCivic(const char * targetPrereqCivic);
    void SetTargetPrereqTech(const char * targetPrereqTech);
    void SetUIGroup(const char * uIGroup);
    DiplomaticAction();
    ~DiplomaticAction() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
