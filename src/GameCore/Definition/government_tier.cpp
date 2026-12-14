#include "GameCore/Definition/government_tier.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fb070
void GovernmentTier::SetTierType(const char * tierType) {
    /* XP2 assembly
    0x21fb070: push   r14
    0x21fb072: push   rbx
    0x21fb073: push   rax
    0x21fb074: mov    rbx,rsi
    0x21fb077: mov    r14,rdi
    0x21fb07a: lea    rdi,[r14+0x20]
    0x21fb07e: test   rbx,rbx
    0x21fb081: je     21fb095
    0x21fb083: mov    rsi,rbx
    0x21fb086: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fb08b: mov    rdi,rbx
    0x21fb08e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fb093: jmp    21fb09c
    0x21fb095: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fb09a: xor    eax,eax
    0x21fb09c: mov    DWORD PTR [r14+0x18],eax
    0x21fb0a0: add    rsp,0x8
    0x21fb0a4: pop    rbx
    0x21fb0a5: pop    r14
    0x21fb0a7: ret
    */
    ::xp2::unimplemented(0x21fb070);
}

// XP2 pending 0x22363d0
void GovernmentTier::Construct() {
    /* XP2 assembly
    0x22363d0: push   r14
    0x22363d2: push   rbx
    0x22363d3: push   rax
    0x22363d4: mov    rbx,rdi
    0x22363d7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22363dc: mov    rax,QWORD PTR [rip+0x18dc36d]        # 3b12750 <vtable for GameCore::Definition::GovernmentTier+0xed468>
    0x22363e3: add    rax,0x10
    0x22363e7: mov    QWORD PTR [rbx],rax
    0x22363ea: lea    rdi,[rbx+0x20]
    0x22363ee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22363f3: add    rbx,0x28
    0x22363f7: mov    rdi,rbx
    0x22363fa: add    rsp,0x8
    0x22363fe: pop    rbx
    0x22363ff: pop    r14
    0x2236401: jmp    1ef0360 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::DefinitionReferenceCollection()@plt>
    0x2236406: mov    r14,rax
    0x2236409: mov    rdi,rbx
    0x223640c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2236411: mov    rdi,r14
    0x2236414: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22363d0);
}

// XP2 pending 0x2236420
void GovernmentTier::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2236420: mov    DWORD PTR [rdi+0x10],esi
    0x2236423: ret
    */
    ::xp2::unimplemented(0x2236420);
}

// XP2 pending 0x2236430
void GovernmentTier::SetSorting(int32_t sorting) {
    /* XP2 assembly
    0x2236430: mov    DWORD PTR [rdi+0x1c],esi
    0x2236433: ret
    */
    ::xp2::unimplemented(0x2236430);
}

// XP2 pending 0x227c650
// XP2 pending 0x227c680
void GovernmentTier::Destruct() {
    /* XP2 assembly
    0x227c650: push   rbx
    0x227c651: mov    rbx,rdi
    0x227c654: mov    rax,QWORD PTR [rip+0x18960f5]        # 3b12750 <vtable for GameCore::Definition::GovernmentTier+0xed468>
    0x227c65b: add    rax,0x10
    0x227c65f: mov    QWORD PTR [rbx],rax
    0x227c662: lea    rdi,[rbx+0x28]
    0x227c666: call   1ea6d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::~DefinitionReferenceCollection()@plt>
    0x227c66b: lea    rdi,[rbx+0x20]
    0x227c66f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c674: mov    rdi,rbx
    0x227c677: pop    rbx
    0x227c678: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c680: push   rbx
    0x227c681: mov    rbx,rdi
    0x227c684: call   1f90650 <GameCore::Definition::GovernmentTier::~GovernmentTier()@plt>
    0x227c689: mov    rdi,rbx
    0x227c68c: pop    rbx
    0x227c68d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c650);
}

// XP2 pending 0x2284450
int32_t GovernmentTier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284450: mov    eax,DWORD PTR [rdi+0x10]
    0x2284453: ret
    */
    ::xp2::unimplemented(0x2284450);
}

// XP2 pending 0x2294e10
void GovernmentTier::SetGovernmentsOfTier(GameCore::Definition::GovernmentReferenceCollection && governmentsOfTier) {
    /* XP2 assembly
    0x2294e10: add    rdi,0x28
    0x2294e14: jmp    1eb1990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>&&)@plt>
    */
    ::xp2::unimplemented(0x2294e10);
}

// XP2 pending 0x22d3840
void GovernmentTier::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d3840: mov    DWORD PTR [rdi+0x14],esi
    0x22d3843: ret
    */
    ::xp2::unimplemented(0x22d3840);
}

// XP2 pending 0x231c460
void GovernmentTier::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c460: push   r14
    0x231c462: push   rbx
    0x231c463: push   rax
    0x231c464: mov    r14,rsi
    0x231c467: mov    rbx,rdi
    0x231c46a: call   1ec9670 <GameCore::Definition::GovernmentTier::GetTypeName() const@plt>
    0x231c46f: mov    rdi,rbx
    0x231c472: mov    rsi,r14
    0x231c475: mov    rdx,rax
    0x231c478: add    rsp,0x8
    0x231c47c: pop    rbx
    0x231c47d: pop    r14
    0x231c47f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c460);
}

// XP2 pending 0x231c490
const char * GovernmentTier::GetTypeName() const {
    /* XP2 assembly
    0x231c490: add    rdi,0x20
    0x231c494: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231c490);
}

} // namespace GameCore::Definition
