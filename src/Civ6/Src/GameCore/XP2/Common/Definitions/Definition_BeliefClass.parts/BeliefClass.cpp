#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BeliefClass.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/BeliefClass.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231af00
const char * BeliefClass::GetTypeName() const {
    return m_BeliefClassType.c_str();
}

} // namespace GameCore::Definition
