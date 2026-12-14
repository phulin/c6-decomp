#include "GameCore/Definition/DiplomaticState.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2096fd0
const char* DiplomaticState::GetStateType() const {
    return m_StateType.c_str();
}

// Linux XP2 RVA 0x21f3420
void DiplomaticState::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f3440
void DiplomaticState::SetStateType(const char* stateType) {
    m_StateType = stateType ? stateType : "";
    m_StateTypeHash = stateType ? GameCore::Utilities::MakeHash(stateType) : 0;
}

// Linux XP2 RVA 0x222c9e0
DiplomaticState::DiplomaticState() = default;

// Linux XP2 RVA 0x227a860
// Linux XP2 RVA 0x227a8b0
DiplomaticState::~DiplomaticState() = default;

// Linux XP2 RVA 0x231b8b0
void DiplomaticState::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231b8e0
const char* DiplomaticState::GetTypeName() const {
    return m_StateType.c_str();
}

// Linux XP2 RVA 0x295c680
const char* DiplomaticState::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
