#include "GameCore/Definition/great_person_individual.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fc5d0
void GreatPersonIndividual::SetActionEffectTextOverride(const char * actionEffectTextOverride) {
    /* XP2 assembly
    0x21fc5d0: push   r15
    0x21fc5d2: push   r14
    0x21fc5d4: push   rbx
    0x21fc5d5: sub    rsp,0x10
    0x21fc5d9: mov    rbx,rsi
    0x21fc5dc: mov    r14,rdi
    0x21fc5df: test   rbx,rbx
    0x21fc5e2: je     21fc617
    0x21fc5e4: lea    r15,[rsp+0x8]
    0x21fc5e9: mov    rdi,r15
    0x21fc5ec: mov    rsi,rbx
    0x21fc5ef: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc5f4: lea    rdi,[r14+0x98]
    0x21fc5fb: mov    rsi,r15
    0x21fc5fe: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc603: lea    rdi,[rsp+0x8]
    0x21fc608: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc60d: mov    rdi,rbx
    0x21fc610: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc615: jmp    21fc625
    0x21fc617: lea    rdi,[r14+0x98]
    0x21fc61e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc623: xor    eax,eax
    0x21fc625: mov    DWORD PTR [r14+0x20],eax
    0x21fc629: add    rsp,0x10
    0x21fc62d: pop    rbx
    0x21fc62e: pop    r14
    0x21fc630: pop    r15
    0x21fc632: ret
    0x21fc633: mov    rbx,rax
    0x21fc636: lea    rdi,[rsp+0x8]
    0x21fc63b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc640: mov    rdi,rbx
    0x21fc643: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fc5d0);
}

// XP2 pending 0x21fc650
void GreatPersonIndividual::SetActionNameTextOverride(const char * actionNameTextOverride) {
    /* XP2 assembly
    0x21fc650: push   r15
    0x21fc652: push   r14
    0x21fc654: push   rbx
    0x21fc655: sub    rsp,0x10
    0x21fc659: mov    rbx,rsi
    0x21fc65c: mov    r14,rdi
    0x21fc65f: test   rbx,rbx
    0x21fc662: je     21fc697
    0x21fc664: lea    r15,[rsp+0x8]
    0x21fc669: mov    rdi,r15
    0x21fc66c: mov    rsi,rbx
    0x21fc66f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc674: lea    rdi,[r14+0xa8]
    0x21fc67b: mov    rsi,r15
    0x21fc67e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc683: lea    rdi,[rsp+0x8]
    0x21fc688: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc68d: mov    rdi,rbx
    0x21fc690: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc695: jmp    21fc6a5
    0x21fc697: lea    rdi,[r14+0xa8]
    0x21fc69e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc6a3: xor    eax,eax
    0x21fc6a5: mov    DWORD PTR [r14+0x24],eax
    0x21fc6a9: add    rsp,0x10
    0x21fc6ad: pop    rbx
    0x21fc6ae: pop    r14
    0x21fc6b0: pop    r15
    0x21fc6b2: ret
    0x21fc6b3: mov    rbx,rax
    0x21fc6b6: lea    rdi,[rsp+0x8]
    0x21fc6bb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc6c0: mov    rdi,rbx
    0x21fc6c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fc650);
}

// XP2 pending 0x21fc6d0
void GreatPersonIndividual::SetActionRequiresCityGreatWorkObjectType(const char * actionRequiresCityGreatWorkObjectType) {
    /* XP2 assembly
    0x21fc6d0: push   r15
    0x21fc6d2: push   r14
    0x21fc6d4: push   rbx
    0x21fc6d5: sub    rsp,0x10
    0x21fc6d9: mov    rbx,rsi
    0x21fc6dc: mov    r14,rdi
    0x21fc6df: test   rbx,rbx
    0x21fc6e2: je     21fc717
    0x21fc6e4: lea    r15,[rsp+0x8]
    0x21fc6e9: mov    rdi,r15
    0x21fc6ec: mov    rsi,rbx
    0x21fc6ef: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc6f4: lea    rdi,[r14+0xb8]
    0x21fc6fb: mov    rsi,r15
    0x21fc6fe: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc703: lea    rdi,[rsp+0x8]
    0x21fc708: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc70d: mov    rdi,rbx
    0x21fc710: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc715: jmp    21fc725
    0x21fc717: lea    rdi,[r14+0xb8]
    0x21fc71e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc723: xor    eax,eax
    0x21fc725: mov    DWORD PTR [r14+0x28],eax
    0x21fc729: add    rsp,0x10
    0x21fc72d: pop    rbx
    0x21fc72e: pop    r14
    0x21fc730: pop    r15
    0x21fc732: ret
    0x21fc733: mov    rbx,rax
    0x21fc736: lea    rdi,[rsp+0x8]
    0x21fc73b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc740: mov    rdi,rbx
    0x21fc743: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fc6d0);
}

// XP2 pending 0x21fc750
void GreatPersonIndividual::SetActionRequiresCompletedDistrictType(const char * actionRequiresCompletedDistrictType) {
    /* XP2 assembly
    0x21fc750: push   r15
    0x21fc752: push   r14
    0x21fc754: push   rbx
    0x21fc755: sub    rsp,0x10
    0x21fc759: mov    rbx,rsi
    0x21fc75c: mov    r14,rdi
    0x21fc75f: test   rbx,rbx
    0x21fc762: je     21fc797
    0x21fc764: lea    r15,[rsp+0x8]
    0x21fc769: mov    rdi,r15
    0x21fc76c: mov    rsi,rbx
    0x21fc76f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc774: lea    rdi,[r14+0xc8]
    0x21fc77b: mov    rsi,r15
    0x21fc77e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc783: lea    rdi,[rsp+0x8]
    0x21fc788: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc78d: mov    rdi,rbx
    0x21fc790: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc795: jmp    21fc7a5
    0x21fc797: lea    rdi,[r14+0xc8]
    0x21fc79e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc7a3: xor    eax,eax
    0x21fc7a5: mov    DWORD PTR [r14+0x2c],eax
    0x21fc7a9: add    rsp,0x10
    0x21fc7ad: pop    rbx
    0x21fc7ae: pop    r14
    0x21fc7b0: pop    r15
    0x21fc7b2: ret
    0x21fc7b3: mov    rbx,rax
    0x21fc7b6: lea    rdi,[rsp+0x8]
    0x21fc7bb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc7c0: mov    rdi,rbx
    0x21fc7c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fc750);
}

// XP2 pending 0x21fc7d0
void GreatPersonIndividual::SetActionRequiresMilitaryUnitDomain(const char * actionRequiresMilitaryUnitDomain) {
    /* XP2 assembly
    0x21fc7d0: push   r15
    0x21fc7d2: push   r14
    0x21fc7d4: push   rbx
    0x21fc7d5: sub    rsp,0x10
    0x21fc7d9: mov    rbx,rsi
    0x21fc7dc: mov    r14,rdi
    0x21fc7df: test   rbx,rbx
    0x21fc7e2: je     21fc817
    0x21fc7e4: lea    r15,[rsp+0x8]
    0x21fc7e9: mov    rdi,r15
    0x21fc7ec: mov    rsi,rbx
    0x21fc7ef: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc7f4: lea    rdi,[r14+0xd8]
    0x21fc7fb: mov    rsi,r15
    0x21fc7fe: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc803: lea    rdi,[rsp+0x8]
    0x21fc808: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc80d: mov    rdi,rbx
    0x21fc810: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc815: jmp    21fc825
    0x21fc817: lea    rdi,[r14+0xd8]
    0x21fc81e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc823: xor    eax,eax
    0x21fc825: mov    DWORD PTR [r14+0x30],eax
    0x21fc829: add    rsp,0x10
    0x21fc82d: pop    rbx
    0x21fc82e: pop    r14
    0x21fc830: pop    r15
    0x21fc832: ret
    0x21fc833: mov    rbx,rax
    0x21fc836: lea    rdi,[rsp+0x8]
    0x21fc83b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc840: mov    rdi,rbx
    0x21fc843: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fc7d0);
}

// XP2 pending 0x21fc850
void GreatPersonIndividual::SetActionRequiresMissingBuildingType(const char * actionRequiresMissingBuildingType) {
    /* XP2 assembly
    0x21fc850: push   r15
    0x21fc852: push   r14
    0x21fc854: push   rbx
    0x21fc855: sub    rsp,0x10
    0x21fc859: mov    rbx,rsi
    0x21fc85c: mov    r14,rdi
    0x21fc85f: test   rbx,rbx
    0x21fc862: je     21fc897
    0x21fc864: lea    r15,[rsp+0x8]
    0x21fc869: mov    rdi,r15
    0x21fc86c: mov    rsi,rbx
    0x21fc86f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc874: lea    rdi,[r14+0xe8]
    0x21fc87b: mov    rsi,r15
    0x21fc87e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc883: lea    rdi,[rsp+0x8]
    0x21fc888: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc88d: mov    rdi,rbx
    0x21fc890: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc895: jmp    21fc8a5
    0x21fc897: lea    rdi,[r14+0xe8]
    0x21fc89e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc8a3: xor    eax,eax
    0x21fc8a5: mov    DWORD PTR [r14+0x34],eax
    0x21fc8a9: add    rsp,0x10
    0x21fc8ad: pop    rbx
    0x21fc8ae: pop    r14
    0x21fc8b0: pop    r15
    0x21fc8b2: ret
    0x21fc8b3: mov    rbx,rax
    0x21fc8b6: lea    rdi,[rsp+0x8]
    0x21fc8bb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc8c0: mov    rdi,rbx
    0x21fc8c3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fc850);
}

// XP2 pending 0x21fc8d0
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagA(const char * actionRequiresNearbyUnitWithTagA) {
    /* XP2 assembly
    0x21fc8d0: push   r14
    0x21fc8d2: push   rbx
    0x21fc8d3: push   rax
    0x21fc8d4: mov    rbx,rdi
    0x21fc8d7: test   rsi,rsi
    0x21fc8da: je     21fc909
    0x21fc8dc: mov    r14,rsp
    0x21fc8df: mov    rdi,r14
    0x21fc8e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc8e7: add    rbx,0xf8
    0x21fc8ee: mov    rdi,rbx
    0x21fc8f1: mov    rsi,r14
    0x21fc8f4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc8f9: mov    rdi,rsp
    0x21fc8fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc901: add    rsp,0x8
    0x21fc905: pop    rbx
    0x21fc906: pop    r14
    0x21fc908: ret
    0x21fc909: add    rbx,0xf8
    0x21fc910: mov    rdi,rbx
    0x21fc913: add    rsp,0x8
    0x21fc917: pop    rbx
    0x21fc918: pop    r14
    0x21fc91a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc91f: mov    rbx,rax
    0x21fc922: mov    rdi,rsp
    0x21fc925: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc92a: mov    rdi,rbx
    0x21fc92d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fc8d0);
}

// XP2 pending 0x21fc940
void GreatPersonIndividual::SetActionRequiresNearbyUnitWithTagB(const char * actionRequiresNearbyUnitWithTagB) {
    /* XP2 assembly
    0x21fc940: push   r14
    0x21fc942: push   rbx
    0x21fc943: push   rax
    0x21fc944: mov    rbx,rdi
    0x21fc947: test   rsi,rsi
    0x21fc94a: je     21fc979
    0x21fc94c: mov    r14,rsp
    0x21fc94f: mov    rdi,r14
    0x21fc952: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc957: add    rbx,0x108
    0x21fc95e: mov    rdi,rbx
    0x21fc961: mov    rsi,r14
    0x21fc964: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc969: mov    rdi,rsp
    0x21fc96c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc971: add    rsp,0x8
    0x21fc975: pop    rbx
    0x21fc976: pop    r14
    0x21fc978: ret
    0x21fc979: add    rbx,0x108
    0x21fc980: mov    rdi,rbx
    0x21fc983: add    rsp,0x8
    0x21fc987: pop    rbx
    0x21fc988: pop    r14
    0x21fc98a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fc98f: mov    rbx,rax
    0x21fc992: mov    rdi,rsp
    0x21fc995: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc99a: mov    rdi,rbx
    0x21fc99d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fc940);
}

// XP2 pending 0x21fc9b0
void GreatPersonIndividual::SetActionRequiresOnOrAdjacentFeatureType(const char * actionRequiresOnOrAdjacentFeatureType) {
    /* XP2 assembly
    0x21fc9b0: push   r15
    0x21fc9b2: push   r14
    0x21fc9b4: push   rbx
    0x21fc9b5: sub    rsp,0x10
    0x21fc9b9: mov    rbx,rsi
    0x21fc9bc: mov    r14,rdi
    0x21fc9bf: test   rbx,rbx
    0x21fc9c2: je     21fc9f7
    0x21fc9c4: lea    r15,[rsp+0x8]
    0x21fc9c9: mov    rdi,r15
    0x21fc9cc: mov    rsi,rbx
    0x21fc9cf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fc9d4: lea    rdi,[r14+0x118]
    0x21fc9db: mov    rsi,r15
    0x21fc9de: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fc9e3: lea    rdi,[rsp+0x8]
    0x21fc9e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fc9ed: mov    rdi,rbx
    0x21fc9f0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fc9f5: jmp    21fca05
    0x21fc9f7: lea    rdi,[r14+0x118]
    0x21fc9fe: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fca03: xor    eax,eax
    0x21fca05: mov    DWORD PTR [r14+0x38],eax
    0x21fca09: add    rsp,0x10
    0x21fca0d: pop    rbx
    0x21fca0e: pop    r14
    0x21fca10: pop    r15
    0x21fca12: ret
    0x21fca13: mov    rbx,rax
    0x21fca16: lea    rdi,[rsp+0x8]
    0x21fca1b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fca20: mov    rdi,rbx
    0x21fca23: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fc9b0);
}

// XP2 pending 0x21fca30
void GreatPersonIndividual::SetActionRequiresUnitMilitaryFormation(const char * actionRequiresUnitMilitaryFormation) {
    /* XP2 assembly
    0x21fca30: push   r15
    0x21fca32: push   r14
    0x21fca34: push   rbx
    0x21fca35: sub    rsp,0x10
    0x21fca39: mov    rbx,rsi
    0x21fca3c: mov    r14,rdi
    0x21fca3f: test   rbx,rbx
    0x21fca42: je     21fca77
    0x21fca44: lea    r15,[rsp+0x8]
    0x21fca49: mov    rdi,r15
    0x21fca4c: mov    rsi,rbx
    0x21fca4f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fca54: lea    rdi,[r14+0x128]
    0x21fca5b: mov    rsi,r15
    0x21fca5e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fca63: lea    rdi,[rsp+0x8]
    0x21fca68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fca6d: mov    rdi,rbx
    0x21fca70: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fca75: jmp    21fca85
    0x21fca77: lea    rdi,[r14+0x128]
    0x21fca7e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fca83: xor    eax,eax
    0x21fca85: mov    DWORD PTR [r14+0x3c],eax
    0x21fca89: add    rsp,0x10
    0x21fca8d: pop    rbx
    0x21fca8e: pop    r14
    0x21fca90: pop    r15
    0x21fca92: ret
    0x21fca93: mov    rbx,rax
    0x21fca96: lea    rdi,[rsp+0x8]
    0x21fca9b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fcaa0: mov    rdi,rbx
    0x21fcaa3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fca30);
}

// XP2 pending 0x21fcab0
void GreatPersonIndividual::SetBirthEffectTextOverride(const char * birthEffectTextOverride) {
    /* XP2 assembly
    0x21fcab0: push   r15
    0x21fcab2: push   r14
    0x21fcab4: push   rbx
    0x21fcab5: sub    rsp,0x10
    0x21fcab9: mov    rbx,rsi
    0x21fcabc: mov    r14,rdi
    0x21fcabf: test   rbx,rbx
    0x21fcac2: je     21fcaf7
    0x21fcac4: lea    r15,[rsp+0x8]
    0x21fcac9: mov    rdi,r15
    0x21fcacc: mov    rsi,rbx
    0x21fcacf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fcad4: lea    rdi,[r14+0x138]
    0x21fcadb: mov    rsi,r15
    0x21fcade: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fcae3: lea    rdi,[rsp+0x8]
    0x21fcae8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fcaed: mov    rdi,rbx
    0x21fcaf0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fcaf5: jmp    21fcb05
    0x21fcaf7: lea    rdi,[r14+0x138]
    0x21fcafe: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fcb03: xor    eax,eax
    0x21fcb05: mov    DWORD PTR [r14+0x40],eax
    0x21fcb09: add    rsp,0x10
    0x21fcb0d: pop    rbx
    0x21fcb0e: pop    r14
    0x21fcb10: pop    r15
    0x21fcb12: ret
    0x21fcb13: mov    rbx,rax
    0x21fcb16: lea    rdi,[rsp+0x8]
    0x21fcb1b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fcb20: mov    rdi,rbx
    0x21fcb23: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fcab0);
}

// XP2 pending 0x21fcb30
void GreatPersonIndividual::SetBirthNameTextOverride(const char * birthNameTextOverride) {
    /* XP2 assembly
    0x21fcb30: push   r15
    0x21fcb32: push   r14
    0x21fcb34: push   rbx
    0x21fcb35: sub    rsp,0x10
    0x21fcb39: mov    rbx,rsi
    0x21fcb3c: mov    r14,rdi
    0x21fcb3f: test   rbx,rbx
    0x21fcb42: je     21fcb77
    0x21fcb44: lea    r15,[rsp+0x8]
    0x21fcb49: mov    rdi,r15
    0x21fcb4c: mov    rsi,rbx
    0x21fcb4f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fcb54: lea    rdi,[r14+0x148]
    0x21fcb5b: mov    rsi,r15
    0x21fcb5e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fcb63: lea    rdi,[rsp+0x8]
    0x21fcb68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fcb6d: mov    rdi,rbx
    0x21fcb70: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fcb75: jmp    21fcb85
    0x21fcb77: lea    rdi,[r14+0x148]
    0x21fcb7e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fcb83: xor    eax,eax
    0x21fcb85: mov    DWORD PTR [r14+0x44],eax
    0x21fcb89: add    rsp,0x10
    0x21fcb8d: pop    rbx
    0x21fcb8e: pop    r14
    0x21fcb90: pop    r15
    0x21fcb92: ret
    0x21fcb93: mov    rbx,rax
    0x21fcb96: lea    rdi,[rsp+0x8]
    0x21fcb9b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fcba0: mov    rdi,rbx
    0x21fcba3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fcb30);
}

// XP2 pending 0x21fcbb0
void GreatPersonIndividual::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x21fcbb0: add    rdi,0x70
    0x21fcbb4: test   rsi,rsi
    0x21fcbb7: je     21fcbbe
    0x21fcbb9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fcbbe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fcbb0);
}

// XP2 pending 0x21fcbd0
void GreatPersonIndividual::SetGender(const char * gender) {
    /* XP2 assembly
    0x21fcbd0: push   r14
    0x21fcbd2: push   rbx
    0x21fcbd3: push   rax
    0x21fcbd4: mov    rbx,rsi
    0x21fcbd7: mov    r14,rdi
    0x21fcbda: lea    rdi,[r14+0x78]
    0x21fcbde: test   rbx,rbx
    0x21fcbe1: je     21fcbf5
    0x21fcbe3: mov    rsi,rbx
    0x21fcbe6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fcbeb: mov    rdi,rbx
    0x21fcbee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fcbf3: jmp    21fcbfc
    0x21fcbf5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fcbfa: xor    eax,eax
    0x21fcbfc: mov    DWORD PTR [r14+0x18],eax
    0x21fcc00: add    rsp,0x8
    0x21fcc04: pop    rbx
    0x21fcc05: pop    r14
    0x21fcc07: ret
    */
    ::xp2::unimplemented(0x21fcbd0);
}

