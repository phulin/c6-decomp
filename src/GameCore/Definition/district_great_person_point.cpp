#include "GameCore/Definition/district_great_person_point.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5930
void District_GreatPersonPoint::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
}

// Linux XP2 RVA 0x21f5950
void District_GreatPersonPoint::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x2230910
District_GreatPersonPoint::District_GreatPersonPoint() = default;

// Linux XP2 RVA 0x227b230
// Linux XP2 RVA 0x227b260
District_GreatPersonPoint::~District_GreatPersonPoint() = default;

// Linux XP2 RVA 0x231bac0
void District_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition
