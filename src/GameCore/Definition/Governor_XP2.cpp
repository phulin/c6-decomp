#include "String/BasicT.inl"
#include "GameCore/Definition/Governor_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Governor_XP2.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x231c530
const char * Governor_XP2::GetTypeName() const {
    return m_GovernorType.c_str();
}



} // namespace GameCore::Definition
