#include "String/BasicT.inl"
#include "GameCore/Definition/Resource_Condition.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Resource_Condition.cpp.h"















namespace GameCore::Definition {





// Linux XP2 RVA 0x231de00
const char * Resource_Condition::GetTypeName() const {
    return m_ResourceType.c_str();
}





} // namespace GameCore::Definition
