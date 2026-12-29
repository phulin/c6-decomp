#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.parts/District_XP2Value.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/District_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231bb30
const char * District_XP2::GetTypeName() const {
    return m_DistrictType.c_str();
}

} // namespace GameCore::Definition
