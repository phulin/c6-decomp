#include "GameCore/Definition/Feature_Remove.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9430
void Feature_Remove::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
}

// Linux XP2 RVA 0x21f9450
void Feature_Remove::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// Linux XP2 RVA 0x2234b40
Feature_Remove::Feature_Remove() = default;

// Linux XP2 RVA 0x227bf50
// Linux XP2 RVA 0x227bf80
Feature_Remove::~Feature_Remove() = default;

// Linux XP2 RVA 0x231bfa0
void Feature_Remove::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2292e60
    [[nodiscard]] std::int32_t Feature_Remove::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2234ba0
    void Feature_Remove::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22cbf20
    void Feature_Remove::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2234bb0
    void Feature_Remove::SetYield(std::int32_t yield) { m_Yield = yield; }

    // Linux XP2 RVA 0x22939c0
    void Feature_Remove::SetFeatureReference(const Feature* featureReference) { m_FeatureReference = featureReference; }

    // Linux XP2 RVA 0x22939f0
    void Feature_Remove::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x21d67b0
    [[nodiscard]] const Yield* Feature_Remove::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x21d67c0
    [[nodiscard]] std::int32_t Feature_Remove::GetYield() const { return m_Yield; }

}
