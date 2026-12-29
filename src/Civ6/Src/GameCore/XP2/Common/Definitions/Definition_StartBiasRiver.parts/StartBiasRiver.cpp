#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/StartBiasRiver.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e4e0
const char * StartBiasRiver::GetTypeName() const {
    return m_CivilizationType.c_str();
}

} // namespace GameCore::Definition
