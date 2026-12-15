#include "GameCore/Definition/Feature_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9690
void Feature_XP2::SetFeatureType(const char* featureType) {
    m_FeatureType = featureType ? featureType : "";
    m_FeatureTypeHash = featureType ? GameCore::Utilities::MakeHash(featureType) : 0;
}

// Linux XP2 RVA 0x2234e30
Feature_XP2::Feature_XP2() = default;

// Linux XP2 RVA 0x227bff0
// Linux XP2 RVA 0x227c020
Feature_XP2::~Feature_XP2() = default;

// Linux XP2 RVA 0x231c030
void Feature_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231c060
const char* Feature_XP2::GetTypeName() const {
    return m_FeatureType.c_str();
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2234e70
    void Feature_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22cca70
    void Feature_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2234e80
    void Feature_XP2::SetIsEruptable(bool eruptable) { m_Eruptable = eruptable; }

    // Linux XP2 RVA 0x2234e90
    void Feature_XP2::SetIsValidDistrictPlacement(bool validDistrictPlacement) { m_ValidDistrictPlacement = validDistrictPlacement; }

    // Linux XP2 RVA 0x2234ea0
    void Feature_XP2::SetIsValidForReplacement(bool validForReplacement) { m_ValidForReplacement = validForReplacement; }

    // Linux XP2 RVA 0x2234eb0
    void Feature_XP2::SetIsValidWonderPlacement(bool validWonderPlacement) { m_ValidWonderPlacement = validWonderPlacement; }

    // Linux XP2 RVA 0x2234ec0
    void Feature_XP2::SetIsVolcano(bool volcano) { m_Volcano = volcano; }

    // Linux XP2 RVA 0x2dd94b0
    [[nodiscard]] bool Feature_XP2::IsEruptable() const { return m_Eruptable; }

    // Linux XP2 RVA 0x21d5aa0
    [[nodiscard]] bool Feature_XP2::IsValidDistrictPlacement() const { return m_ValidDistrictPlacement; }

    // Linux XP2 RVA 0x2974e10
    [[nodiscard]] bool Feature_XP2::IsValidForReplacement() const { return m_ValidForReplacement; }

    // Linux XP2 RVA 0x21d5550
    [[nodiscard]] bool Feature_XP2::IsValidWonderPlacement() const { return m_ValidWonderPlacement; }

    // Linux XP2 RVA 0x2dd9880
    [[nodiscard]] bool Feature_XP2::IsVolcano() const { return m_Volcano; }

    // Linux XP2 RVA 0x21d6c60
    [[nodiscard]] std::uint32_t Feature_XP2::GetTypeHash() const { return m_FeatureTypeHash; }

}
