#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eab00
void BarbarianTribe_MapConditionSet::SetMapConditionSetType(const char* mapConditionSetType) {
    m_MapConditionSetType = mapConditionSetType ? mapConditionSetType : "";
    m_MapConditionSetTypeHash = mapConditionSetType ? c6::initialization::MakeHash(mapConditionSetType) : 0;
}

// Linux XP2 RVA 0x21eab40
void BarbarianTribe_MapConditionSet::SetTest(const char* test) {
    m_Test = test ? test : "";
    m_TestHash = test ? c6::initialization::MakeHash(test) : 0;
}

// Linux XP2 RVA 0x21eab80
void BarbarianTribe_MapConditionSet::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? c6::initialization::MakeHash(tribeType) : 0;
}

// Linux XP2 RVA 0x2222b50
BarbarianTribe_MapConditionSet::BarbarianTribe_MapConditionSet() = default;

// Linux XP2 RVA 0x2278a70
// Linux XP2 RVA 0x2278ab0
BarbarianTribe_MapConditionSet::~BarbarianTribe_MapConditionSet() = default;

// XP2 pending 0x231ad80
void BarbarianTribe_MapConditionSet::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ad80: push   r14
    0x231ad82: push   rbx
    0x231ad83: push   rax
    0x231ad84: mov    r14,rsi
    0x231ad87: mov    rbx,rdi
    0x231ad8a: call   1ea34e0 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetTypeName() const@plt>
    0x231ad8f: mov    rdi,rbx
    0x231ad92: mov    rsi,r14
    0x231ad95: mov    rdx,rax
    0x231ad98: add    rsp,0x8
    0x231ad9c: pop    rbx
    0x231ad9d: pop    r14
    0x231ad9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ad80);
}

// Linux XP2 RVA 0x231adb0
const char* BarbarianTribe_MapConditionSet::GetTypeName() const {
    return m_MapConditionSetType.c_str();
}

} // namespace GameCore::Definition
