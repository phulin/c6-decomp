#include "GameCore/Definition/building.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21ec670
void Building::SetAdjacentDistrict(const char * adjacentDistrict) {
    /* XP2 assembly
    0x21ec670: push   r15
    0x21ec672: push   r14
    0x21ec674: push   rbx
    0x21ec675: sub    rsp,0x10
    0x21ec679: mov    rbx,rsi
    0x21ec67c: mov    r14,rdi
    0x21ec67f: test   rbx,rbx
    0x21ec682: je     21ec6b4
    0x21ec684: lea    r15,[rsp+0x8]
    0x21ec689: mov    rdi,r15
    0x21ec68c: mov    rsi,rbx
    0x21ec68f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec694: lea    rdi,[r14+0x78]
    0x21ec698: mov    rsi,r15
    0x21ec69b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec6a0: lea    rdi,[rsp+0x8]
    0x21ec6a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec6aa: mov    rdi,rbx
    0x21ec6ad: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ec6b2: jmp    21ec6bf
    0x21ec6b4: lea    rdi,[r14+0x78]
    0x21ec6b8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec6bd: xor    eax,eax
    0x21ec6bf: mov    DWORD PTR [r14+0x1c],eax
    0x21ec6c3: add    rsp,0x10
    0x21ec6c7: pop    rbx
    0x21ec6c8: pop    r14
    0x21ec6ca: pop    r15
    0x21ec6cc: ret
    0x21ec6cd: mov    rbx,rax
    0x21ec6d0: lea    rdi,[rsp+0x8]
    0x21ec6d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec6da: mov    rdi,rbx
    0x21ec6dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ec670);
}

// XP2 pending 0x21ec6f0
void Building::SetAdjacentImprovement(const char * adjacentImprovement) {
    /* XP2 assembly
    0x21ec6f0: push   r14
    0x21ec6f2: push   rbx
    0x21ec6f3: push   rax
    0x21ec6f4: mov    rbx,rdi
    0x21ec6f7: test   rsi,rsi
    0x21ec6fa: je     21ec729
    0x21ec6fc: mov    r14,rsp
    0x21ec6ff: mov    rdi,r14
    0x21ec702: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec707: add    rbx,0x88
    0x21ec70e: mov    rdi,rbx
    0x21ec711: mov    rsi,r14
    0x21ec714: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec719: mov    rdi,rsp
    0x21ec71c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec721: add    rsp,0x8
    0x21ec725: pop    rbx
    0x21ec726: pop    r14
    0x21ec728: ret
    0x21ec729: add    rbx,0x88
    0x21ec730: mov    rdi,rbx
    0x21ec733: add    rsp,0x8
    0x21ec737: pop    rbx
    0x21ec738: pop    r14
    0x21ec73a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec73f: mov    rbx,rax
    0x21ec742: mov    rdi,rsp
    0x21ec745: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec74a: mov    rdi,rbx
    0x21ec74d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ec6f0);
}

// XP2 pending 0x21ec760
void Building::SetAdjacentResource(const char * adjacentResource) {
    /* XP2 assembly
    0x21ec760: push   r14
    0x21ec762: push   rbx
    0x21ec763: push   rax
    0x21ec764: mov    rbx,rdi
    0x21ec767: test   rsi,rsi
    0x21ec76a: je     21ec799
    0x21ec76c: mov    r14,rsp
    0x21ec76f: mov    rdi,r14
    0x21ec772: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec777: add    rbx,0x98
    0x21ec77e: mov    rdi,rbx
    0x21ec781: mov    rsi,r14
    0x21ec784: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec789: mov    rdi,rsp
    0x21ec78c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec791: add    rsp,0x8
    0x21ec795: pop    rbx
    0x21ec796: pop    r14
    0x21ec798: ret
    0x21ec799: add    rbx,0x98
    0x21ec7a0: mov    rdi,rbx
    0x21ec7a3: add    rsp,0x8
    0x21ec7a7: pop    rbx
    0x21ec7a8: pop    r14
    0x21ec7aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec7af: mov    rbx,rax
    0x21ec7b2: mov    rdi,rsp
    0x21ec7b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec7ba: mov    rdi,rbx
    0x21ec7bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ec760);
}

// XP2 pending 0x21ec7d0
void Building::SetAdvisorType(const char * advisorType) {
    /* XP2 assembly
    0x21ec7d0: push   r14
    0x21ec7d2: push   rbx
    0x21ec7d3: push   rax
    0x21ec7d4: mov    rbx,rdi
    0x21ec7d7: test   rsi,rsi
    0x21ec7da: je     21ec809
    0x21ec7dc: mov    r14,rsp
    0x21ec7df: mov    rdi,r14
    0x21ec7e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec7e7: add    rbx,0xa8
    0x21ec7ee: mov    rdi,rbx
    0x21ec7f1: mov    rsi,r14
    0x21ec7f4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec7f9: mov    rdi,rsp
    0x21ec7fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec801: add    rsp,0x8
    0x21ec805: pop    rbx
    0x21ec806: pop    r14
    0x21ec808: ret
    0x21ec809: add    rbx,0xa8
    0x21ec810: mov    rdi,rbx
    0x21ec813: add    rsp,0x8
    0x21ec817: pop    rbx
    0x21ec818: pop    r14
    0x21ec81a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec81f: mov    rbx,rax
    0x21ec822: mov    rdi,rsp
    0x21ec825: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec82a: mov    rdi,rbx
    0x21ec82d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ec7d0);
}

// XP2 pending 0x21ec840
void Building::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21ec840: push   r14
    0x21ec842: push   rbx
    0x21ec843: push   rax
    0x21ec844: mov    rbx,rsi
    0x21ec847: mov    r14,rdi
    0x21ec84a: lea    rdi,[r14+0x60]
    0x21ec84e: test   rbx,rbx
    0x21ec851: je     21ec865
    0x21ec853: mov    rsi,rbx
    0x21ec856: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ec85b: mov    rdi,rbx
    0x21ec85e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ec863: jmp    21ec86c
    0x21ec865: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ec86a: xor    eax,eax
    0x21ec86c: mov    DWORD PTR [r14+0x18],eax
    0x21ec870: add    rsp,0x8
    0x21ec874: pop    rbx
    0x21ec875: pop    r14
    0x21ec877: ret
    */
    ::xp2::unimplemented(0x21ec840);
}

