#include "GameCore/Definition/MomentDataType.hpp"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x223f320
MomentDataType::MomentDataType() = default;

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

// Linux XP2 RVA 0x227e030
// Linux XP2 RVA 0x227e060
MomentDataType::~MomentDataType() = default;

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

} // namespace GameCore::Definition
