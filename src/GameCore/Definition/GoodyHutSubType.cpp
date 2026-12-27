#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GoodyHutSubType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GoodyHutSubType.cpp.h"















































namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa260
void GoodyHutSubType::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}









// Linux XP2 RVA 0x231c230
const char * GoodyHutSubType::GetTypeName() const {
    return m_SubTypeGoodyHut.c_str();
}









} // namespace GameCore::Definition