// XP2 pending 0x21ec880
void Building::SetCityAdjacentTerrain(const char * cityAdjacentTerrain) {
    /* XP2 assembly
    0x21ec880: push   r14
    0x21ec882: push   rbx
    0x21ec883: push   rax
    0x21ec884: mov    rbx,rdi
    0x21ec887: test   rsi,rsi
    0x21ec88a: je     21ec8b9
    0x21ec88c: mov    r14,rsp
    0x21ec88f: mov    rdi,r14
    0x21ec892: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec897: add    rbx,0xb8
    0x21ec89e: mov    rdi,rbx
    0x21ec8a1: mov    rsi,r14
    0x21ec8a4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec8a9: mov    rdi,rsp
    0x21ec8ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec8b1: add    rsp,0x8
    0x21ec8b5: pop    rbx
    0x21ec8b6: pop    r14
    0x21ec8b8: ret
    0x21ec8b9: add    rbx,0xb8
    0x21ec8c0: mov    rdi,rbx
    0x21ec8c3: add    rsp,0x8
    0x21ec8c7: pop    rbx
    0x21ec8c8: pop    r14
    0x21ec8ca: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec8cf: mov    rbx,rax
    0x21ec8d2: mov    rdi,rsp
    0x21ec8d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec8da: mov    rdi,rbx
    0x21ec8dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ec880);
}

// XP2 pending 0x21ec8f0
void Building::SetDescription(const char * description) {
    /* XP2 assembly
    0x21ec8f0: push   r14
    0x21ec8f2: push   rbx
    0x21ec8f3: push   rax
    0x21ec8f4: mov    rbx,rdi
    0x21ec8f7: test   rsi,rsi
    0x21ec8fa: je     21ec929
    0x21ec8fc: mov    r14,rsp
    0x21ec8ff: mov    rdi,r14
    0x21ec902: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec907: add    rbx,0xc8
    0x21ec90e: mov    rdi,rbx
    0x21ec911: mov    rsi,r14
    0x21ec914: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec919: mov    rdi,rsp
    0x21ec91c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec921: add    rsp,0x8
    0x21ec925: pop    rbx
    0x21ec926: pop    r14
    0x21ec928: ret
    0x21ec929: add    rbx,0xc8
    0x21ec930: mov    rdi,rbx
    0x21ec933: add    rsp,0x8
    0x21ec937: pop    rbx
    0x21ec938: pop    r14
    0x21ec93a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec93f: mov    rbx,rax
    0x21ec942: mov    rdi,rsp
    0x21ec945: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec94a: mov    rdi,rbx
    0x21ec94d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ec8f0);
}

// XP2 pending 0x21ec960
void Building::SetGovernmentTierRequirement(const char * governmentTierRequirement) {
    /* XP2 assembly
    0x21ec960: push   r14
    0x21ec962: push   rbx
    0x21ec963: push   rax
    0x21ec964: mov    rbx,rdi
    0x21ec967: test   rsi,rsi
    0x21ec96a: je     21ec999
    0x21ec96c: mov    r14,rsp
    0x21ec96f: mov    rdi,r14
    0x21ec972: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ec977: add    rbx,0xd8
    0x21ec97e: mov    rdi,rbx
    0x21ec981: mov    rsi,r14
    0x21ec984: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ec989: mov    rdi,rsp
    0x21ec98c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec991: add    rsp,0x8
    0x21ec995: pop    rbx
    0x21ec996: pop    r14
    0x21ec998: ret
    0x21ec999: add    rbx,0xd8
    0x21ec9a0: mov    rdi,rbx
    0x21ec9a3: add    rsp,0x8
    0x21ec9a7: pop    rbx
    0x21ec9a8: pop    r14
    0x21ec9aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ec9af: mov    rbx,rax
    0x21ec9b2: mov    rdi,rsp
    0x21ec9b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ec9ba: mov    rdi,rbx
    0x21ec9bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ec960);
}

// XP2 pending 0x21ec9d0
void Building::SetName(const char * name) {
    /* XP2 assembly
    0x21ec9d0: add    rdi,0x68
    0x21ec9d4: test   rsi,rsi
    0x21ec9d7: je     21ec9de
    0x21ec9d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ec9de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21ec9d0);
}

// XP2 pending 0x21ec9f0
void Building::SetObsoleteEra(const char * obsoleteEra) {
    /* XP2 assembly
    0x21ec9f0: add    rdi,0x70
    0x21ec9f4: test   rsi,rsi
    0x21ec9f7: je     21ec9fe
    0x21ec9f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ec9fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21ec9f0);
}

// XP2 pending 0x21eca10
void Building::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x21eca10: push   r14
    0x21eca12: push   rbx
    0x21eca13: push   rax
    0x21eca14: mov    rbx,rdi
    0x21eca17: test   rsi,rsi
    0x21eca1a: je     21eca49
    0x21eca1c: mov    r14,rsp
    0x21eca1f: mov    rdi,r14
    0x21eca22: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eca27: add    rbx,0xe8
    0x21eca2e: mov    rdi,rbx
    0x21eca31: mov    rsi,r14
    0x21eca34: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eca39: mov    rdi,rsp
    0x21eca3c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eca41: add    rsp,0x8
    0x21eca45: pop    rbx
    0x21eca46: pop    r14
    0x21eca48: ret
    0x21eca49: add    rbx,0xe8
    0x21eca50: mov    rdi,rbx
    0x21eca53: add    rsp,0x8
    0x21eca57: pop    rbx
    0x21eca58: pop    r14
    0x21eca5a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eca5f: mov    rbx,rax
    0x21eca62: mov    rdi,rsp
    0x21eca65: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eca6a: mov    rdi,rbx
    0x21eca6d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21eca10);
}

// XP2 pending 0x21eca80
void Building::SetPrereqDistrict(const char * prereqDistrict) {
    /* XP2 assembly
    0x21eca80: push   r14
    0x21eca82: push   rbx
    0x21eca83: push   rax
    0x21eca84: mov    rbx,rdi
    0x21eca87: test   rsi,rsi
    0x21eca8a: je     21ecab9
    0x21eca8c: mov    r14,rsp
    0x21eca8f: mov    rdi,r14
    0x21eca92: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eca97: add    rbx,0xf8
    0x21eca9e: mov    rdi,rbx
    0x21ecaa1: mov    rsi,r14
    0x21ecaa4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecaa9: mov    rdi,rsp
    0x21ecaac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecab1: add    rsp,0x8
    0x21ecab5: pop    rbx
    0x21ecab6: pop    r14
    0x21ecab8: ret
    0x21ecab9: add    rbx,0xf8
    0x21ecac0: mov    rdi,rbx
    0x21ecac3: add    rsp,0x8
    0x21ecac7: pop    rbx
    0x21ecac8: pop    r14
    0x21ecaca: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecacf: mov    rbx,rax
    0x21ecad2: mov    rdi,rsp
    0x21ecad5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecada: mov    rdi,rbx
    0x21ecadd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21eca80);
}

// XP2 pending 0x21ecaf0
void Building::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x21ecaf0: push   r14
    0x21ecaf2: push   rbx
    0x21ecaf3: push   rax
    0x21ecaf4: mov    rbx,rdi
    0x21ecaf7: test   rsi,rsi
    0x21ecafa: je     21ecb29
    0x21ecafc: mov    r14,rsp
    0x21ecaff: mov    rdi,r14
    0x21ecb02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ecb07: add    rbx,0x108
    0x21ecb0e: mov    rdi,rbx
    0x21ecb11: mov    rsi,r14
    0x21ecb14: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecb19: mov    rdi,rsp
    0x21ecb1c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecb21: add    rsp,0x8
    0x21ecb25: pop    rbx
    0x21ecb26: pop    r14
    0x21ecb28: ret
    0x21ecb29: add    rbx,0x108
    0x21ecb30: mov    rdi,rbx
    0x21ecb33: add    rsp,0x8
    0x21ecb37: pop    rbx
    0x21ecb38: pop    r14
    0x21ecb3a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecb3f: mov    rbx,rax
    0x21ecb42: mov    rdi,rsp
    0x21ecb45: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecb4a: mov    rdi,rbx
    0x21ecb4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ecaf0);
}

// XP2 pending 0x21ecb60
void Building::SetPurchaseYield(const char * purchaseYield) {
    /* XP2 assembly
    0x21ecb60: push   r15
    0x21ecb62: push   r14
    0x21ecb64: push   rbx
    0x21ecb65: sub    rsp,0x10
    0x21ecb69: mov    rbx,rsi
    0x21ecb6c: mov    r14,rdi
    0x21ecb6f: test   rbx,rbx
    0x21ecb72: je     21ecba7
    0x21ecb74: lea    r15,[rsp+0x8]
    0x21ecb79: mov    rdi,r15
    0x21ecb7c: mov    rsi,rbx
    0x21ecb7f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ecb84: lea    rdi,[r14+0x118]
    0x21ecb8b: mov    rsi,r15
    0x21ecb8e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecb93: lea    rdi,[rsp+0x8]
    0x21ecb98: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecb9d: mov    rdi,rbx
    0x21ecba0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ecba5: jmp    21ecbb5
    0x21ecba7: lea    rdi,[r14+0x118]
    0x21ecbae: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecbb3: xor    eax,eax
    0x21ecbb5: mov    DWORD PTR [r14+0x20],eax
    0x21ecbb9: add    rsp,0x10
    0x21ecbbd: pop    rbx
    0x21ecbbe: pop    r14
    0x21ecbc0: pop    r15
    0x21ecbc2: ret
    0x21ecbc3: mov    rbx,rax
    0x21ecbc6: lea    rdi,[rsp+0x8]
    0x21ecbcb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecbd0: mov    rdi,rbx
    0x21ecbd3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ecb60);
}

// XP2 pending 0x21ecbe0
void Building::SetQuote(const char * quote) {
    /* XP2 assembly
    0x21ecbe0: push   r14
    0x21ecbe2: push   rbx
    0x21ecbe3: push   rax
    0x21ecbe4: mov    rbx,rdi
    0x21ecbe7: test   rsi,rsi
    0x21ecbea: je     21ecc19
    0x21ecbec: mov    r14,rsp
    0x21ecbef: mov    rdi,r14
    0x21ecbf2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ecbf7: add    rbx,0x128
    0x21ecbfe: mov    rdi,rbx
    0x21ecc01: mov    rsi,r14
    0x21ecc04: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecc09: mov    rdi,rsp
    0x21ecc0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecc11: add    rsp,0x8
    0x21ecc15: pop    rbx
    0x21ecc16: pop    r14
    0x21ecc18: ret
    0x21ecc19: add    rbx,0x128
    0x21ecc20: mov    rdi,rbx
    0x21ecc23: add    rsp,0x8
    0x21ecc27: pop    rbx
    0x21ecc28: pop    r14
    0x21ecc2a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecc2f: mov    rbx,rax
    0x21ecc32: mov    rdi,rsp
    0x21ecc35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecc3a: mov    rdi,rbx
    0x21ecc3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ecbe0);
}

// XP2 pending 0x21ecc50
void Building::SetQuoteAudio(const char * quoteAudio) {
    /* XP2 assembly
    0x21ecc50: push   r14
    0x21ecc52: push   rbx
    0x21ecc53: push   rax
    0x21ecc54: mov    rbx,rdi
    0x21ecc57: test   rsi,rsi
    0x21ecc5a: je     21ecc89
    0x21ecc5c: mov    r14,rsp
    0x21ecc5f: mov    rdi,r14
    0x21ecc62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ecc67: add    rbx,0x138
    0x21ecc6e: mov    rdi,rbx
    0x21ecc71: mov    rsi,r14
    0x21ecc74: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecc79: mov    rdi,rsp
    0x21ecc7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecc81: add    rsp,0x8
    0x21ecc85: pop    rbx
    0x21ecc86: pop    r14
    0x21ecc88: ret
    0x21ecc89: add    rbx,0x138
    0x21ecc90: mov    rdi,rbx
    0x21ecc93: add    rsp,0x8
    0x21ecc97: pop    rbx
    0x21ecc98: pop    r14
    0x21ecc9a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecc9f: mov    rbx,rax
    0x21ecca2: mov    rdi,rsp
    0x21ecca5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eccaa: mov    rdi,rbx
    0x21eccad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ecc50);
}

// XP2 pending 0x21eccc0
void Building::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21eccc0: push   r14
    0x21eccc2: push   rbx
    0x21eccc3: push   rax
    0x21eccc4: mov    rbx,rdi
    0x21eccc7: test   rsi,rsi
    0x21eccca: je     21eccf9
    0x21ecccc: mov    r14,rsp
    0x21ecccf: mov    rdi,r14
    0x21eccd2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eccd7: add    rbx,0x148
    0x21eccde: mov    rdi,rbx
    0x21ecce1: mov    rsi,r14
    0x21ecce4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ecce9: mov    rdi,rsp
    0x21eccec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eccf1: add    rsp,0x8
    0x21eccf5: pop    rbx
    0x21eccf6: pop    r14
    0x21eccf8: ret
    0x21eccf9: add    rbx,0x148
    0x21ecd00: mov    rdi,rbx
    0x21ecd03: add    rsp,0x8
    0x21ecd07: pop    rbx
    0x21ecd08: pop    r14
    0x21ecd0a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ecd0f: mov    rbx,rax
    0x21ecd12: mov    rdi,rsp
    0x21ecd15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ecd1a: mov    rdi,rbx
    0x21ecd1d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21eccc0);
}

// XP2 pending 0x2224640
void Building::Construct() {
    /* XP2 assembly
    0x2224640: push   rbp
    0x2224641: push   r15
    0x2224643: push   r14
    0x2224645: push   r13
    0x2224647: push   r12
    0x2224649: push   rbx
    0x222464a: sub    rsp,0x68
    0x222464e: mov    rbx,rdi
    0x2224651: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2224656: mov    rax,QWORD PTR [rip+0x18f7403]        # 3b1ba60 <vtable for GameCore::Definition::Building+0xf7f38>
    0x222465d: add    rax,0x10
    0x2224661: mov    QWORD PTR [rbx],rax
    0x2224664: lea    rdi,[rbx+0x4c]
    0x2224668: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222466d: lea    rdi,[rbx+0x54]
    0x2224671: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2224676: lea    r15,[rbx+0x60]
    0x222467a: mov    rdi,r15
    0x222467d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2224682: lea    rbp,[rbx+0x68]
    0x2224686: mov    rdi,rbp
    0x2224689: mov    QWORD PTR [rsp+0x60],r15
    0x222468e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2224693: lea    r12,[rbx+0x70]
    0x2224697: mov    rdi,r12
    0x222469a: mov    QWORD PTR [rsp+0x58],rbp
    0x222469f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22246a4: lea    r14,[rbx+0x78]
    0x22246a8: mov    rdi,r14
    0x22246ab: mov    QWORD PTR [rsp+0x50],r12
    0x22246b0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246b5: lea    r13,[rbx+0x88]
    0x22246bc: mov    rdi,r13
    0x22246bf: mov    QWORD PTR [rsp+0x48],r14
    0x22246c4: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246c9: lea    rdi,[rbx+0x98]
    0x22246d0: mov    QWORD PTR [rsp+0x38],rdi
    0x22246d5: mov    QWORD PTR [rsp+0x40],r13
    0x22246da: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246df: lea    rdi,[rbx+0xa8]
    0x22246e6: mov    QWORD PTR [rsp+0x30],rdi
    0x22246eb: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22246f0: lea    rdi,[rbx+0xb8]
    0x22246f7: mov    QWORD PTR [rsp+0x28],rdi
    0x22246fc: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224701: lea    rdi,[rbx+0xc8]
    0x2224708: mov    QWORD PTR [rsp+0x20],rdi
    0x222470d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224712: lea    rdi,[rbx+0xd8]
    0x2224719: mov    QWORD PTR [rsp+0x18],rdi
    0x222471e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224723: lea    rbp,[rbx+0xe8]
    0x222472a: mov    rdi,rbp
    0x222472d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224732: mov    QWORD PTR [rsp+0x10],rbp
    0x2224737: lea    rbp,[rbx+0xf8]
    0x222473e: mov    rdi,rbp
    0x2224741: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224746: lea    r12,[rbx+0x108]
    0x222474d: mov    rdi,r12
    0x2224750: mov    QWORD PTR [rsp+0x8],rbp
    0x2224755: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222475a: lea    r13,[rbx+0x118]
    0x2224761: mov    rdi,r13
    0x2224764: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224769: lea    rbp,[rbx+0x128]
    0x2224770: mov    rdi,rbp
    0x2224773: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224778: lea    r14,[rbx+0x138]
    0x222477f: mov    rdi,r14
    0x2224782: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224787: lea    rdi,[rbx+0x148]
    0x222478e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2224793: lea    rdi,[rbx+0x15a]
    0x222479a: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x222479f: lea    rdi,[rbx+0x15c]
    0x22247a6: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22247ab: lea    rdi,[rbx+0x178]
    0x22247b2: call   1fb72e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::DefinitionReferenceCollection()@plt>
    0x22247b7: lea    rdi,[rbx+0x198]
    0x22247be: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x22247c3: lea    rdi,[rbx+0x1b0]
    0x22247ca: call   1f81330 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x22247cf: lea    rdi,[rbx+0x1c8]
    0x22247d6: call   1e31610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::DefinitionReferenceCollection()@plt>
    0x22247db: lea    rdi,[rbx+0x1e0]
    0x22247e2: call   1f7c440 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::DefinitionReferenceCollection()@plt>
    0x22247e7: lea    rdi,[rbx+0x1f8]
    0x22247ee: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x22247f3: lea    rdi,[rbx+0x230]
    0x22247fa: call   1f03830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::DefinitionReferenceCollection()@plt>
    0x22247ff: lea    rdi,[rbx+0x248]
    0x2224806: call   1f03830 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::DefinitionReferenceCollection()@plt>
    0x222480b: lea    rdi,[rbx+0x260]
    0x2224812: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x2224817: lea    rdi,[rbx+0x278]
    0x222481e: call   1f3dfd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection()@plt>
    0x2224823: lea    rdi,[rbx+0x298]
    0x222482a: call   1eff0a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::DefinitionReferenceCollection()@plt>
    0x222482f: lea    rdi,[rbx+0x2b0]
    0x2224836: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x222483b: lea    rdi,[rbx+0x2c8]
    0x2224842: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2224847: lea    rdi,[rbx+0x2e0]
    0x222484e: call   1f8cec0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2224853: lea    rdi,[rbx+0x2f8]
    0x222485a: call   1ed7580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::DefinitionReferenceCollection()@plt>
    0x222485f: add    rbx,0x310
    0x2224866: mov    rdi,rbx
    0x2224869: add    rsp,0x68
    0x222486d: pop    rbx
    0x222486e: pop    r12
    0x2224870: pop    r13
    0x2224872: pop    r14
    0x2224874: pop    r15
    0x2224876: pop    rbp
    0x2224877: jmp    1e4b530 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::DefinitionReferenceCollection()@plt>
    0x222487c: mov    r15,rax
    0x222487f: mov    rdi,r14
    0x2224882: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224887: jmp    222488c
    0x2224889: mov    r15,rax
    0x222488c: mov    rdi,rbp
    0x222488f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224894: jmp    2224899
    0x2224896: mov    r15,rax
    0x2224899: mov    rdi,r13
    0x222489c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248a1: jmp    22248a6
    0x22248a3: mov    r15,rax
    0x22248a6: mov    rdi,r12
    0x22248a9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248ae: jmp    22248b3
    0x22248b0: mov    r15,rax
    0x22248b3: mov    rdi,QWORD PTR [rsp+0x8]
    0x22248b8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248bd: mov    rdi,QWORD PTR [rsp+0x10]
    0x22248c2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248c7: mov    rdi,QWORD PTR [rsp+0x18]
    0x22248cc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248d1: mov    rdi,QWORD PTR [rsp+0x20]
    0x22248d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248db: mov    rdi,QWORD PTR [rsp+0x28]
    0x22248e0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248e5: mov    rdi,QWORD PTR [rsp+0x30]
    0x22248ea: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248ef: mov    rdi,QWORD PTR [rsp+0x38]
    0x22248f4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22248f9: mov    rdi,QWORD PTR [rsp+0x40]
    0x22248fe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2224903: mov    rdi,QWORD PTR [rsp+0x48]
    0x2224908: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222490d: mov    rdi,QWORD PTR [rsp+0x50]
    0x2224912: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2224917: mov    rdi,QWORD PTR [rsp+0x58]
    0x222491c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2224921: mov    rdi,QWORD PTR [rsp+0x60]
    0x2224926: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222492b: mov    rdi,rbx
    0x222492e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2224933: mov    rdi,r15
    0x2224936: call   1f76d40 <_Unwind_Resume@plt>
    0x222493b: mov    r15,rax
    0x222493e: jmp    22248bd
    0x2224943: mov    r15,rax
    0x2224946: jmp    22248c7
    0x222494b: mov    r15,rax
    0x222494e: jmp    22248d1
    0x2224950: mov    r15,rax
    0x2224953: jmp    22248db
    0x2224955: mov    r15,rax
    0x2224958: jmp    22248e5
    0x222495a: mov    r15,rax
    0x222495d: jmp    22248ef
    0x222495f: mov    r15,rax
    0x2224962: jmp    22248f9
    0x2224964: mov    r15,rax
    0x2224967: jmp    2224903
    0x2224969: mov    r15,rax
    0x222496c: jmp    222490d
    0x222496e: mov    r15,rax
    0x2224971: jmp    2224917
    0x2224973: mov    r15,rax
    0x2224976: jmp    2224921
    0x2224978: mov    r15,rax
    0x222497b: jmp    222492b
    */
    ::xp2::unimplemented(0x2224640);
}

