#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed_Scaling.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GameSpeed_Scaling.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c180
const char * GameSpeed_Scaling::GetTypeName() const {
    return m_GameSpeedScalingType.c_str();
}

} // namespace GameCore::Definition
