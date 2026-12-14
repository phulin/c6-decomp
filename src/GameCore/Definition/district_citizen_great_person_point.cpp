#include "GameCore/Definition/district_citizen_great_person_point.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5690
void District_CitizenGreatPersonPoint::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21f56b0
void District_CitizenGreatPersonPoint::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x2230410
District_CitizenGreatPersonPoint::District_CitizenGreatPersonPoint() = default;

// Linux XP2 RVA 0x227b190
// Linux XP2 RVA 0x227b1c0
District_CitizenGreatPersonPoint::~District_CitizenGreatPersonPoint() = default;

// Linux XP2 RVA 0x231baa0
void District_CitizenGreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
