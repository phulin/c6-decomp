#include "GameCore/Definition/excluded_district.hpp"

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
