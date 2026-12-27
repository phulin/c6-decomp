#include "String/BasicT.inl"
#include "GameCore/Definition/Government_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Government_XP2.cpp.h"









namespace GameCore::Definition {





// Linux XP2 RVA 0x231c3a0
const char * Government_XP2::GetTypeName() const {
    return m_GovernmentType.c_str();
}



} // namespace GameCore::Definition
