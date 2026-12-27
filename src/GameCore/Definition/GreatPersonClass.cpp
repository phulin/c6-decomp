#include "GameCore/Definition/GreatPersonClassDistrictValue.inl"
#include "GameCore/Definition/GreatPersonClassName.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/GreatPersonClass.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatPersonClass.cpp.h"





















namespace GameCore::Definition {







// Linux XP2 RVA 0x21fc240
void GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
        m_GreatPersonClassTypeHash = GameCore::Utilities::MakeHash(greatPersonClassType);
    } else {
        m_GreatPersonClassType.Empty();
        m_GreatPersonClassTypeHash = 0;
    }
}





// Linux XP2 RVA 0x21fc2c0
void GreatPersonClass::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x21fc320
void GreatPersonClass::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}















// Linux XP2 RVA 0x227cb90
// Linux XP2 RVA 0x227cc00
GreatPersonClass::~GreatPersonClass() = default;









} // namespace GameCore::Definition