// XP2 pending 0x21fcc10
void GreatPersonIndividual::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x21fcc10: sub    rdi,0xffffffffffffff80
    0x21fcc14: test   rsi,rsi
    0x21fcc17: je     21fcc1e
    0x21fcc19: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fcc1e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fcc10);
}

// XP2 pending 0x21fcc30
void GreatPersonIndividual::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    /* XP2 assembly
    0x21fcc30: push   r14
    0x21fcc32: push   rbx
    0x21fcc33: push   rax
    0x21fcc34: mov    rbx,rsi
    0x21fcc37: mov    r14,rdi
    0x21fcc3a: lea    rdi,[r14+0x88]
    0x21fcc41: test   rbx,rbx
    0x21fcc44: je     21fcc58
    0x21fcc46: mov    rsi,rbx
    0x21fcc49: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fcc4e: mov    rdi,rbx
    0x21fcc51: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fcc56: jmp    21fcc5f
    0x21fcc58: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fcc5d: xor    eax,eax
    0x21fcc5f: mov    DWORD PTR [r14+0x1c],eax
    0x21fcc63: add    rsp,0x8
    0x21fcc67: pop    rbx
    0x21fcc68: pop    r14
    0x21fcc6a: ret
    */
    ::xp2::unimplemented(0x21fcc30);
}

