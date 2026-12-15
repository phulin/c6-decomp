#include "GameCore/Definition/Project_YieldConversion.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207400
void Project_YieldConversion::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
}

// Linux XP2 RVA 0x2207420
void Project_YieldConversion::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2243df0
Project_YieldConversion::Project_YieldConversion() = default;

// Linux XP2 RVA 0x227ef00
// Linux XP2 RVA 0x227ef30
Project_YieldConversion::~Project_YieldConversion() = default;

// Linux XP2 RVA 0x231d6c0
void Project_YieldConversion::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229b4f0
    [[nodiscard]] std::int32_t Project_YieldConversion::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2243e50
    void Project_YieldConversion::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f3ab0
    void Project_YieldConversion::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2243e60
    void Project_YieldConversion::SetPercentOfProductionRate(std::int32_t percentOfProductionRate) { m_PercentOfProductionRate = percentOfProductionRate; }

    // Linux XP2 RVA 0x229be60
    void Project_YieldConversion::SetProjectReference(const Project* projectReference) { m_ProjectReference = projectReference; }

    // Linux XP2 RVA 0x229be90
    void Project_YieldConversion::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x285f780
    [[nodiscard]] const Yield* Project_YieldConversion::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x285f790
    [[nodiscard]] std::int32_t Project_YieldConversion::GetPercentOfProductionRate() const { return m_PercentOfProductionRate; }

}
