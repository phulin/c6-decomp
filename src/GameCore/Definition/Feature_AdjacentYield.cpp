#include "GameCore/Definition/Feature_AdjacentYield.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9220
void Feature_AdjacentYield::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
}

// Linux XP2 RVA 0x21f9240
void Feature_AdjacentYield::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2234970
Feature_AdjacentYield::Feature_AdjacentYield() = default;

// Linux XP2 RVA 0x227beb0
// Linux XP2 RVA 0x227bee0
Feature_AdjacentYield::~Feature_AdjacentYield() = default;

// Linux XP2 RVA 0x231bf30
void Feature_AdjacentYield::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2292ae0
    [[nodiscard]] std::int32_t Feature_AdjacentYield::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22349d0
    void Feature_AdjacentYield::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22cb3f0
    void Feature_AdjacentYield::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22349e0
    void Feature_AdjacentYield::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x2293970
    void Feature_AdjacentYield::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x2bf6ac0
    [[nodiscard]] const Yield* Feature_AdjacentYield::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x2bf6ad0
    [[nodiscard]] std::int32_t Feature_AdjacentYield::GetYieldChange() const { return m_YieldChange; }

}
