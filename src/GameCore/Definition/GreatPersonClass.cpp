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













// Linux XP2 RVA 0x21fc2c0
void GreatPersonClass::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}



























} // namespace GameCore::Definition
