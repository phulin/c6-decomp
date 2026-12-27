#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/BarbarianTribeForce.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/BarbarianTribeForce.cpp.h"





namespace GameCore::Definition {



// Linux XP2 RVA 0x21e9f90
void BarbarianTribeForce::SetSpecificTribeType(const char * specificTribeType) {
    if (specificTribeType) m_SpecificTribeType = specificTribeType;
    else m_SpecificTribeType.Clear();
}

// Linux XP2 RVA 0x21e9ff0
void BarbarianTribeForce::SetTribeType(const char * tribeType) {
    if (tribeType) m_TribeType = tribeType;
    else m_TribeType.Clear();
}





} // namespace GameCore::Definition
