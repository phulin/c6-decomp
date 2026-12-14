#include "xp2/GameCore/Definition/Boost.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eb5a0
void Boost::SetBoostClass(const char * boostClass) {
    /* XP2 assembly
    0x21eb5a0: add    rdi,0x28
    0x21eb5a4: test   rsi,rsi
    0x21eb5a7: je     21eb5ae
    0x21eb5a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eb5ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21eb5a0);
}

// XP2 pending 0x21eb5c0
void Boost::SetBoostingCivicType(const char * boostingCivicType) {
    /* XP2 assembly
    0x21eb5c0: push   r14
    0x21eb5c2: push   rbx
    0x21eb5c3: push   rax
    0x21eb5c4: mov    rbx,rdi
    0x21eb5c7: test   rsi,rsi
    0x21eb5ca: je     21eb5f6
    0x21eb5cc: mov    r14,rsp
    0x21eb5cf: mov    rdi,r14
    0x21eb5d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb5d7: add    rbx,0x40
    0x21eb5db: mov    rdi,rbx
    0x21eb5de: mov    rsi,r14
    0x21eb5e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb5e6: mov    rdi,rsp
    0x21eb5e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb5ee: add    rsp,0x8
    0x21eb5f2: pop    rbx
    0x21eb5f3: pop    r14
    0x21eb5f5: ret
    0x21eb5f6: add    rbx,0x40
    0x21eb5fa: mov    rdi,rbx
    0x21eb5fd: add    rsp,0x8
    0x21eb601: pop    rbx
    0x21eb602: pop    r14
    0x21eb604: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb609: mov    rbx,rax
    0x21eb60c: mov    rdi,rsp
    0x21eb60f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb614: mov    rdi,rbx
    0x21eb617: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb5c0);
}

// XP2 pending 0x21eb620
void Boost::SetBoostingTechType(const char * boostingTechType) {
    /* XP2 assembly
    0x21eb620: push   r14
    0x21eb622: push   rbx
    0x21eb623: push   rax
    0x21eb624: mov    rbx,rdi
    0x21eb627: test   rsi,rsi
    0x21eb62a: je     21eb656
    0x21eb62c: mov    r14,rsp
    0x21eb62f: mov    rdi,r14
    0x21eb632: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb637: add    rbx,0x50
    0x21eb63b: mov    rdi,rbx
    0x21eb63e: mov    rsi,r14
    0x21eb641: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb646: mov    rdi,rsp
    0x21eb649: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb64e: add    rsp,0x8
    0x21eb652: pop    rbx
    0x21eb653: pop    r14
    0x21eb655: ret
    0x21eb656: add    rbx,0x50
    0x21eb65a: mov    rdi,rbx
    0x21eb65d: add    rsp,0x8
    0x21eb661: pop    rbx
    0x21eb662: pop    r14
    0x21eb664: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb669: mov    rbx,rax
    0x21eb66c: mov    rdi,rsp
    0x21eb66f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb674: mov    rdi,rbx
    0x21eb677: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb620);
}

// XP2 pending 0x21eb680
void Boost::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21eb680: push   r14
    0x21eb682: push   rbx
    0x21eb683: push   rax
    0x21eb684: mov    rbx,rdi
    0x21eb687: test   rsi,rsi
    0x21eb68a: je     21eb6b6
    0x21eb68c: mov    r14,rsp
    0x21eb68f: mov    rdi,r14
    0x21eb692: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb697: add    rbx,0x60
    0x21eb69b: mov    rdi,rbx
    0x21eb69e: mov    rsi,r14
    0x21eb6a1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb6a6: mov    rdi,rsp
    0x21eb6a9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb6ae: add    rsp,0x8
    0x21eb6b2: pop    rbx
    0x21eb6b3: pop    r14
    0x21eb6b5: ret
    0x21eb6b6: add    rbx,0x60
    0x21eb6ba: mov    rdi,rbx
    0x21eb6bd: add    rsp,0x8
    0x21eb6c1: pop    rbx
    0x21eb6c2: pop    r14
    0x21eb6c4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb6c9: mov    rbx,rax
    0x21eb6cc: mov    rdi,rsp
    0x21eb6cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb6d4: mov    rdi,rbx
    0x21eb6d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb680);
}

// XP2 pending 0x21eb6e0
void Boost::SetCivicType(const char * civicType) {
    /* XP2 assembly
    0x21eb6e0: push   r14
    0x21eb6e2: push   rbx
    0x21eb6e3: push   rax
    0x21eb6e4: mov    rbx,rdi
    0x21eb6e7: test   rsi,rsi
    0x21eb6ea: je     21eb716
    0x21eb6ec: mov    r14,rsp
    0x21eb6ef: mov    rdi,r14
    0x21eb6f2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb6f7: add    rbx,0x70
    0x21eb6fb: mov    rdi,rbx
    0x21eb6fe: mov    rsi,r14
    0x21eb701: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb706: mov    rdi,rsp
    0x21eb709: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb70e: add    rsp,0x8
    0x21eb712: pop    rbx
    0x21eb713: pop    r14
    0x21eb715: ret
    0x21eb716: add    rbx,0x70
    0x21eb71a: mov    rdi,rbx
    0x21eb71d: add    rsp,0x8
    0x21eb721: pop    rbx
    0x21eb722: pop    r14
    0x21eb724: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb729: mov    rbx,rax
    0x21eb72c: mov    rdi,rsp
    0x21eb72f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb734: mov    rdi,rbx
    0x21eb737: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb6e0);
}

// XP2 pending 0x21eb740
void Boost::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21eb740: push   r14
    0x21eb742: push   rbx
    0x21eb743: push   rax
    0x21eb744: mov    rbx,rdi
    0x21eb747: test   rsi,rsi
    0x21eb74a: je     21eb776
    0x21eb74c: mov    r14,rsp
    0x21eb74f: mov    rdi,r14
    0x21eb752: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb757: sub    rbx,0xffffffffffffff80
    0x21eb75b: mov    rdi,rbx
    0x21eb75e: mov    rsi,r14
    0x21eb761: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb766: mov    rdi,rsp
    0x21eb769: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb76e: add    rsp,0x8
    0x21eb772: pop    rbx
    0x21eb773: pop    r14
    0x21eb775: ret
    0x21eb776: sub    rbx,0xffffffffffffff80
    0x21eb77a: mov    rdi,rbx
    0x21eb77d: add    rsp,0x8
    0x21eb781: pop    rbx
    0x21eb782: pop    r14
    0x21eb784: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb789: mov    rbx,rax
    0x21eb78c: mov    rdi,rsp
    0x21eb78f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb794: mov    rdi,rbx
    0x21eb797: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb740);
}

// XP2 pending 0x21eb7a0
void Boost::SetGovernmentSlotType(const char * governmentSlotType) {
    /* XP2 assembly
    0x21eb7a0: push   r14
    0x21eb7a2: push   rbx
    0x21eb7a3: push   rax
    0x21eb7a4: mov    rbx,rdi
    0x21eb7a7: test   rsi,rsi
    0x21eb7aa: je     21eb7d9
    0x21eb7ac: mov    r14,rsp
    0x21eb7af: mov    rdi,r14
    0x21eb7b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb7b7: add    rbx,0x90
    0x21eb7be: mov    rdi,rbx
    0x21eb7c1: mov    rsi,r14
    0x21eb7c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb7c9: mov    rdi,rsp
    0x21eb7cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb7d1: add    rsp,0x8
    0x21eb7d5: pop    rbx
    0x21eb7d6: pop    r14
    0x21eb7d8: ret
    0x21eb7d9: add    rbx,0x90
    0x21eb7e0: mov    rdi,rbx
    0x21eb7e3: add    rsp,0x8
    0x21eb7e7: pop    rbx
    0x21eb7e8: pop    r14
    0x21eb7ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb7ef: mov    rbx,rax
    0x21eb7f2: mov    rdi,rsp
    0x21eb7f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb7fa: mov    rdi,rbx
    0x21eb7fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb7a0);
}

// XP2 pending 0x21eb810
void Boost::SetGovernmentTierType(const char * governmentTierType) {
    /* XP2 assembly
    0x21eb810: push   r14
    0x21eb812: push   rbx
    0x21eb813: push   rax
    0x21eb814: mov    rbx,rdi
    0x21eb817: test   rsi,rsi
    0x21eb81a: je     21eb849
    0x21eb81c: mov    r14,rsp
    0x21eb81f: mov    rdi,r14
    0x21eb822: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb827: add    rbx,0xa0
    0x21eb82e: mov    rdi,rbx
    0x21eb831: mov    rsi,r14
    0x21eb834: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb839: mov    rdi,rsp
    0x21eb83c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb841: add    rsp,0x8
    0x21eb845: pop    rbx
    0x21eb846: pop    r14
    0x21eb848: ret
    0x21eb849: add    rbx,0xa0
    0x21eb850: mov    rdi,rbx
    0x21eb853: add    rsp,0x8
    0x21eb857: pop    rbx
    0x21eb858: pop    r14
    0x21eb85a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb85f: mov    rbx,rax
    0x21eb862: mov    rdi,rsp
    0x21eb865: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb86a: mov    rdi,rbx
    0x21eb86d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb810);
}

// XP2 pending 0x21eb880
void Boost::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x21eb880: push   r14
    0x21eb882: push   rbx
    0x21eb883: push   rax
    0x21eb884: mov    rbx,rdi
    0x21eb887: test   rsi,rsi
    0x21eb88a: je     21eb8b9
    0x21eb88c: mov    r14,rsp
    0x21eb88f: mov    rdi,r14
    0x21eb892: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb897: add    rbx,0xb0
    0x21eb89e: mov    rdi,rbx
    0x21eb8a1: mov    rsi,r14
    0x21eb8a4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb8a9: mov    rdi,rsp
    0x21eb8ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb8b1: add    rsp,0x8
    0x21eb8b5: pop    rbx
    0x21eb8b6: pop    r14
    0x21eb8b8: ret
    0x21eb8b9: add    rbx,0xb0
    0x21eb8c0: mov    rdi,rbx
    0x21eb8c3: add    rsp,0x8
    0x21eb8c7: pop    rbx
    0x21eb8c8: pop    r14
    0x21eb8ca: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb8cf: mov    rbx,rax
    0x21eb8d2: mov    rdi,rsp
    0x21eb8d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb8da: mov    rdi,rbx
    0x21eb8dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb880);
}

// XP2 pending 0x21eb8f0
void Boost::SetRequirementSetId(const char * requirementSetId) {
    /* XP2 assembly
    0x21eb8f0: push   r14
    0x21eb8f2: push   rbx
    0x21eb8f3: push   rax
    0x21eb8f4: mov    rbx,rdi
    0x21eb8f7: test   rsi,rsi
    0x21eb8fa: je     21eb929
    0x21eb8fc: mov    r14,rsp
    0x21eb8ff: mov    rdi,r14
    0x21eb902: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb907: add    rbx,0xc0
    0x21eb90e: mov    rdi,rbx
    0x21eb911: mov    rsi,r14
    0x21eb914: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb919: mov    rdi,rsp
    0x21eb91c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb921: add    rsp,0x8
    0x21eb925: pop    rbx
    0x21eb926: pop    r14
    0x21eb928: ret
    0x21eb929: add    rbx,0xc0
    0x21eb930: mov    rdi,rbx
    0x21eb933: add    rsp,0x8
    0x21eb937: pop    rbx
    0x21eb938: pop    r14
    0x21eb93a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb93f: mov    rbx,rax
    0x21eb942: mov    rdi,rsp
    0x21eb945: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb94a: mov    rdi,rbx
    0x21eb94d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb8f0);
}

// XP2 pending 0x21eb960
void Boost::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x21eb960: push   r14
    0x21eb962: push   rbx
    0x21eb963: push   rax
    0x21eb964: mov    rbx,rdi
    0x21eb967: test   rsi,rsi
    0x21eb96a: je     21eb999
    0x21eb96c: mov    r14,rsp
    0x21eb96f: mov    rdi,r14
    0x21eb972: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb977: add    rbx,0xd0
    0x21eb97e: mov    rdi,rbx
    0x21eb981: mov    rsi,r14
    0x21eb984: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb989: mov    rdi,rsp
    0x21eb98c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb991: add    rsp,0x8
    0x21eb995: pop    rbx
    0x21eb996: pop    r14
    0x21eb998: ret
    0x21eb999: add    rbx,0xd0
    0x21eb9a0: mov    rdi,rbx
    0x21eb9a3: add    rsp,0x8
    0x21eb9a7: pop    rbx
    0x21eb9a8: pop    r14
    0x21eb9aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb9af: mov    rbx,rax
    0x21eb9b2: mov    rdi,rsp
    0x21eb9b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb9ba: mov    rdi,rbx
    0x21eb9bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb960);
}

// XP2 pending 0x21eb9d0
void Boost::SetTechnologyType(const char * technologyType) {
    /* XP2 assembly
    0x21eb9d0: push   r14
    0x21eb9d2: push   rbx
    0x21eb9d3: push   rax
    0x21eb9d4: mov    rbx,rdi
    0x21eb9d7: test   rsi,rsi
    0x21eb9da: je     21eba09
    0x21eb9dc: mov    r14,rsp
    0x21eb9df: mov    rdi,r14
    0x21eb9e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb9e7: add    rbx,0xe0
    0x21eb9ee: mov    rdi,rbx
    0x21eb9f1: mov    rsi,r14
    0x21eb9f4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb9f9: mov    rdi,rsp
    0x21eb9fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eba01: add    rsp,0x8
    0x21eba05: pop    rbx
    0x21eba06: pop    r14
    0x21eba08: ret
    0x21eba09: add    rbx,0xe0
    0x21eba10: mov    rdi,rbx
    0x21eba13: add    rsp,0x8
    0x21eba17: pop    rbx
    0x21eba18: pop    r14
    0x21eba1a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eba1f: mov    rbx,rax
    0x21eba22: mov    rdi,rsp
    0x21eba25: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eba2a: mov    rdi,rbx
    0x21eba2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eb9d0);
}

// XP2 pending 0x21eba40
void Boost::SetTriggerDescription(const char * triggerDescription) {
    /* XP2 assembly
    0x21eba40: add    rdi,0x30
    0x21eba44: test   rsi,rsi
    0x21eba47: je     21eba4e
    0x21eba49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eba4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21eba40);
}

// XP2 pending 0x21eba60
void Boost::SetTriggerLongDescription(const char * triggerLongDescription) {
    /* XP2 assembly
    0x21eba60: add    rdi,0x38
    0x21eba64: test   rsi,rsi
    0x21eba67: je     21eba6e
    0x21eba69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eba6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21eba60);
}

// XP2 pending 0x21eba80
void Boost::SetUnit1Type(const char * unit1Type) {
    /* XP2 assembly
    0x21eba80: push   r14
    0x21eba82: push   rbx
    0x21eba83: push   rax
    0x21eba84: mov    rbx,rdi
    0x21eba87: test   rsi,rsi
    0x21eba8a: je     21ebab9
    0x21eba8c: mov    r14,rsp
    0x21eba8f: mov    rdi,r14
    0x21eba92: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eba97: add    rbx,0xf0
    0x21eba9e: mov    rdi,rbx
    0x21ebaa1: mov    rsi,r14
    0x21ebaa4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ebaa9: mov    rdi,rsp
    0x21ebaac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ebab1: add    rsp,0x8
    0x21ebab5: pop    rbx
    0x21ebab6: pop    r14
    0x21ebab8: ret
    0x21ebab9: add    rbx,0xf0
    0x21ebac0: mov    rdi,rbx
    0x21ebac3: add    rsp,0x8
    0x21ebac7: pop    rbx
    0x21ebac8: pop    r14
    0x21ebaca: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ebacf: mov    rbx,rax
    0x21ebad2: mov    rdi,rsp
    0x21ebad5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ebada: mov    rdi,rbx
    0x21ebadd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eba80);
}

// XP2 pending 0x21ebaf0
void Boost::SetUnit2Type(const char * unit2Type) {
    /* XP2 assembly
    0x21ebaf0: push   r14
    0x21ebaf2: push   rbx
    0x21ebaf3: push   rax
    0x21ebaf4: mov    rbx,rdi
    0x21ebaf7: test   rsi,rsi
    0x21ebafa: je     21ebb29
    0x21ebafc: mov    r14,rsp
    0x21ebaff: mov    rdi,r14
    0x21ebb02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ebb07: add    rbx,0x100
    0x21ebb0e: mov    rdi,rbx
    0x21ebb11: mov    rsi,r14
    0x21ebb14: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ebb19: mov    rdi,rsp
    0x21ebb1c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ebb21: add    rsp,0x8
    0x21ebb25: pop    rbx
    0x21ebb26: pop    r14
    0x21ebb28: ret
    0x21ebb29: add    rbx,0x100
    0x21ebb30: mov    rdi,rbx
    0x21ebb33: add    rsp,0x8
    0x21ebb37: pop    rbx
    0x21ebb38: pop    r14
    0x21ebb3a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ebb3f: mov    rbx,rax
    0x21ebb42: mov    rdi,rsp
    0x21ebb45: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ebb4a: mov    rdi,rbx
    0x21ebb4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ebaf0);
}

// XP2 pending 0x2223520
Boost::Boost() {
    /* XP2 assembly
    0x2223520: push   rbp
    0x2223521: push   r15
    0x2223523: push   r14
    0x2223525: push   r13
    0x2223527: push   r12
    0x2223529: push   rbx
    0x222352a: sub    rsp,0x58
    0x222352e: mov    r12,rdi
    0x2223531: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2223536: mov    rax,QWORD PTR [rip+0x18f3613]        # 3b16b50 <vtable for GameCore::Definition::Boost+0xf30e8>
    0x222353d: add    rax,0x10
    0x2223541: mov    QWORD PTR [r12],rax
    0x2223545: lea    r14,[r12+0x28]
    0x222354a: mov    rdi,r14
    0x222354d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2223552: lea    r15,[r12+0x30]
    0x2223557: mov    rdi,r15
    0x222355a: mov    QWORD PTR [rsp+0x50],r14
    0x222355f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2223564: lea    r13,[r12+0x38]
    0x2223569: mov    rdi,r13
    0x222356c: mov    QWORD PTR [rsp+0x48],r15
    0x2223571: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2223576: lea    rbp,[r12+0x40]
    0x222357b: mov    rdi,rbp
    0x222357e: mov    QWORD PTR [rsp+0x40],r13
    0x2223583: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2223588: lea    rbx,[r12+0x50]
    0x222358d: mov    rdi,rbx
    0x2223590: mov    QWORD PTR [rsp+0x38],rbp
    0x2223595: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222359a: lea    rdi,[r12+0x60]
    0x222359f: mov    QWORD PTR [rsp+0x28],rdi
    0x22235a4: mov    QWORD PTR [rsp+0x30],rbx
    0x22235a9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22235ae: lea    rbp,[r12+0x70]
    0x22235b3: mov    rdi,rbp
    0x22235b6: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22235bb: mov    rbx,r12
    0x22235be: sub    rbx,0xffffffffffffff80
    0x22235c2: mov    rdi,rbx
    0x22235c5: mov    QWORD PTR [rsp+0x20],rbp
    0x22235ca: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22235cf: lea    rdi,[r12+0x90]
    0x22235d7: mov    QWORD PTR [rsp+0x10],rdi
    0x22235dc: mov    QWORD PTR [rsp+0x18],rbx
    0x22235e1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22235e6: lea    rdi,[r12+0xa0]
    0x22235ee: mov    QWORD PTR [rsp+0x8],rdi
    0x22235f3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22235f8: lea    rbx,[r12+0xb0]
    0x2223600: mov    rdi,rbx
    0x2223603: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2223608: mov    QWORD PTR [rsp],rbx
    0x222360c: lea    rbx,[r12+0xc0]
    0x2223614: mov    rdi,rbx
    0x2223617: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222361c: lea    r13,[r12+0xd0]
    0x2223624: mov    rdi,r13
    0x2223627: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222362c: lea    rbp,[r12+0xe0]
    0x2223634: mov    rdi,rbp
    0x2223637: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222363c: lea    r14,[r12+0xf0]
    0x2223644: mov    rdi,r14
    0x2223647: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222364c: lea    rdi,[r12+0x100]
    0x2223654: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2223659: add    rsp,0x58
    0x222365d: pop    rbx
    0x222365e: pop    r12
    0x2223660: pop    r13
    0x2223662: pop    r14
    0x2223664: pop    r15
    0x2223666: pop    rbp
    0x2223667: ret
    0x2223668: mov    r15,rax
    0x222366b: mov    rdi,r14
    0x222366e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2223673: jmp    2223678
    0x2223675: mov    r15,rax
    0x2223678: mov    rdi,rbp
    0x222367b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2223680: jmp    2223685
    0x2223682: mov    r15,rax
    0x2223685: mov    rdi,r13
    0x2223688: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222368d: jmp    2223692
    0x222368f: mov    r15,rax
    0x2223692: mov    rdi,rbx
    0x2223695: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222369a: jmp    222369f
    0x222369c: mov    r15,rax
    0x222369f: mov    rdi,QWORD PTR [rsp]
    0x22236a3: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236a8: mov    rdi,QWORD PTR [rsp+0x8]
    0x22236ad: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236b2: mov    rdi,QWORD PTR [rsp+0x10]
    0x22236b7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236bc: mov    rdi,QWORD PTR [rsp+0x18]
    0x22236c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236c6: mov    rdi,QWORD PTR [rsp+0x20]
    0x22236cb: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236d0: mov    rdi,QWORD PTR [rsp+0x28]
    0x22236d5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236da: mov    rdi,QWORD PTR [rsp+0x30]
    0x22236df: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236e4: mov    rdi,QWORD PTR [rsp+0x38]
    0x22236e9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236ee: mov    rdi,QWORD PTR [rsp+0x40]
    0x22236f3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22236f8: mov    rdi,QWORD PTR [rsp+0x48]
    0x22236fd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2223702: mov    rdi,QWORD PTR [rsp+0x50]
    0x2223707: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222370c: mov    rdi,r12
    0x222370f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2223714: mov    rdi,r15
    0x2223717: call   1f76d40 <_Unwind_Resume@plt>
    0x222371c: mov    r15,rax
    0x222371f: jmp    22236a8
    0x2223721: mov    r15,rax
    0x2223724: jmp    22236b2
    0x2223726: mov    r15,rax
    0x2223729: jmp    22236bc
    0x222372b: mov    r15,rax
    0x222372e: jmp    22236c6
    0x2223730: mov    r15,rax
    0x2223733: jmp    22236d0
    0x2223735: mov    r15,rax
    0x2223738: jmp    22236da
    0x222373a: mov    r15,rax
    0x222373d: jmp    22236e4
    0x222373f: mov    r15,rax
    0x2223742: jmp    22236ee
    0x2223744: mov    r15,rax
    0x2223747: jmp    22236f8
    0x2223749: mov    r15,rax
    0x222374c: jmp    2223702
    0x222374e: mov    r15,rax
    0x2223751: jmp    222370c
    */
    xp2::unimplemented(0x2223520);
}

