#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/DiplomaticAction_XP2.cpp.h"

























namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2fe0
void DiplomaticAction_XP2::SetDiplomaticActionType(const char * diplomaticActionType) {
    if (diplomaticActionType) {
        m_DiplomaticActionType = diplomaticActionType;
        m_DiplomaticActionTypeHash = GameCore::Utilities::MakeHash(diplomaticActionType);
    } else {
        m_DiplomaticActionType.Empty();
        m_DiplomaticActionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f3020
void DiplomaticAction_XP2::SetPromiseType(const char * promiseType) {
    if (promiseType) m_PromiseType = promiseType;
    else m_PromiseType.Clear();
    m_PromiseTypeHash = promiseType ? GameCore::Utilities::MakeHash(promiseType) : 0;
}

// Linux XP2 RVA 0x21f30a0
void DiplomaticAction_XP2::SetRequiredPromise(const char * requiredPromise) {
    if (requiredPromise) m_RequiredPromise = requiredPromise;
    else m_RequiredPromise.Clear();
    m_RequiredPromiseHash = requiredPromise ? GameCore::Utilities::MakeHash(requiredPromise) : 0;
}



// Linux XP2 RVA 0x231b890
const char * DiplomaticAction_XP2::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}





} // namespace GameCore::Definition
