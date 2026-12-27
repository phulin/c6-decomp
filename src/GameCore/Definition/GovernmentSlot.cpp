#include "String/BasicT.inl"
#include "GameCore/Definition/GovernmentSlot.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GovernmentSlot.cpp.h"













namespace GameCore::Definition {









// Linux XP2 RVA 0x29c6000
const char * GovernmentSlot::GetName() const {
    return m_Name.c_str();
}



} // namespace GameCore::Definition
