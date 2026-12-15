#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdf80
void GreatWork_MODE::SetGreatWorkType(const char* greatWorkType) {
    m_GreatWorkType = greatWorkType ? greatWorkType : "";
    m_GreatWorkTypeHash = greatWorkType ? GameCore::Utilities::MakeHash(greatWorkType) : 0;
}

// Linux XP2 RVA 0x21fdfc0
void GreatWork_MODE::SetRequiredGovernor(const char* requiredGovernor) {
    if (requiredGovernor) m_RequiredGovernor = requiredGovernor;
    else m_RequiredGovernor.reset();
    m_RequiredGovernorHash = requiredGovernor ? GameCore::Utilities::MakeHash(requiredGovernor) : 0;
}

// Linux XP2 RVA 0x2239360
GreatWork_MODE::GreatWork_MODE() = default;

// Linux XP2 RVA 0x227cff0
// Linux XP2 RVA 0x227d020
GreatWork_MODE::~GreatWork_MODE() = default;

// Linux XP2 RVA 0x231c800
void GreatWork_MODE::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c830
const char* GreatWork_MODE::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22393c0
    void GreatWork_MODE::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d98a0
    void GreatWork_MODE::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x297aa40
    [[nodiscard]] std::uint32_t GreatWork_MODE::GetRequiredGovernorHash() const { return m_RequiredGovernorHash; }

    // Linux XP2 RVA 0x22d9dd0
    [[nodiscard]] std::uint32_t GreatWork_MODE::GetTypeHash() const { return m_GreatWorkTypeHash; }

}
