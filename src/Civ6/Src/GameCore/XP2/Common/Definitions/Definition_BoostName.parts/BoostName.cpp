#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BoostName.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231af90
const char * BoostName::GetTypeName() const {
    return m_BoostType.c_str();
}

} // namespace GameCore::Definition
