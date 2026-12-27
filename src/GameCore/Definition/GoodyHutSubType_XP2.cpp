#include "String/BasicT.inl"
#include "GameCore/Definition/GoodyHutSubType_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GoodyHutSubType_XP2.cpp.h"















namespace GameCore::Definition {





// Linux XP2 RVA 0x231c290
const char * GoodyHutSubType_XP2::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}



} // namespace GameCore::Definition
