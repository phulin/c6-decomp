#include "String/BasicT.inl"
#include "GameCore/Definition/Unit_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Unit_MODE.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x231ed50
const char * Unit_MODE::GetTypeName() const {
    return m_UnitType.c_str();
}



} // namespace GameCore::Definition
