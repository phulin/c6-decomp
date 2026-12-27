#include "GameCore/Definition/District_XP2Value.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/District_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/District_XP2.cpp.h"

























namespace GameCore::Definition {





// Linux XP2 RVA 0x231bb30
const char * District_XP2::GetTypeName() const {
    return m_DistrictType.c_str();
}



} // namespace GameCore::Definition
