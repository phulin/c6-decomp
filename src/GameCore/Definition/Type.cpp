#include "String/BasicT.inl"
#include "GameCore/Definition/Type.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Type.cpp.h"









namespace GameCore::Definition {







// Linux XP2 RVA 0x231ec70
const char * Type::GetTypeName() const {
    return m_Type.c_str();
}



} // namespace GameCore::Definition