// XP2 pending 0x2223760
void Boost::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2223760: mov    DWORD PTR [rdi+0x10],esi
    0x2223763: ret
    */
    xp2::unimplemented(0x2223760);
}

// XP2 pending 0x2223770
void Boost::SetBoost(int32_t boost) {
    /* XP2 assembly
    0x2223770: mov    DWORD PTR [rdi+0x18],esi
    0x2223773: ret
    */
    xp2::unimplemented(0x2223770);
}

// XP2 pending 0x2223780
void Boost::SetBoostID(int32_t boostID) {
    /* XP2 assembly
    0x2223780: mov    DWORD PTR [rdi+0x1c],esi
    0x2223783: ret
    */
    xp2::unimplemented(0x2223780);
}

// XP2 pending 0x2223790
void Boost::SetNumItems(int32_t numItems) {
    /* XP2 assembly
    0x2223790: mov    DWORD PTR [rdi+0x20],esi
    0x2223793: ret
    */
    xp2::unimplemented(0x2223790);
}

// XP2 pending 0x22237a0
void Boost::SetIsRequiresResource(bool requiresResource) {
    /* XP2 assembly
    0x22237a0: mov    al,BYTE PTR [rdi+0x110]
    0x22237a6: and    al,0xfe
    0x22237a8: or     al,sil
    0x22237ab: mov    BYTE PTR [rdi+0x110],al
    0x22237b1: ret
    */
    xp2::unimplemented(0x22237a0);
}

