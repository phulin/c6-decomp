#include "String/BasicT.inl"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Happiness_XP1.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x231c9d0
const char * Happiness_XP1::GetTypeName() const {
    return m_HappinessType.c_str();
}



} // namespace GameCore::Definition