// XP2 pending 0x2278f70
// XP2 pending 0x2279110
void Building::Destruct() {
    /* XP2 assembly
    0x2278f70: push   rbx
    0x2278f71: mov    rbx,rdi
    0x2278f74: mov    rax,QWORD PTR [rip+0x18a2ae5]        # 3b1ba60 <vtable for GameCore::Definition::Building+0xf7f38>
    0x2278f7b: add    rax,0x10
    0x2278f7f: mov    QWORD PTR [rbx],rax
    0x2278f82: lea    rdi,[rbx+0x310]
    0x2278f89: call   1edcd30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldPerEra>::~DefinitionReferenceCollection()@plt>
    0x2278f8e: lea    rdi,[rbx+0x2f8]
    0x2278f95: call   1e405a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldDistrictCopy>::~DefinitionReferenceCollection()@plt>
    0x2278f9a: lea    rdi,[rbx+0x2e0]
    0x2278fa1: call   1ecfaf0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x2278fa6: lea    rdi,[rbx+0x2c8]
    0x2278fad: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2278fb2: lea    rdi,[rbx+0x2b0]
    0x2278fb9: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2278fbe: lea    rdi,[rbx+0x298]
    0x2278fc5: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2278fca: lea    rdi,[rbx+0x278]
    0x2278fd1: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x2278fd6: lea    rdi,[rbx+0x260]
    0x2278fdd: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x2278fe2: lea    rdi,[rbx+0x248]
    0x2278fe9: call   1e3c2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::~DefinitionReferenceCollection()@plt>
    0x2278fee: lea    rdi,[rbx+0x230]
    0x2278ff5: call   1e3c2a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BuildingReplace>::~DefinitionReferenceCollection()@plt>
    0x2278ffa: lea    rdi,[rbx+0x1f8]
    0x2279001: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2279006: lea    rdi,[rbx+0x1e0]
    0x227900d: call   1e448c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveBuilding>::~DefinitionReferenceCollection()@plt>
    0x2279012: lea    rdi,[rbx+0x1c8]
    0x2279019: call   1e47240 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatWork>::~DefinitionReferenceCollection()@plt>
    0x227901e: lea    rdi,[rbx+0x1b0]
    0x2279025: call   1f5fca0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x227902a: lea    rdi,[rbx+0x198]
    0x2279031: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2279036: lea    rdi,[rbx+0x178]
    0x227903d: call   1f00f30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building_CitizenYieldChange>::~DefinitionReferenceCollection()@plt>
    0x2279042: lea    rdi,[rbx+0x148]
    0x2279049: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227904e: lea    rdi,[rbx+0x138]
    0x2279055: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227905a: lea    rdi,[rbx+0x128]
    0x2279061: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279066: lea    rdi,[rbx+0x118]
    0x227906d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279072: lea    rdi,[rbx+0x108]
    0x2279079: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227907e: lea    rdi,[rbx+0xf8]
    0x2279085: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227908a: lea    rdi,[rbx+0xe8]
    0x2279091: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279096: lea    rdi,[rbx+0xd8]
    0x227909d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790a2: lea    rdi,[rbx+0xc8]
    0x22790a9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790ae: lea    rdi,[rbx+0xb8]
    0x22790b5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790ba: lea    rdi,[rbx+0xa8]
    0x22790c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790c6: lea    rdi,[rbx+0x98]
    0x22790cd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790d2: lea    rdi,[rbx+0x88]
    0x22790d9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790de: lea    rdi,[rbx+0x78]
    0x22790e2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22790e7: lea    rdi,[rbx+0x70]
    0x22790eb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22790f0: lea    rdi,[rbx+0x68]
    0x22790f4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22790f9: lea    rdi,[rbx+0x60]
    0x22790fd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279102: mov    rdi,rbx
    0x2279105: pop    rbx
    0x2279106: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279110: push   rbx
    0x2279111: mov    rbx,rdi
    0x2279114: call   1f98610 <GameCore::Definition::Building::~Building()@plt>
    0x2279119: mov    rdi,rbx
    0x227911c: pop    rbx
    0x227911d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278f70);
}

// XP2 pending 0x231afa0
void Building::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231afa0: push   r14
    0x231afa2: push   rbx
    0x231afa3: push   rax
    0x231afa4: mov    r14,rsi
    0x231afa7: mov    rbx,rdi
    0x231afaa: call   1ea7cd0 <GameCore::Definition::Building::GetTypeName() const@plt>
    0x231afaf: mov    rdi,rbx
    0x231afb2: mov    rsi,r14
    0x231afb5: mov    rdx,rax
    0x231afb8: add    rsp,0x8
    0x231afbc: pop    rbx
    0x231afbd: pop    r14
    0x231afbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231afa0);
}

} // namespace GameCore::Definition
