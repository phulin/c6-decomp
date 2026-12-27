#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GameSpeed_Scaling.cpp.h"















namespace GameCore::Definition {









// Linux XP2 RVA 0x231c180
const char * GameSpeed_Scaling::GetTypeName() const {
    return m_GameSpeedScalingType.c_str();
}







} // namespace GameCore::Definition
