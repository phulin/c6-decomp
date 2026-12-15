#include "GameCore/Definition/Feature_YieldChange.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9800
void Feature_YieldChange::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x21f9840
void Feature_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? GameCore::Utilities::MakeHash(yieldType) : 0;
}

// Linux XP2 RVA 0x2234ed0
Feature_YieldChange::Feature_YieldChange() = default;

// Linux XP2 RVA 0x227c040
// Linux XP2 RVA 0x227c070
Feature_YieldChange::~Feature_YieldChange() = default;

// Linux XP2 RVA 0x231c070
void Feature_YieldChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2293650
    [[nodiscard]] std::int32_t Feature_YieldChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2234f30
    void Feature_YieldChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22cd270
    void Feature_YieldChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2234f40
    void Feature_YieldChange::SetYieldChange(std::int32_t yieldChange) { m_YieldChange = yieldChange; }

    // Linux XP2 RVA 0x21d6760
    [[nodiscard]] const Yield* Feature_YieldChange::GetYieldReference() const { return m_YieldReference; }

    // Linux XP2 RVA 0x2293a40
    void Feature_YieldChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x2bf6a40
    [[nodiscard]] std::uint32_t Feature_YieldChange::GetFeatureTypeHash() const { return m_FeatureTypeHash; }

    // Linux XP2 RVA 0x21d6750
    [[nodiscard]] std::int32_t Feature_YieldChange::GetYieldChange() const { return m_YieldChange; }

    // Linux XP2 RVA 0x2bf6a50
    [[nodiscard]] std::uint32_t Feature_YieldChange::GetYieldTypeHash() const { return m_YieldTypeHash; }

}
