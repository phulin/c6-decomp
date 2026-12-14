#include "GameCore/Definition/StartBiasResource.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2217d40
void StartBiasResource::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2217d40: push   r14
    0x2217d42: push   rbx
    0x2217d43: push   rax
    0x2217d44: mov    rbx,rsi
    0x2217d47: mov    r14,rdi
    0x2217d4a: lea    rdi,[r14+0x20]
    0x2217d4e: test   rbx,rbx
    0x2217d51: je     2217d65
    0x2217d53: mov    rsi,rbx
    0x2217d56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217d5b: mov    rdi,rbx
    0x2217d5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2217d63: jmp    2217d6c
    0x2217d65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2217d6a: xor    eax,eax
    0x2217d6c: mov    DWORD PTR [r14+0x18],eax
    0x2217d70: add    rsp,0x8
    0x2217d74: pop    rbx
    0x2217d75: pop    r14
    0x2217d77: ret
    */
    xp2::unimplemented(0x2217d40);
}

// XP2 pending 0x2217d80
void StartBiasResource::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2217d80: add    rdi,0x28
    0x2217d84: test   rsi,rsi
    0x2217d87: je     2217d8e
    0x2217d89: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2217d8e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2217d80);
}

// Linux XP2 RVA 0x226e790
StartBiasResource::StartBiasResource() = default;

// Linux XP2 RVA 0x22804a0
// Linux XP2 RVA 0x22804d0
StartBiasResource::~StartBiasResource() = default;

// XP2 pending 0x231e480
void StartBiasResource::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e480: ret
    */
    xp2::unimplemented(0x231e480);
}

} // namespace GameCore::Definition
