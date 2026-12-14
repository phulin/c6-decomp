#include "xp2/GameCore/Definition/MomentDataType.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203030
void MomentDataType::SetMomentDataType(const char * momentDataType) {
    /* XP2 assembly
    0x2203030: push   r14
    0x2203032: push   rbx
    0x2203033: push   rax
    0x2203034: mov    rbx,rsi
    0x2203037: mov    r14,rdi
    0x220303a: lea    rdi,[r14+0x28]
    0x220303e: test   rbx,rbx
    0x2203041: je     2203055
    0x2203043: mov    rsi,rbx
    0x2203046: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220304b: mov    rdi,rbx
    0x220304e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2203053: jmp    220305c
    0x2203055: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x220305a: xor    eax,eax
    0x220305c: mov    DWORD PTR [r14+0x18],eax
    0x2203060: add    rsp,0x8
    0x2203064: pop    rbx
    0x2203065: pop    r14
    0x2203067: ret
    */
    xp2::unimplemented(0x2203030);
}

// XP2 pending 0x223f320
MomentDataType::MomentDataType() {
    /* XP2 assembly
    0x223f320: push   r14
    0x223f322: push   rbx
    0x223f323: push   rax
    0x223f324: mov    rbx,rdi
    0x223f327: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223f32c: mov    rax,QWORD PTR [rip+0x18cb42d]        # 3b0a760 <vtable for GameCore::Definition::MomentDataType+0xe46b8>
    0x223f333: add    rax,0x10
    0x223f337: mov    QWORD PTR [rbx],rax
    0x223f33a: lea    rdi,[rbx+0x1c]
    0x223f33e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223f343: lea    rdi,[rbx+0x28]
    0x223f347: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223f34c: add    rsp,0x8
    0x223f350: pop    rbx
    0x223f351: pop    r14
    0x223f353: ret
    0x223f354: mov    r14,rax
    0x223f357: mov    rdi,rbx
    0x223f35a: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223f35f: mov    rdi,r14
    0x223f362: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223f320);
}

// XP2 pending 0x223f370
void MomentDataType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223f370: mov    DWORD PTR [rdi+0x10],esi
    0x223f373: ret
    */
    xp2::unimplemented(0x223f370);
}

// XP2 pending 0x223f380
void MomentDataType::SetName(const xp2::Type<"GameCore::Optional<int>"> & name) {
    /* XP2 assembly
    0x223f380: add    rdi,0x1c
    0x223f384: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x223f380);
}

// XP2 pending 0x227e030
// XP2 pending 0x227e060
MomentDataType::~MomentDataType() {
    /* XP2 assembly
    0x227e030: push   rbx
    0x227e031: mov    rbx,rdi
    0x227e034: mov    rax,QWORD PTR [rip+0x188c725]        # 3b0a760 <vtable for GameCore::Definition::MomentDataType+0xe46b8>
    0x227e03b: add    rax,0x10
    0x227e03f: mov    QWORD PTR [rbx],rax
    0x227e042: lea    rdi,[rbx+0x28]
    0x227e046: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e04b: mov    rdi,rbx
    0x227e04e: pop    rbx
    0x227e04f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e060: push   rbx
    0x227e061: mov    rbx,rdi
    0x227e064: call   1f21630 <GameCore::Definition::MomentDataType::~MomentDataType()@plt>
    0x227e069: mov    rdi,rbx
    0x227e06c: pop    rbx
    0x227e06d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e030);
}

// XP2 pending 0x22e6cc0
void MomentDataType::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e6cc0: mov    DWORD PTR [rdi+0x14],esi
    0x22e6cc3: ret
    */
    xp2::unimplemented(0x22e6cc0);
}

// XP2 pending 0x22e71f0
uint32_t MomentDataType::GetTypeHash() const {
    /* XP2 assembly
    0x22e71f0: mov    eax,DWORD PTR [rdi+0x18]
    0x22e71f3: ret
    */
    xp2::unimplemented(0x22e71f0);
}

// XP2 pending 0x231cfa0
void MomentDataType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cfa0: push   r14
    0x231cfa2: push   rbx
    0x231cfa3: push   rax
    0x231cfa4: mov    r14,rsi
    0x231cfa7: mov    rbx,rdi
    0x231cfaa: call   1f52680 <GameCore::Definition::MomentDataType::GetTypeName() const@plt>
    0x231cfaf: mov    rdi,rbx
    0x231cfb2: mov    rsi,r14
    0x231cfb5: mov    rdx,rax
    0x231cfb8: add    rsp,0x8
    0x231cfbc: pop    rbx
    0x231cfbd: pop    r14
    0x231cfbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231cfa0);
}

// XP2 pending 0x231cfd0
const char * MomentDataType::GetTypeName() const {
    /* XP2 assembly
    0x231cfd0: add    rdi,0x28
    0x231cfd4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231cfd0);
}

} // namespace xp2::GameCore::Definition
