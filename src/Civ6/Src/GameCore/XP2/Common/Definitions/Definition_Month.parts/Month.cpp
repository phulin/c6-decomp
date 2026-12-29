#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Month.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Month.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d0c0
const char * Month::GetTypeName() const {
    return m_MonthType.c_str();
}

// Linux XP2 RVA 0x29651a0
const char * Month::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition
