#include "GameCore/Definition/ExcludedDistrict.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8400
void ExcludedDistrict::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21f8420
void ExcludedDistrict::SetTraitType(const char* traitType) {
    m_TraitType = traitType ? traitType : "";
}

// Linux XP2 RVA 0x2233120
ExcludedDistrict::ExcludedDistrict() = default;

// Linux XP2 RVA 0x227bb50
// Linux XP2 RVA 0x227bb80
ExcludedDistrict::~ExcludedDistrict() = default;

// Linux XP2 RVA 0x231bea0
void ExcludedDistrict::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228e440
    [[nodiscard]] std::int32_t ExcludedDistrict::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2233180
    void ExcludedDistrict::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c9fe0
    void ExcludedDistrict::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2292890
    void ExcludedDistrict::SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    // Linux XP2 RVA 0x2ae4820
    [[nodiscard]] const Trait* ExcludedDistrict::GetTraitReference() const { return m_TraitReference; }

}
