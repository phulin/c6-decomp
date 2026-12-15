#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ec10
void Victory::SetBlurb(const char* blurb) {
    m_Blurb = blurb ? blurb : "";
}

// Linux XP2 RVA 0x221ec30
void Victory::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221ec90
void Victory::SetIcon(const char* icon) {
    if (icon) m_Icon = icon;
    else m_Icon.reset();
}

// Linux XP2 RVA 0x221ecf0
void Victory::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221ed10
void Victory::SetRequirementSetId(const char* requirementSetId) {
    m_RequirementSetId = requirementSetId ? requirementSetId : "";
}

// Linux XP2 RVA 0x221ed30
void Victory::SetVictoryType(const char* victoryType) {
    m_VictoryType = victoryType ? victoryType : "";
    m_VictoryTypeHash = victoryType ? GameCore::Utilities::MakeHash(victoryType) : 0;
}

// Linux XP2 RVA 0x2277620
Victory::Victory() = default;

// Linux XP2 RVA 0x2281c30
// Linux XP2 RVA 0x2281c90
Victory::~Victory() = default;

// Linux XP2 RVA 0x231f260
void Victory::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2907470
const char* Victory::GetVictoryType() const {
    return m_VictoryType.c_str();
}

// Linux XP2 RVA 0x295c900
const char* Victory::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2321aa0
    [[nodiscard]] std::int32_t Victory::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2277700
    void Victory::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2317080
    void Victory::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x206df30
    [[nodiscard]] std::int32_t Victory::GetCriticalPercentage() const { return m_CriticalPercentage; }

    // Linux XP2 RVA 0x2277710
    void Victory::SetCriticalPercentage(std::int32_t criticalPercentage) { m_CriticalPercentage = criticalPercentage; }

    // Linux XP2 RVA 0x2277720
    void Victory::SetIsEnabledByDefault(bool enabledByDefault) { m_EnabledByDefault = enabledByDefault; }

    // Linux XP2 RVA 0x2277730
    void Victory::SetIsOneMoreTurn(const std::optional<bool>& oneMoreTurn) { m_OneMoreTurn = oneMoreTurn; }

    // Linux XP2 RVA 0x2277740
    void Victory::SetIsRequiresMultipleTeams(bool requiresMultipleTeams) { m_RequiresMultipleTeams = requiresMultipleTeams; }

    // Linux XP2 RVA 0x20a0f60
    [[nodiscard]] std::uint32_t Victory::GetVictoryTypeHash() const { return m_VictoryTypeHash; }

    // Linux XP2 RVA 0x2a34a80
    [[nodiscard]] const char* Victory::GetRequirementSetId() const { return m_RequirementSetId.c_str(); }

    // Linux XP2 RVA 0x231f290
    [[nodiscard]] const char* Victory::GetTypeName() const { return m_VictoryType.c_str(); }

    // Linux XP2 RVA 0x2a349f0
    [[nodiscard]] bool Victory::IsEnabledByDefault() const { return m_EnabledByDefault; }

    // Linux XP2 RVA 0x2a34ad0
    [[nodiscard]] bool Victory::IsRequiresMultipleTeams() const { return m_RequiresMultipleTeams; }

    // Linux XP2 RVA 0x206df20
    [[nodiscard]] std::uint32_t Victory::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x23175b0
    [[nodiscard]] std::uint32_t Victory::GetTypeHash() const { return m_VictoryTypeHash; }

}
