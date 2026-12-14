#include "GameCore/Definition/UnitAiType.hpp"

namespace GameCore::Definition {

// XP2 pending 0x214f220
uint32_t UnitAiType::GetCollectionIndex() const {
    /* XP2 assembly
    0x214f220: mov    eax,DWORD PTR [rdi+0x14]
    0x214f223: ret
    */
    xp2::unimplemented(0x214f220);
}

// XP2 pending 0x2159a40
uint32_t UnitAiType::GetAiTypeHash() const {
    /* XP2 assembly
    0x2159a40: mov    eax,DWORD PTR [rdi+0x18]
    0x2159a43: ret
    */
    xp2::unimplemented(0x2159a40);
}

// XP2 pending 0x21a6270
uint32_t UnitAiType::GetTypeHash() const {
    /* XP2 assembly
    0x21a6270: mov    eax,DWORD PTR [rdi+0x18]
    0x21a6273: ret
    */
    xp2::unimplemented(0x21a6270);
}

// XP2 pending 0x21c1410
xp2::Type<"GameCore::Optional<bool>"> UnitAiType::IsPriority() const {
    /* XP2 assembly
    0x21c1410: push   rbx
    0x21c1411: mov    rbx,rdi
    0x21c1414: add    rsi,0x30
    0x21c1418: call   1f8b2c0 <GameCore::Optional<bool>::Optional(GameCore::Optional<bool> const&)@plt>
    0x21c141d: mov    rax,rbx
    0x21c1420: pop    rbx
    0x21c1421: ret
    */
    xp2::unimplemented(0x21c1410);
}

// XP2 pending 0x221c640
void UnitAiType::SetAiType(const char * aiType) {
    /* XP2 assembly
    0x221c640: push   r14
    0x221c642: push   rbx
    0x221c643: push   rax
    0x221c644: mov    rbx,rsi
    0x221c647: mov    r14,rdi
    0x221c64a: lea    rdi,[r14+0x28]
    0x221c64e: test   rbx,rbx
    0x221c651: je     221c665
    0x221c653: mov    rsi,rbx
    0x221c656: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c65b: mov    rdi,rbx
    0x221c65e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221c663: jmp    221c66c
    0x221c665: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221c66a: xor    eax,eax
    0x221c66c: mov    DWORD PTR [r14+0x18],eax
    0x221c670: add    rsp,0x8
    0x221c674: pop    rbx
    0x221c675: pop    r14
    0x221c677: ret
    */
    xp2::unimplemented(0x221c640);
}

// Linux XP2 RVA 0x22755f0
UnitAiType::UnitAiType() = default;

// XP2 pending 0x2275650
void UnitAiType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2275650: mov    DWORD PTR [rdi+0x10],esi
    0x2275653: ret
    */
    xp2::unimplemented(0x2275650);
}

// XP2 pending 0x2275660
void UnitAiType::SetIsPriority(const xp2::Type<"GameCore::Optional<bool>"> & priority) {
    /* XP2 assembly
    0x2275660: add    rdi,0x30
    0x2275664: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    xp2::unimplemented(0x2275660);
}

// XP2 pending 0x2275670
void UnitAiType::SetTypeValue(const xp2::Type<"GameCore::Optional<int>"> & typeValue) {
    /* XP2 assembly
    0x2275670: add    rdi,0x1c
    0x2275674: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2275670);
}

// Linux XP2 RVA 0x2281580
// Linux XP2 RVA 0x22815b0
UnitAiType::~UnitAiType() = default;

// XP2 pending 0x2312b80
void UnitAiType::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2312b80: mov    DWORD PTR [rdi+0x14],esi
    0x2312b83: ret
    */
    xp2::unimplemented(0x2312b80);
}

// XP2 pending 0x231ef20
void UnitAiType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ef20: push   r14
    0x231ef22: push   rbx
    0x231ef23: push   rax
    0x231ef24: mov    r14,rsi
    0x231ef27: mov    rbx,rdi
    0x231ef2a: call   1e425f0 <GameCore::Definition::UnitAiType::GetTypeName() const@plt>
    0x231ef2f: mov    rdi,rbx
    0x231ef32: mov    rsi,r14
    0x231ef35: mov    rdx,rax
    0x231ef38: add    rsp,0x8
    0x231ef3c: pop    rbx
    0x231ef3d: pop    r14
    0x231ef3f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ef20);
}

// XP2 pending 0x231ef50
const char * UnitAiType::GetTypeName() const {
    /* XP2 assembly
    0x231ef50: add    rdi,0x28
    0x231ef54: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231ef50);
}

// XP2 pending 0x2324d90
int32_t UnitAiType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324d90: mov    eax,DWORD PTR [rdi+0x10]
    0x2324d93: ret
    */
    xp2::unimplemented(0x2324d90);
}

} // namespace GameCore::Definition
