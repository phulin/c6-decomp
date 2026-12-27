#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Strategy.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Strategy.cpp.h"















namespace GameCore::Definition {







// Linux XP2 RVA 0x2218c00
void Strategy::SetVictoryType(const char * victoryType) {
    if (victoryType) m_VictoryType = victoryType;
    else m_VictoryType.Clear();
}



// Linux XP2 RVA 0x231e740
const char * Strategy::GetTypeName() const {
    return m_StrategyType.c_str();
}

















} // namespace GameCore::Definition
