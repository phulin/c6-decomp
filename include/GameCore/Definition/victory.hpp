#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Victory : public IProperties {
public:
    std::string m_Blurb{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_Icon{};
    std::string m_Name{};

    std::int32_t m_DatabaseRowId{};
    std::int32_t m_CriticalPercentage{};
    std::optional<bool> m_OneMoreTurn{};

    // Linux XP2 RVA 0x2321aa0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2277700
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2317080
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x206df30
    [[nodiscard]] std::int32_t GetCriticalPercentage() const { return m_CriticalPercentage; }
    // Linux XP2 RVA 0x2277710
    void SetCriticalPercentage(std::int32_t criticalPercentage) { m_CriticalPercentage = criticalPercentage; }
    // Linux XP2 RVA 0x2277720
    void SetIsEnabledByDefault(bool enabledByDefault) { m_EnabledByDefault = enabledByDefault; }
    // Linux XP2 RVA 0x2277730
    void SetIsOneMoreTurn(const std::optional<bool>& oneMoreTurn) { m_OneMoreTurn = oneMoreTurn; }
    // Linux XP2 RVA 0x2277740
    void SetIsRequiresMultipleTeams(bool requiresMultipleTeams) { m_RequiresMultipleTeams = requiresMultipleTeams; }
    // Linux XP2 RVA 0x20a0f60
    [[nodiscard]] std::uint32_t GetVictoryTypeHash() const { return m_VictoryTypeHash; }

    std::string m_RequirementSetId{};
    std::string m_VictoryType{};
    bool m_EnabledByDefault{};
    bool m_RequiresMultipleTeams{};

    // Linux XP2 RVA 0x2a34a80
    [[nodiscard]] const char* GetRequirementSetId() const { return m_RequirementSetId.c_str(); }
    // Linux XP2 RVA 0x231f290
    [[nodiscard]] const char* GetTypeName() const { return m_VictoryType.c_str(); }
    // Linux XP2 RVA 0x2a349f0
    [[nodiscard]] bool IsEnabledByDefault() const { return m_EnabledByDefault; }
    // Linux XP2 RVA 0x2a34ad0
    [[nodiscard]] bool IsRequiresMultipleTeams() const { return m_RequiresMultipleTeams; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_VictoryTypeHash{};

    // Linux XP2 RVA 0x206df20
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x23175b0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VictoryTypeHash; }

    void SetBlurb(const char * blurb);
    void SetDescription(const char * description);
    void SetIcon(const char * icon);
    void SetName(const char * name);
    void SetRequirementSetId(const char * requirementSetId);
    void SetVictoryType(const char * victoryType);
    // XP2 declaration 0x2277620
    static void Construct();
    // XP2 declaration 0x2281c30
    // XP2 declaration 0x2281c90
    void Destruct();
    // XP2 declaration 0x231f260
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetVictoryType() const;
    const char * GetName() const;
};
}
