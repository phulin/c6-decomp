#include "GameCore/Definition/DiplomaticAction_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2fe0
void DiplomaticAction_XP2::SetDiplomaticActionType(const char* diplomaticActionType) {
    m_DiplomaticActionType = diplomaticActionType ? diplomaticActionType : "";
    m_DiplomaticActionTypeHash = diplomaticActionType ? GameCore::Utilities::MakeHash(diplomaticActionType) : 0;
}

// Linux XP2 RVA 0x21f3020
void DiplomaticAction_XP2::SetPromiseType(const char* promiseType) {
    if (promiseType) m_PromiseType = promiseType;
    else m_PromiseType.reset();
    m_PromiseTypeHash = promiseType ? GameCore::Utilities::MakeHash(promiseType) : 0;
}

// Linux XP2 RVA 0x21f30a0
void DiplomaticAction_XP2::SetRequiredPromise(const char* requiredPromise) {
    if (requiredPromise) m_RequiredPromise = requiredPromise;
    else m_RequiredPromise.reset();
    m_RequiredPromiseHash = requiredPromise ? GameCore::Utilities::MakeHash(requiredPromise) : 0;
}

// Linux XP2 RVA 0x222c580
DiplomaticAction_XP2::DiplomaticAction_XP2() = default;

// Linux XP2 RVA 0x227a780
// Linux XP2 RVA 0x227a7c0
DiplomaticAction_XP2::~DiplomaticAction_XP2() = default;

// Linux XP2 RVA 0x231b860
void DiplomaticAction_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b890
const char* DiplomaticAction_XP2::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

} // namespace GameCore::Definition
