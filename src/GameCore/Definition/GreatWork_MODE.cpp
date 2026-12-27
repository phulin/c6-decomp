#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWork_MODE.cpp.h"









namespace GameCore::Definition {







// Linux XP2 RVA 0x231c830
const char * GreatWork_MODE::GetTypeName() const {
    return m_GreatWorkType.c_str();
}



} // namespace GameCore::Definition
