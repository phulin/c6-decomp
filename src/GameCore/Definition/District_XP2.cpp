#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5be0
void District_XP2::SetDistrictType(const char* districtType) {
    m_DistrictType = districtType ? districtType : "";
    m_DistrictTypeHash = districtType ? GameCore::Utilities::MakeHash(districtType) : 0;
}

// Linux XP2 RVA 0x2230e30
District_XP2::District_XP2() = default;

// Linux XP2 RVA 0x227b2d0
// Linux XP2 RVA 0x227b300
District_XP2::~District_XP2() = default;

// Linux XP2 RVA 0x231bb00
void District_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bb30
const char* District_XP2::GetTypeName() const {
    return m_DistrictType.c_str();
}

} // namespace GameCore::Definition
