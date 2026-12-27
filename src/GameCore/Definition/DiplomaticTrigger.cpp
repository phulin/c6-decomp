#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/DiplomaticTrigger.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticTrigger.cpp.h"











namespace GameCore::Definition {





// Linux XP2 RVA 0x231b940
const char * DiplomaticTrigger::GetTypeName() const {
    return m_TriggerType.c_str();
}







} // namespace GameCore::Definition