// XP2 pending 0x22237c0
void Boost::SetTriggerId(int32_t triggerId) {
    /* XP2 assembly
    0x22237c0: mov    DWORD PTR [rdi+0x24],esi
    0x22237c3: ret
    */
    xp2::unimplemented(0x22237c0);
}

// XP2 pending 0x2278cd0
// XP2 pending 0x2278da0
Boost::~Boost() {
    /* XP2 assembly
    0x2278cd0: push   rbx
    0x2278cd1: mov    rbx,rdi
    0x2278cd4: mov    rax,QWORD PTR [rip+0x189de75]        # 3b16b50 <vtable for GameCore::Definition::Boost+0xf30e8>
    0x2278cdb: add    rax,0x10
    0x2278cdf: mov    QWORD PTR [rbx],rax
    0x2278ce2: lea    rdi,[rbx+0x100]
    0x2278ce9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278cee: lea    rdi,[rbx+0xf0]
    0x2278cf5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278cfa: lea    rdi,[rbx+0xe0]
    0x2278d01: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d06: lea    rdi,[rbx+0xd0]
    0x2278d0d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d12: lea    rdi,[rbx+0xc0]
    0x2278d19: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d1e: lea    rdi,[rbx+0xb0]
    0x2278d25: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d2a: lea    rdi,[rbx+0xa0]
    0x2278d31: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d36: lea    rdi,[rbx+0x90]
    0x2278d3d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d42: mov    rdi,rbx
    0x2278d45: sub    rdi,0xffffffffffffff80
    0x2278d49: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d4e: lea    rdi,[rbx+0x70]
    0x2278d52: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d57: lea    rdi,[rbx+0x60]
    0x2278d5b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d60: lea    rdi,[rbx+0x50]
    0x2278d64: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d69: lea    rdi,[rbx+0x40]
    0x2278d6d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d72: lea    rdi,[rbx+0x38]
    0x2278d76: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278d7b: lea    rdi,[rbx+0x30]
    0x2278d7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278d84: lea    rdi,[rbx+0x28]
    0x2278d88: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278d8d: mov    rdi,rbx
    0x2278d90: pop    rbx
    0x2278d91: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278da0: push   rbx
    0x2278da1: mov    rbx,rdi
    0x2278da4: call   1f5dea0 <GameCore::Definition::Boost::~Boost()@plt>
    0x2278da9: mov    rdi,rbx
    0x2278dac: pop    rbx
    0x2278dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2278cd0);
}

// XP2 pending 0x2284260
int32_t Boost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284260: mov    eax,DWORD PTR [rdi+0x10]
    0x2284263: ret
    */
    xp2::unimplemented(0x2284260);
}

