#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitOperation_XP2.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231f090
const char * UnitOperation_XP2::GetTypeName() const {
    return m_OperationType.c_str();
}

} // namespace GameCore::Definition
