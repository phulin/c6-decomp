#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1cd0
void Defeat::SetBlurb(const char* blurb) {
    m_Blurb = blurb ? blurb : "";
}

// Linux XP2 RVA 0x21f1cf0
void Defeat::SetDefeatType(const char* defeatType) {
    m_DefeatType = defeatType ? defeatType : "";
    m_DefeatTypeHash = defeatType ? GameCore::Utilities::MakeHash(defeatType) : 0;
}

// Linux XP2 RVA 0x21f1d30
void Defeat::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f1d50
void Defeat::SetRequirementSetId(const char* requirementSetId) {
    m_RequirementSetId = requirementSetId ? requirementSetId : "";
}

// Linux XP2 RVA 0x222b5c0
Defeat::Defeat() = default;

// Linux XP2 RVA 0x227a4d0
// Linux XP2 RVA 0x227a510
Defeat::~Defeat() = default;

// Linux XP2 RVA 0x231b660
void Defeat::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x295c8c0
const char* Defeat::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x222b660
    void Defeat::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22bbaf0
    void Defeat::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x222b670
    void Defeat::SetIsEnabledByDefault(bool enabledByDefault) { m_EnabledByDefault = enabledByDefault; }

    // Linux XP2 RVA 0x222b680
    void Defeat::SetIsGlobal(bool global) { m_Global = global; }

    // Linux XP2 RVA 0x222b690
    void Defeat::SetIsOneMoreTurn(const std::optional<bool>& oneMoreTurn) { m_OneMoreTurn = oneMoreTurn; }

    // Linux XP2 RVA 0x2a34a10
    [[nodiscard]] const char* Defeat::GetRequirementSetId() const { return m_RequirementSetId.c_str(); }

    // Linux XP2 RVA 0x231b690
    [[nodiscard]] const char* Defeat::GetTypeName() const { return m_DefeatType.c_str(); }

    // Linux XP2 RVA 0x2a349e0
    [[nodiscard]] bool Defeat::IsEnabledByDefault() const { return m_EnabledByDefault; }

    // Linux XP2 RVA 0x2a34a00
    [[nodiscard]] bool Defeat::IsGlobal() const { return m_Global; }

    // Linux XP2 RVA 0x295c750
    [[nodiscard]] std::uint32_t Defeat::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x22bc020
    [[nodiscard]] std::uint32_t Defeat::GetTypeHash() const { return m_DefeatTypeHash; }

}
