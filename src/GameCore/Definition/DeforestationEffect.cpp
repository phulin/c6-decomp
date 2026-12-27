#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DeforestationEffect.cpp.h"

















namespace GameCore::Definition {



// Linux XP2 RVA 0x21f1f60
void DeforestationEffect::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Clear();
}









} // namespace GameCore::Definition