// XP2 pending 0x21fcc70
void GreatPersonIndividual::SetName(const char * name) {
    /* XP2 assembly
    0x21fcc70: add    rdi,0x90
    0x21fcc77: test   rsi,rsi
    0x21fcc7a: je     21fcc81
    0x21fcc7c: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fcc81: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fcc70);
}

// XP2 pending 0x2237c20
void GreatPersonIndividual::Construct() {
    /* XP2 assembly
    0x2237c20: push   rbp
    0x2237c21: push   r15
    0x2237c23: push   r14
    0x2237c25: push   r13
    0x2237c27: push   r12
    0x2237c29: push   rbx
    0x2237c2a: sub    rsp,0x68
    0x2237c2e: mov    rbx,rdi
    0x2237c31: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2237c36: mov    rax,QWORD PTR [rip+0x18e4c33]        # 3b1c870 <vtable for GameCore::Definition::GreatPersonIndividual+0xf7208>
    0x2237c3d: add    rax,0x10
    0x2237c41: mov    QWORD PTR [rbx],rax
    0x2237c44: lea    rdi,[rbx+0x4c]
    0x2237c48: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c4d: lea    rdi,[rbx+0x54]
    0x2237c51: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c56: lea    rdi,[rbx+0x5c]
    0x2237c5a: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c5f: lea    rdi,[rbx+0x64]
    0x2237c63: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2237c68: lea    r14,[rbx+0x70]
    0x2237c6c: mov    rdi,r14
    0x2237c6f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237c74: lea    r15,[rbx+0x78]
    0x2237c78: mov    rdi,r15
    0x2237c7b: mov    QWORD PTR [rsp+0x60],r14
    0x2237c80: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237c85: mov    rbp,rbx
    0x2237c88: sub    rbp,0xffffffffffffff80
    0x2237c8c: mov    rdi,rbp
    0x2237c8f: mov    QWORD PTR [rsp+0x58],r15
    0x2237c94: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237c99: lea    r12,[rbx+0x88]
    0x2237ca0: mov    rdi,r12
    0x2237ca3: mov    QWORD PTR [rsp+0x50],rbp
    0x2237ca8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237cad: lea    r13,[rbx+0x90]
    0x2237cb4: mov    rdi,r13
    0x2237cb7: mov    QWORD PTR [rsp+0x48],r12
    0x2237cbc: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2237cc1: lea    rdi,[rbx+0x98]
    0x2237cc8: mov    QWORD PTR [rsp+0x38],rdi
    0x2237ccd: mov    QWORD PTR [rsp+0x40],r13
    0x2237cd2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237cd7: lea    rdi,[rbx+0xa8]
    0x2237cde: mov    QWORD PTR [rsp+0x30],rdi
    0x2237ce3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237ce8: lea    rdi,[rbx+0xb8]
    0x2237cef: mov    QWORD PTR [rsp+0x28],rdi
    0x2237cf4: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237cf9: lea    rdi,[rbx+0xc8]
    0x2237d00: mov    QWORD PTR [rsp+0x20],rdi
    0x2237d05: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d0a: lea    rdi,[rbx+0xd8]
    0x2237d11: mov    QWORD PTR [rsp+0x18],rdi
    0x2237d16: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d1b: lea    rdi,[rbx+0xe8]
    0x2237d22: mov    QWORD PTR [rsp+0x10],rdi
    0x2237d27: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d2c: lea    rdi,[rbx+0xf8]
    0x2237d33: mov    QWORD PTR [rsp+0x8],rdi
    0x2237d38: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d3d: lea    r13,[rbx+0x108]
    0x2237d44: mov    rdi,r13
    0x2237d47: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d4c: lea    r14,[rbx+0x118]
    0x2237d53: mov    rdi,r14
    0x2237d56: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d5b: lea    r12,[rbx+0x128]
    0x2237d62: mov    rdi,r12
    0x2237d65: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d6a: lea    r15,[rbx+0x138]
    0x2237d71: mov    rdi,r15
    0x2237d74: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d79: lea    rdi,[rbx+0x148]
    0x2237d80: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2237d85: add    rbx,0x190
    0x2237d8c: mov    rdi,rbx
    0x2237d8f: add    rsp,0x68
    0x2237d93: pop    rbx
    0x2237d94: pop    r12
    0x2237d96: pop    r13
    0x2237d98: pop    r14
    0x2237d9a: pop    r15
    0x2237d9c: pop    rbp
    0x2237d9d: jmp    1eae810 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::DefinitionReferenceCollection()@plt>
    0x2237da2: mov    rbp,rax
    0x2237da5: mov    rdi,r15
    0x2237da8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dad: jmp    2237db2
    0x2237daf: mov    rbp,rax
    0x2237db2: mov    rdi,r12
    0x2237db5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dba: jmp    2237dbf
    0x2237dbc: mov    rbp,rax
    0x2237dbf: mov    rdi,r14
    0x2237dc2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dc7: jmp    2237dcc
    0x2237dc9: mov    rbp,rax
    0x2237dcc: mov    rdi,r13
    0x2237dcf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237dd4: jmp    2237dd9
    0x2237dd6: mov    rbp,rax
    0x2237dd9: mov    rdi,QWORD PTR [rsp+0x8]
    0x2237dde: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237de3: mov    rdi,QWORD PTR [rsp+0x10]
    0x2237de8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237ded: mov    rdi,QWORD PTR [rsp+0x18]
    0x2237df2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237df7: mov    rdi,QWORD PTR [rsp+0x20]
    0x2237dfc: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e01: mov    rdi,QWORD PTR [rsp+0x28]
    0x2237e06: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e0b: mov    rdi,QWORD PTR [rsp+0x30]
    0x2237e10: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e15: mov    rdi,QWORD PTR [rsp+0x38]
    0x2237e1a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2237e1f: mov    rdi,QWORD PTR [rsp+0x40]
    0x2237e24: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e29: mov    rdi,QWORD PTR [rsp+0x48]
    0x2237e2e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e33: mov    rdi,QWORD PTR [rsp+0x50]
    0x2237e38: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e3d: mov    rdi,QWORD PTR [rsp+0x58]
    0x2237e42: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e47: mov    rdi,QWORD PTR [rsp+0x60]
    0x2237e4c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2237e51: mov    rdi,rbx
    0x2237e54: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2237e59: mov    rdi,rbp
    0x2237e5c: call   1f76d40 <_Unwind_Resume@plt>
    0x2237e61: mov    rbp,rax
    0x2237e64: jmp    2237de3
    0x2237e69: mov    rbp,rax
    0x2237e6c: jmp    2237ded
    0x2237e71: mov    rbp,rax
    0x2237e74: jmp    2237df7
    0x2237e76: mov    rbp,rax
    0x2237e79: jmp    2237e01
    0x2237e7b: mov    rbp,rax
    0x2237e7e: jmp    2237e0b
    0x2237e80: mov    rbp,rax
    0x2237e83: jmp    2237e15
    0x2237e85: mov    rbp,rax
    0x2237e88: jmp    2237e1f
    0x2237e8a: mov    rbp,rax
    0x2237e8d: jmp    2237e29
    0x2237e8f: mov    rbp,rax
    0x2237e92: jmp    2237e33
    0x2237e94: mov    rbp,rax
    0x2237e97: jmp    2237e3d
    0x2237e99: mov    rbp,rax
    0x2237e9c: jmp    2237e47
    0x2237e9e: mov    rbp,rax
    0x2237ea1: jmp    2237e51
    */
    ::xp2::unimplemented(0x2237c20);
}

