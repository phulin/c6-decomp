#include "xp2/GameCore/Definition/GovernorCannotAssign.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21d7130
uint32_t GovernorCannotAssign::GetTypeHash() const {
    /* XP2 assembly
    0x21d7130: mov    eax,DWORD PTR [rdi+0x18]
    0x21d7133: ret
    */
    xp2::unimplemented(0x21d7130);
}

// XP2 pending 0x21fb740
void GovernorCannotAssign::SetGovernorType(const char * governorType) {
    /* XP2 assembly
    0x21fb740: push   r14
    0x21fb742: push   rbx
    0x21fb743: push   rax
    0x21fb744: mov    rbx,rsi
    0x21fb747: mov    r14,rdi
    0x21fb74a: lea    rdi,[r14+0x20]
    0x21fb74e: test   rbx,rbx
    0x21fb751: je     21fb765
    0x21fb753: mov    rsi,rbx
    0x21fb756: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb75b: mov    rdi,rbx
    0x21fb75e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb763: jmp    21fb76c
    0x21fb765: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb76a: xor    eax,eax
    0x21fb76c: mov    DWORD PTR [r14+0x18],eax
    0x21fb770: add    rsp,0x8
    0x21fb774: pop    rbx
    0x21fb775: pop    r14
    0x21fb777: ret
    */
    xp2::unimplemented(0x21fb740);
}

// XP2 pending 0x2236c00
GovernorCannotAssign::GovernorCannotAssign() {
    /* XP2 assembly
    0x2236c00: push   r14
    0x2236c02: push   rbx
    0x2236c03: push   rax
    0x2236c04: mov    rbx,rdi
    0x2236c07: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2236c0c: mov    rax,QWORD PTR [rip+0x18e9f7d]        # 3b20b90 <vtable for GameCore::Definition::GovernorCannotAssign+0xfb7a8>
    0x2236c13: add    rax,0x10
    0x2236c17: mov    QWORD PTR [rbx],rax
    0x2236c1a: lea    rdi,[rbx+0x20]
    0x2236c1e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2236c23: add    rsp,0x8
    0x2236c27: pop    rbx
    0x2236c28: pop    r14
    0x2236c2a: ret
    0x2236c2b: mov    r14,rax
    0x2236c2e: mov    rdi,rbx
    0x2236c31: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236c36: mov    rdi,r14
    0x2236c39: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2236c00);
}

// XP2 pending 0x2236c40
void GovernorCannotAssign::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2236c40: mov    DWORD PTR [rdi+0x10],esi
    0x2236c43: ret
    */
    xp2::unimplemented(0x2236c40);
}

// XP2 pending 0x2236c50
void GovernorCannotAssign::SetIsCannotAssign(bool cannotAssign) {
    /* XP2 assembly
    0x2236c50: mov    al,BYTE PTR [rdi+0x28]
    0x2236c53: and    al,0xfe
    0x2236c55: or     al,sil
    0x2236c58: mov    BYTE PTR [rdi+0x28],al
    0x2236c5b: ret
    */
    xp2::unimplemented(0x2236c50);
}

// XP2 pending 0x227c850
// XP2 pending 0x227c880
GovernorCannotAssign::~GovernorCannotAssign() {
    /* XP2 assembly
    0x227c850: push   rbx
    0x227c851: mov    rbx,rdi
    0x227c854: mov    rax,QWORD PTR [rip+0x18a4335]        # 3b20b90 <vtable for GameCore::Definition::GovernorCannotAssign+0xfb7a8>
    0x227c85b: add    rax,0x10
    0x227c85f: mov    QWORD PTR [rbx],rax
    0x227c862: lea    rdi,[rbx+0x20]
    0x227c866: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c86b: mov    rdi,rbx
    0x227c86e: pop    rbx
    0x227c86f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c880: push   rbx
    0x227c881: mov    rbx,rdi
    0x227c884: call   1ef1820 <GameCore::Definition::GovernorCannotAssign::~GovernorCannotAssign()@plt>
    0x227c889: mov    rdi,rbx
    0x227c88c: pop    rbx
    0x227c88d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c850);
}

// XP2 pending 0x22d50b0
void GovernorCannotAssign::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d50b0: mov    DWORD PTR [rdi+0x14],esi
    0x22d50b3: ret
    */
    xp2::unimplemented(0x22d50b0);
}

// XP2 pending 0x231c560
void GovernorCannotAssign::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c560: push   r14
    0x231c562: push   rbx
    0x231c563: push   rax
    0x231c564: mov    r14,rsi
    0x231c567: mov    rbx,rdi
    0x231c56a: call   1ef1fa0 <GameCore::Definition::GovernorCannotAssign::GetTypeName() const@plt>
    0x231c56f: mov    rdi,rbx
    0x231c572: mov    rsi,r14
    0x231c575: mov    rdx,rax
    0x231c578: add    rsp,0x8
    0x231c57c: pop    rbx
    0x231c57d: pop    r14
    0x231c57f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c560);
}

// XP2 pending 0x231c590
const char * GovernorCannotAssign::GetTypeName() const {
    /* XP2 assembly
    0x231c590: add    rdi,0x20
    0x231c594: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231c590);
}

} // namespace xp2::GameCore::Definition
