#include "GameCore/Definition/UnitAiType.hpp"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x2281580
// Linux XP2 RVA 0x22815b0
UnitAiType::~UnitAiType() = default;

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

} // namespace GameCore::Definition
