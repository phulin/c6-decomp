#include "GameCore/Definition/Feature_UnitMovement.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9570
void Feature_UnitMovement::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2234dc0
Feature_UnitMovement::Feature_UnitMovement() = default;

// Linux XP2 RVA 0x227bfa0
// Linux XP2 RVA 0x227bfd0
Feature_UnitMovement::~Feature_UnitMovement() = default;

// Linux XP2 RVA 0x231bfd0
void Feature_UnitMovement::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c000
const char* Feature_UnitMovement::GetTypeName() const {
    return m_FeatureType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x22932a0
    [[nodiscard]] std::int32_t Feature_UnitMovement::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2234e00
    void Feature_UnitMovement::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22cc240
    void Feature_UnitMovement::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22cc770
    [[nodiscard]] std::uint32_t Feature_UnitMovement::GetTypeHash() const { return m_FeatureTypeHash; }

    // Linux XP2 RVA 0x2234e10
    void Feature_UnitMovement::SetIsAllowDestination(bool allowDestination) { m_AllowDestination = allowDestination; }

    // Linux XP2 RVA 0x2234e20
    void Feature_UnitMovement::SetIsAllowPassthrough(bool allowPassthrough) { m_AllowPassthrough = allowPassthrough; }

}
