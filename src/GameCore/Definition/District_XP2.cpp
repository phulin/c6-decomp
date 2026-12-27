#include "GameCore/Definition/District_XP2Value.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/District_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/District_XP2.cpp.h"

























namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5be0
void District_XP2::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
        m_DistrictTypeHash = GameCore::Utilities::MakeHash(districtType);
    } else {
        m_DistrictType.Empty();
        m_DistrictTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231bb30
const char * District_XP2::GetTypeName() const {
    return m_DistrictType.c_str();
}



} // namespace GameCore::Definition
