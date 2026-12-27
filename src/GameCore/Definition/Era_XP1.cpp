#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Era_XP1.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Era_XP1.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x231be20
const char * Era_XP1::GetTypeName() const {
    return m_EraType.c_str();
}











} // namespace GameCore::Definition