// XP2 pending 0x2284280
void Boost::SetBoostingCivicReference(const GameCore::Definition::Civic * boostingCivicReference) {
    /* XP2 assembly
    0x2284280: mov    QWORD PTR [rdi+0x118],rsi
    0x2284287: ret
    */
    xp2::unimplemented(0x2284280);
}

// XP2 pending 0x22842b0
void Boost::SetBoostingTechReference(const GameCore::Definition::Technology * boostingTechReference) {
    /* XP2 assembly
    0x22842b0: mov    QWORD PTR [rdi+0x120],rsi
    0x22842b7: ret
    */
    xp2::unimplemented(0x22842b0);
}

// XP2 pending 0x2284340
void Boost::SetBoostReference(const GameCore::Definition::BoostName * boostReference) {
    /* XP2 assembly
    0x2284340: mov    QWORD PTR [rdi+0x128],rsi
    0x2284347: ret
    */
    xp2::unimplemented(0x2284340);
}

// XP2 pending 0x2284370
void Boost::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2284370: mov    QWORD PTR [rdi+0x130],rsi
    0x2284377: ret
    */
    xp2::unimplemented(0x2284370);
}

// XP2 pending 0x22843a0
void Boost::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x22843a0: mov    QWORD PTR [rdi+0x138],rsi
    0x22843a7: ret
    */
    xp2::unimplemented(0x22843a0);
}

