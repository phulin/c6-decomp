#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include <utility>
#include "GameCore/Definition/DiplomaticState.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticState.cpp.h"

















namespace GameCore::Definition {





// Linux XP2 RVA 0x21f3440
void DiplomaticState::SetStateType(const char * stateType) {
    if (stateType) {
        m_StateType = stateType;
        m_StateTypeHash = GameCore::Utilities::MakeHash(stateType);
    } else {
        m_StateType.Empty();
        m_StateTypeHash = 0;
    }
}







// Linux XP2 RVA 0x227a860
// Linux XP2 RVA 0x227a8b0
DiplomaticState::~DiplomaticState() = default;









} // namespace GameCore::Definition
