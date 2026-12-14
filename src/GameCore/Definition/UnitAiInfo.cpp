#include "GameCore/Definition/UnitAiInfo.hpp"

namespace GameCore::Definition {

// XP2 pending 0x221c520
void UnitAiInfo::SetAiType(const char * aiType) {
    /* XP2 assembly
    0x221c520: push   r14
    0x221c522: push   rbx
    0x221c523: push   rax
    0x221c524: mov    rbx,rsi
    0x221c527: mov    r14,rdi
    0x221c52a: lea    rdi,[r14+0x20]
    0x221c52e: test   rbx,rbx
    0x221c531: je     221c545
    0x221c533: mov    rsi,rbx
    0x221c536: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c53b: mov    rdi,rbx
    0x221c53e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221c543: jmp    221c54c
    0x221c545: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221c54a: xor    eax,eax
    0x221c54c: mov    DWORD PTR [r14+0x18],eax
    0x221c550: add    rsp,0x8
    0x221c554: pop    rbx
    0x221c555: pop    r14
    0x221c557: ret
    */
    xp2::unimplemented(0x221c520);
}

// XP2 pending 0x221c560
void UnitAiInfo::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x221c560: add    rdi,0x28
    0x221c564: test   rsi,rsi
    0x221c567: je     221c56e
    0x221c569: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c56e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221c560);
}

// Linux XP2 RVA 0x2275480
UnitAiInfo::UnitAiInfo() = default;

// Linux XP2 RVA 0x2281530
// Linux XP2 RVA 0x2281560
UnitAiInfo::~UnitAiInfo() = default;

// XP2 pending 0x231eef0
void UnitAiInfo::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231eef0: ret
    */
    xp2::unimplemented(0x231eef0);
}

// XP2 pending 0x2702be0
const char * UnitAiInfo::GetUnitType() const {
    /* XP2 assembly
    0x2702be0: add    rdi,0x28
    0x2702be4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x2702be0);
}

} // namespace GameCore::Definition
