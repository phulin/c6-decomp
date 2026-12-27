#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Improvement_Tourism.cpp.h"













namespace GameCore::Definition {





// Linux XP2 RVA 0x22002b0
void Improvement_Tourism::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2200310
void Improvement_Tourism::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}











// Linux XP2 RVA 0x231cb20
const char * Improvement_Tourism::GetTypeName() const {
    return m_ImprovementType.c_str();
}



} // namespace GameCore::Definition
