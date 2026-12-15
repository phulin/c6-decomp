#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fdd20
void GreatWork_ImprovementType::SetGreatWorkType(const char* greatWorkType) {
    m_GreatWorkType = greatWorkType ? greatWorkType : "";
    m_GreatWorkTypeHash = greatWorkType ? GameCore::Utilities::MakeHash(greatWorkType) : 0;
}

// Linux XP2 RVA 0x21fdd60
void GreatWork_ImprovementType::SetImprovementType(const char* improvementType) {
    if (improvementType) m_ImprovementType = improvementType;
    else m_ImprovementType.reset();
    m_ImprovementTypeHash = improvementType ? GameCore::Utilities::MakeHash(improvementType) : 0;
}

// Linux XP2 RVA 0x21fdde0
void GreatWork_ImprovementType::SetResourceType(const char* resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.reset();
    m_ResourceTypeHash = resourceType ? GameCore::Utilities::MakeHash(resourceType) : 0;
}

// Linux XP2 RVA 0x22392d0
GreatWork_ImprovementType::GreatWork_ImprovementType() = default;

// Linux XP2 RVA 0x227cf90
// Linux XP2 RVA 0x227cfd0
GreatWork_ImprovementType::~GreatWork_ImprovementType() = default;

// Linux XP2 RVA 0x231c7a0
void GreatWork_ImprovementType::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c7d0
const char* GreatWork_ImprovementType::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2239350
    void GreatWork_ImprovementType::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22d9070
    void GreatWork_ImprovementType::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22d95a0
    [[nodiscard]] std::uint32_t GreatWork_ImprovementType::GetTypeHash() const { return m_GreatWorkTypeHash; }

    // Linux XP2 RVA 0x264cd90
    [[nodiscard]] std::uint32_t GreatWork_ImprovementType::GetResourceTypeHash() const { return m_ResourceTypeHash; }

}
