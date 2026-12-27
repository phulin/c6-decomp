#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Improvement_ValidFeature.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "au/GameCore/Definition/Improvement_ValidFeature.cpp.h"









namespace GameCore::Definition {





// Linux XP2 RVA 0x2200910
void Improvement_ValidFeature::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x2200970
void Improvement_ValidFeature::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}























} // namespace GameCore::Definition
