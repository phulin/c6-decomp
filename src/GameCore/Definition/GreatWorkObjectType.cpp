#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/GreatWorkObjectType.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWorkObjectType.cpp.h"













namespace GameCore::Definition {





// Linux XP2 RVA 0x21fda60
void GreatWorkObjectType::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    if (greatWorkObjectType) {
        m_GreatWorkObjectType = greatWorkObjectType;
        m_GreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(greatWorkObjectType);
    } else {
        m_GreatWorkObjectType.Empty();
        m_GreatWorkObjectTypeHash = 0;
    }
}























} // namespace GameCore::Definition
