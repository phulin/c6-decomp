#include "xp2/GameCore/Definition/Resource_Distribution.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x226c8e0
Resource_Distribution::Resource_Distribution() {
    /* XP2 assembly
    0x226c8e0: push   rbx
    0x226c8e1: mov    rbx,rdi
    0x226c8e4: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c8e9: mov    rax,QWORD PTR [rip+0x18b1118]        # 3b1da08 <vtable for GameCore::Definition::Resource_Distribution+0xf6820>
    0x226c8f0: add    rax,0x10
    0x226c8f4: mov    QWORD PTR [rbx],rax
    0x226c8f7: pop    rbx
    0x226c8f8: ret
    */
    xp2::unimplemented(0x226c8e0);
}

// XP2 pending 0x226c900
void Resource_Distribution::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226c900: mov    DWORD PTR [rdi+0x10],esi
    0x226c903: ret
    */
    xp2::unimplemented(0x226c900);
}

// XP2 pending 0x226c910
void Resource_Distribution::SetAverage(int32_t average) {
    /* XP2 assembly
    0x226c910: mov    DWORD PTR [rdi+0x18],esi
    0x226c913: ret
    */
    xp2::unimplemented(0x226c910);
}

// XP2 pending 0x226c920
void Resource_Distribution::SetContinents(int32_t continents) {
    /* XP2 assembly
    0x226c920: mov    DWORD PTR [rdi+0x1c],esi
    0x226c923: ret
    */
    xp2::unimplemented(0x226c920);
}

// XP2 pending 0x226c930
void Resource_Distribution::SetPercentAdjusted(int32_t percentAdjusted) {
    /* XP2 assembly
    0x226c930: mov    DWORD PTR [rdi+0x20],esi
    0x226c933: ret
    */
    xp2::unimplemented(0x226c930);
}

// XP2 pending 0x226c940
void Resource_Distribution::SetPlentiful(int32_t plentiful) {
    /* XP2 assembly
    0x226c940: mov    DWORD PTR [rdi+0x24],esi
    0x226c943: ret
    */
    xp2::unimplemented(0x226c940);
}

// XP2 pending 0x226c950
void Resource_Distribution::SetScarce(int32_t scarce) {
    /* XP2 assembly
    0x226c950: mov    DWORD PTR [rdi+0x28],esi
    0x226c953: ret
    */
    xp2::unimplemented(0x226c950);
}

// XP2 pending 0x227fe20
Resource_Distribution::~Resource_Distribution() {
    /* XP2 assembly
    0x227fe20: push   rbx
    0x227fe21: mov    rbx,rdi
    0x227fe24: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227fe29: mov    rdi,rbx
    0x227fe2c: pop    rbx
    0x227fe2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227fe20);
}

// XP2 pending 0x22fe4f0
void Resource_Distribution::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22fe4f0: mov    DWORD PTR [rdi+0x14],esi
    0x22fe4f3: ret
    */
    xp2::unimplemented(0x22fe4f0);
}

// XP2 pending 0x231de90
void Resource_Distribution::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231de90: ret
    */
    xp2::unimplemented(0x231de90);
}

} // namespace xp2::GameCore::Definition