// XP2 pending 0x227cc60
// XP2 pending 0x227cd50
void GreatPersonIndividual::Destruct() {
    /* XP2 assembly
    0x227cc60: push   rbx
    0x227cc61: mov    rbx,rdi
    0x227cc64: mov    rax,QWORD PTR [rip+0x189fc05]        # 3b1c870 <vtable for GameCore::Definition::GreatPersonIndividual+0xf7208>
    0x227cc6b: add    rax,0x10
    0x227cc6f: mov    QWORD PTR [rbx],rax
    0x227cc72: lea    rdi,[rbx+0x190]
    0x227cc79: call   1f9c480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::~DefinitionReferenceCollection()@plt>
    0x227cc7e: lea    rdi,[rbx+0x148]
    0x227cc85: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cc8a: lea    rdi,[rbx+0x138]
    0x227cc91: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cc96: lea    rdi,[rbx+0x128]
    0x227cc9d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cca2: lea    rdi,[rbx+0x118]
    0x227cca9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccae: lea    rdi,[rbx+0x108]
    0x227ccb5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccba: lea    rdi,[rbx+0xf8]
    0x227ccc1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccc6: lea    rdi,[rbx+0xe8]
    0x227cccd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccd2: lea    rdi,[rbx+0xd8]
    0x227ccd9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccde: lea    rdi,[rbx+0xc8]
    0x227cce5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccea: lea    rdi,[rbx+0xb8]
    0x227ccf1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ccf6: lea    rdi,[rbx+0xa8]
    0x227ccfd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cd02: lea    rdi,[rbx+0x98]
    0x227cd09: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227cd0e: lea    rdi,[rbx+0x90]
    0x227cd15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd1a: lea    rdi,[rbx+0x88]
    0x227cd21: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd26: mov    rdi,rbx
    0x227cd29: sub    rdi,0xffffffffffffff80
    0x227cd2d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd32: lea    rdi,[rbx+0x78]
    0x227cd36: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd3b: lea    rdi,[rbx+0x70]
    0x227cd3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cd44: mov    rdi,rbx
    0x227cd47: pop    rbx
    0x227cd48: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227cd50: push   rbx
    0x227cd51: mov    rbx,rdi
    0x227cd54: call   1e39320 <GameCore::Definition::GreatPersonIndividual::~GreatPersonIndividual()@plt>
    0x227cd59: mov    rdi,rbx
    0x227cd5c: pop    rbx
    0x227cd5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227cc60);
}

// XP2 pending 0x231c700
void GreatPersonIndividual::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c700: push   r14
    0x231c702: push   rbx
    0x231c703: push   rax
    0x231c704: mov    r14,rsi
    0x231c707: mov    rbx,rdi
    0x231c70a: call   1ecced0 <GameCore::Definition::GreatPersonIndividual::GetTypeName() const@plt>
    0x231c70f: mov    rdi,rbx
    0x231c712: mov    rsi,r14
    0x231c715: mov    rdx,rax
    0x231c718: add    rsp,0x8
    0x231c71c: pop    rbx
    0x231c71d: pop    r14
    0x231c71f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c700);
}

// XP2 pending 0x29074b0
const char * GreatPersonIndividual::GetGreatPersonClassType() const {
    /* XP2 assembly
    0x29074b0: sub    rdi,0xffffffffffffff80
    0x29074b4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x29074b0);
}

// XP2 pending 0x29d40b0
const char * GreatPersonIndividual::GetBirthNameTextOverride() const {
    /* XP2 assembly
    0x29d40b0: push   rbx
    0x29d40b1: mov    rbx,rdi
    0x29d40b4: add    rbx,0x148
    0x29d40bb: mov    rdi,rbx
    0x29d40be: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x29d40c3: test   al,al
    0x29d40c5: je     29d40d8
    0x29d40c7: mov    rdi,rbx
    0x29d40ca: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x29d40cf: mov    rdi,rax
    0x29d40d2: pop    rbx
    0x29d40d3: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29d40d8: xor    eax,eax
    0x29d40da: pop    rbx
    0x29d40db: ret
    */
    ::xp2::unimplemented(0x29d40b0);
}

// XP2 pending 0x29d40e0
const char * GreatPersonIndividual::GetBirthEffectTextOverride() const {
    /* XP2 assembly
    0x29d40e0: push   rbx
    0x29d40e1: mov    rbx,rdi
    0x29d40e4: add    rbx,0x138
    0x29d40eb: mov    rdi,rbx
    0x29d40ee: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x29d40f3: test   al,al
    0x29d40f5: je     29d4108
    0x29d40f7: mov    rdi,rbx
    0x29d40fa: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x29d40ff: mov    rdi,rax
    0x29d4102: pop    rbx
    0x29d4103: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x29d4108: xor    eax,eax
    0x29d410a: pop    rbx
    0x29d410b: ret
    */
    ::xp2::unimplemented(0x29d40e0);
}

} // namespace GameCore::Definition
