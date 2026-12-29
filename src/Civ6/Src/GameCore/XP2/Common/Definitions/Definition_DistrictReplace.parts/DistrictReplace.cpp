#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DistrictReplace.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DistrictReplace.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231bb70
const char * DistrictReplace::GetTypeName() const {
    return m_CivUniqueDistrictType.c_str();
}

} // namespace GameCore::Definition
