#include "String/BasicT.inl"
#include "GameCore/Definition/DistrictReplace.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DistrictReplace.cpp.h"











namespace GameCore::Definition {



// Linux XP2 RVA 0x21f5320
void DistrictReplace::SetCivUniqueDistrictType(const char * civUniqueDistrictType) {
    if (civUniqueDistrictType) {
        m_CivUniqueDistrictType = civUniqueDistrictType;
        m_CivUniqueDistrictTypeHash = GameCore::Utilities::MakeHash(civUniqueDistrictType);
    } else {
        m_CivUniqueDistrictType.Empty();
        m_CivUniqueDistrictTypeHash = 0;
    }
}









// Linux XP2 RVA 0x231bb70
const char * DistrictReplace::GetTypeName() const {
    return m_CivUniqueDistrictType.c_str();
}





} // namespace GameCore::Definition
