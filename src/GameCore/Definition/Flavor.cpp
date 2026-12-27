#include "String/BasicT.inl"
#include "GameCore/Definition/Flavor.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Flavor.cpp.h"







namespace GameCore::Definition {





// Linux XP2 RVA 0x231c0d0
const char * Flavor::GetTypeName() const {
    return m_FlavorType.c_str();
}



} // namespace GameCore::Definition
