#include "String/BasicT.inl"
#include "GameCore/Definition/Project_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Project_XP1.cpp.h"















namespace GameCore::Definition {





// Linux XP2 RVA 0x231d670
const char * Project_XP1::GetTypeName() const {
    return m_ProjectType.c_str();
}



} // namespace GameCore::Definition
