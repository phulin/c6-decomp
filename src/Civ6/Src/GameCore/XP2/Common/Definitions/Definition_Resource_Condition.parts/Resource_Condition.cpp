#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource_Condition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Resource_Condition.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231de00
const char * Resource_Condition::GetTypeName() const {
    return m_ResourceType.c_str();
}

} // namespace GameCore::Definition
