#include "String/BasicT.inl"
#include "GameCore/Definition/Civic_XP2.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Civic_XP2.cpp.h"













namespace GameCore::Definition {





// Linux XP2 RVA 0x231b300
const char * Civic_XP2::GetTypeName() const {
    return m_CivicType.c_str();
}



} // namespace GameCore::Definition