// XP2 pending 0x22843d0
void Boost::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x22843d0: mov    QWORD PTR [rdi+0x140],rsi
    0x22843d7: ret
    */
    xp2::unimplemented(0x22843d0);
}

// XP2 pending 0x2284460
void Boost::SetGovernmentTierReference(const GameCore::Definition::GovernmentTier * governmentTierReference) {
    /* XP2 assembly
    0x2284460: mov    QWORD PTR [rdi+0x148],rsi
    0x2284467: ret
    */
    xp2::unimplemented(0x2284460);
}

// XP2 pending 0x2284490
void Boost::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2284490: mov    QWORD PTR [rdi+0x150],rsi
    0x2284497: ret
    */
    xp2::unimplemented(0x2284490);
}

// XP2 pending 0x22844c0
void Boost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x22844c0: mov    QWORD PTR [rdi+0x158],rsi
    0x22844c7: ret
    */
    xp2::unimplemented(0x22844c0);
}

// XP2 pending 0x22844f0
void Boost::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x22844f0: mov    QWORD PTR [rdi+0x160],rsi
    0x22844f7: ret
    */
    xp2::unimplemented(0x22844f0);
}

// XP2 pending 0x2284520
void Boost::SetUnit1Reference(const GameCore::Definition::Unit * unit1Reference) {
    /* XP2 assembly
    0x2284520: mov    QWORD PTR [rdi+0x168],rsi
    0x2284527: ret
    */
    xp2::unimplemented(0x2284520);
}

