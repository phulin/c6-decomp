#include "String/BasicT.inl"
#include "GameCore/Definition/Visibility_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Visibility_XP2.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x231f350
const char * Visibility_XP2::GetTypeName() const {
    return m_VisibilityType.c_str();
}



} // namespace GameCore::Definition
