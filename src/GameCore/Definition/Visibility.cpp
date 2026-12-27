#include "String/BasicT.inl"
#include "GameCore/Definition/Visibility.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Visibility.cpp.h"













namespace GameCore::Definition {







// Linux XP2 RVA 0x231f2f0
const char * Visibility::GetTypeName() const {
    return m_VisibilityType.c_str();
}



} // namespace GameCore::Definition
