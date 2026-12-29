#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitReplace.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f1d0
const char * UnitReplace::GetTypeName() const {
    return m_CivUniqueUnitType.c_str();
}

} // namespace GameCore::Definition