// XP2 pending 0x2284550
void Boost::SetUnit2Reference(const GameCore::Definition::Unit * unit2Reference) {
    /* XP2 assembly
    0x2284550: mov    QWORD PTR [rdi+0x170],rsi
    0x2284557: ret
    */
    xp2::unimplemented(0x2284550);
}

// XP2 pending 0x22afba0
void Boost::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22afba0: mov    DWORD PTR [rdi+0x14],esi
    0x22afba3: ret
    */
    xp2::unimplemented(0x22afba0);
}

// XP2 pending 0x231af20
void Boost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231af20: ret
    */
    xp2::unimplemented(0x231af20);
}

// XP2 pending 0x2849c60
const char * Boost::GetGovernmentSlotType() const {
    /* XP2 assembly
    0x2849c60: push   rbx
    0x2849c61: mov    rbx,rdi
    0x2849c64: add    rbx,0x90
    0x2849c6b: mov    rdi,rbx
    0x2849c6e: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2849c73: test   al,al
    0x2849c75: je     2849c88
    0x2849c77: mov    rdi,rbx
    0x2849c7a: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2849c7f: mov    rdi,rax
    0x2849c82: pop    rbx
    0x2849c83: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2849c88: xor    eax,eax
    0x2849c8a: pop    rbx
    0x2849c8b: ret
    */
    xp2::unimplemented(0x2849c60);
}

} // namespace xp2::GameCore::Definition
