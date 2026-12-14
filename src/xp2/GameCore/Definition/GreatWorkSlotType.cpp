#include "xp2/GameCore/Definition/GreatWorkSlotType.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fdc40
void GreatWorkSlotType::SetGreatWorkSlotType(const char * greatWorkSlotType) {
    /* XP2 assembly
    0x21fdc40: push   r14
    0x21fdc42: push   rbx
    0x21fdc43: push   rax
    0x21fdc44: mov    rbx,rsi
    0x21fdc47: mov    r14,rdi
    0x21fdc4a: lea    rdi,[r14+0x20]
    0x21fdc4e: test   rbx,rbx
    0x21fdc51: je     21fdc65
    0x21fdc53: mov    rsi,rbx
    0x21fdc56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fdc5b: mov    rdi,rbx
    0x21fdc5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fdc63: jmp    21fdc6c
    0x21fdc65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fdc6a: xor    eax,eax
    0x21fdc6c: mov    DWORD PTR [r14+0x18],eax
    0x21fdc70: add    rsp,0x8
    0x21fdc74: pop    rbx
    0x21fdc75: pop    r14
    0x21fdc77: ret
    */
    xp2::unimplemented(0x21fdc40);
}

// XP2 pending 0x2239280
GreatWorkSlotType::GreatWorkSlotType() {
    /* XP2 assembly
    0x2239280: push   r14
    0x2239282: push   rbx
    0x2239283: push   rax
    0x2239284: mov    rbx,rdi
    0x2239287: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223928c: mov    rax,QWORD PTR [rip+0x18e38dd]        # 3b1cb70 <vtable for GameCore::Definition::GreatWorkSlotType+0xf7408>
    0x2239293: add    rax,0x10
    0x2239297: mov    QWORD PTR [rbx],rax
    0x223929a: lea    rdi,[rbx+0x20]
    0x223929e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22392a3: add    rsp,0x8
    0x22392a7: pop    rbx
    0x22392a8: pop    r14
    0x22392aa: ret
    0x22392ab: mov    r14,rax
    0x22392ae: mov    rdi,rbx
    0x22392b1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22392b6: mov    rdi,r14
    0x22392b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2239280);
}

// XP2 pending 0x22392c0
void GreatWorkSlotType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22392c0: mov    DWORD PTR [rdi+0x10],esi
    0x22392c3: ret
    */
    xp2::unimplemented(0x22392c0);
}

// XP2 pending 0x227cf40
// XP2 pending 0x227cf70
GreatWorkSlotType::~GreatWorkSlotType() {
    /* XP2 assembly
    0x227cf40: push   rbx
    0x227cf41: mov    rbx,rdi
    0x227cf44: mov    rax,QWORD PTR [rip+0x189fc25]        # 3b1cb70 <vtable for GameCore::Definition::GreatWorkSlotType+0xf7408>
    0x227cf4b: add    rax,0x10
    0x227cf4f: mov    QWORD PTR [rbx],rax
    0x227cf52: lea    rdi,[rbx+0x20]
    0x227cf56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cf5b: mov    rdi,rbx
    0x227cf5e: pop    rbx
    0x227cf5f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227cf70: push   rbx
    0x227cf71: mov    rbx,rdi
    0x227cf74: call   1f1d2a0 <GameCore::Definition::GreatWorkSlotType::~GreatWorkSlotType()@plt>
    0x227cf79: mov    rdi,rbx
    0x227cf7c: pop    rbx
    0x227cf7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227cf40);
}

// XP2 pending 0x22969d0
int32_t GreatWorkSlotType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22969d0: mov    eax,DWORD PTR [rdi+0x10]
    0x22969d3: ret
    */
    xp2::unimplemented(0x22969d0);
}

// XP2 pending 0x22db1e0
void GreatWorkSlotType::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22db1e0: mov    DWORD PTR [rdi+0x14],esi
    0x22db1e3: ret
    */
    xp2::unimplemented(0x22db1e0);
}

// XP2 pending 0x231c8e0
void GreatWorkSlotType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c8e0: push   r14
    0x231c8e2: push   rbx
    0x231c8e3: push   rax
    0x231c8e4: mov    r14,rsi
    0x231c8e7: mov    rbx,rdi
    0x231c8ea: call   1e54850 <GameCore::Definition::GreatWorkSlotType::GetTypeName() const@plt>
    0x231c8ef: mov    rdi,rbx
    0x231c8f2: mov    rsi,r14
    0x231c8f5: mov    rdx,rax
    0x231c8f8: add    rsp,0x8
    0x231c8fc: pop    rbx
    0x231c8fd: pop    r14
    0x231c8ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c8e0);
}

// XP2 pending 0x231c910
const char * GreatWorkSlotType::GetTypeName() const {
    /* XP2 assembly
    0x231c910: add    rdi,0x20
    0x231c914: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231c910);
}

} // namespace xp2::GameCore::Definition
