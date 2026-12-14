#pragma once

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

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

};
}
