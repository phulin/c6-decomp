#include "xp2/GameCore/Definition/Improvement_ValidFeature.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22008d0
void Improvement_ValidFeature::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x22008d0: add    rdi,0x18
    0x22008d4: test   rsi,rsi
    0x22008d7: je     22008de
    0x22008d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22008de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22008d0);
}

// XP2 pending 0x22008f0
void Improvement_ValidFeature::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x22008f0: add    rdi,0x20
    0x22008f4: test   rsi,rsi
    0x22008f7: je     22008fe
    0x22008f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22008fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22008f0);
}

// XP2 pending 0x2200910
void Improvement_ValidFeature::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x2200910: push   r14
    0x2200912: push   rbx
    0x2200913: push   rax
    0x2200914: mov    rbx,rdi
    0x2200917: test   rsi,rsi
    0x220091a: je     2200946
    0x220091c: mov    r14,rsp
    0x220091f: mov    rdi,r14
    0x2200922: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2200927: add    rbx,0x28
    0x220092b: mov    rdi,rbx
    0x220092e: mov    rsi,r14
    0x2200931: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2200936: mov    rdi,rsp
    0x2200939: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220093e: add    rsp,0x8
    0x2200942: pop    rbx
    0x2200943: pop    r14
    0x2200945: ret
    0x2200946: add    rbx,0x28
    0x220094a: mov    rdi,rbx
    0x220094d: add    rsp,0x8
    0x2200951: pop    rbx
    0x2200952: pop    r14
    0x2200954: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2200959: mov    rbx,rax
    0x220095c: mov    rdi,rsp
    0x220095f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2200964: mov    rdi,rbx
    0x2200967: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2200910);
}

// XP2 pending 0x2200970
void Improvement_ValidFeature::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2200970: push   r14
    0x2200972: push   rbx
    0x2200973: push   rax
    0x2200974: mov    rbx,rdi
    0x2200977: test   rsi,rsi
    0x220097a: je     22009a6
    0x220097c: mov    r14,rsp
    0x220097f: mov    rdi,r14
    0x2200982: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2200987: add    rbx,0x38
    0x220098b: mov    rdi,rbx
    0x220098e: mov    rsi,r14
    0x2200991: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2200996: mov    rdi,rsp
    0x2200999: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220099e: add    rsp,0x8
    0x22009a2: pop    rbx
    0x22009a3: pop    r14
    0x22009a5: ret
    0x22009a6: add    rbx,0x38
    0x22009aa: mov    rdi,rbx
    0x22009ad: add    rsp,0x8
    0x22009b1: pop    rbx
    0x22009b2: pop    r14
    0x22009b4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22009b9: mov    rbx,rax
    0x22009bc: mov    rdi,rsp
    0x22009bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22009c4: mov    rdi,rbx
    0x22009c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2200970);
}

// XP2 pending 0x223cae0
Improvement_ValidFeature::Improvement_ValidFeature() {
    /* XP2 assembly
    0x223cae0: push   r15
    0x223cae2: push   r14
    0x223cae4: push   r13
    0x223cae6: push   r12
    0x223cae8: push   rbx
    0x223cae9: mov    rbx,rdi
    0x223caec: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223caf1: mov    rax,QWORD PTR [rip+0x18dc560]        # 3b19058 <vtable for GameCore::Definition::Improvement_ValidFeature+0xf3430>
    0x223caf8: add    rax,0x10
    0x223cafc: mov    QWORD PTR [rbx],rax
    0x223caff: lea    r14,[rbx+0x18]
    0x223cb03: mov    rdi,r14
    0x223cb06: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223cb0b: lea    r15,[rbx+0x20]
    0x223cb0f: mov    rdi,r15
    0x223cb12: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223cb17: lea    r13,[rbx+0x28]
    0x223cb1b: mov    rdi,r13
    0x223cb1e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223cb23: lea    rdi,[rbx+0x38]
    0x223cb27: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223cb2c: pop    rbx
    0x223cb2d: pop    r12
    0x223cb2f: pop    r13
    0x223cb31: pop    r14
    0x223cb33: pop    r15
    0x223cb35: ret
    0x223cb36: mov    r12,rax
    0x223cb39: mov    rdi,r13
    0x223cb3c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223cb41: jmp    223cb46
    0x223cb43: mov    r12,rax
    0x223cb46: mov    rdi,r15
    0x223cb49: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223cb4e: jmp    223cb53
    0x223cb50: mov    r12,rax
    0x223cb53: mov    rdi,r14
    0x223cb56: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223cb5b: jmp    223cb60
    0x223cb5d: mov    r12,rax
    0x223cb60: mov    rdi,rbx
    0x223cb63: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223cb68: mov    rdi,r12
    0x223cb6b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223cae0);
}

// XP2 pending 0x223cb70
void Improvement_ValidFeature::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223cb70: mov    DWORD PTR [rdi+0x10],esi
    0x223cb73: ret
    */
    xp2::unimplemented(0x223cb70);
}

// XP2 pending 0x227d8c0
// XP2 pending 0x227d900
Improvement_ValidFeature::~Improvement_ValidFeature() {
    /* XP2 assembly
    0x227d8c0: push   rbx
    0x227d8c1: mov    rbx,rdi
    0x227d8c4: mov    rax,QWORD PTR [rip+0x189b78d]        # 3b19058 <vtable for GameCore::Definition::Improvement_ValidFeature+0xf3430>
    0x227d8cb: add    rax,0x10
    0x227d8cf: mov    QWORD PTR [rbx],rax
    0x227d8d2: lea    rdi,[rbx+0x38]
    0x227d8d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d8db: lea    rdi,[rbx+0x28]
    0x227d8df: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d8e4: lea    rdi,[rbx+0x20]
    0x227d8e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d8ed: lea    rdi,[rbx+0x18]
    0x227d8f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d8f6: mov    rdi,rbx
    0x227d8f9: pop    rbx
    0x227d8fa: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d900: push   rbx
    0x227d901: mov    rbx,rdi
    0x227d904: call   1e916a0 <GameCore::Definition::Improvement_ValidFeature::~Improvement_ValidFeature()@plt>
    0x227d909: mov    rdi,rbx
    0x227d90c: pop    rbx
    0x227d90d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227d8c0);
}

// XP2 pending 0x2298dc0
int32_t Improvement_ValidFeature::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2298dc0: mov    eax,DWORD PTR [rdi+0x10]
    0x2298dc3: ret
    */
    xp2::unimplemented(0x2298dc0);
}

// XP2 pending 0x2298de0
void Improvement_ValidFeature::SetFeatureReference(const GameCore::Definition::Feature * featureReference) {
    /* XP2 assembly
    0x2298de0: mov    QWORD PTR [rdi+0x48],rsi
    0x2298de4: ret
    */
    xp2::unimplemented(0x2298de0);
}

// XP2 pending 0x2298e10
void Improvement_ValidFeature::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2298e10: mov    QWORD PTR [rdi+0x50],rsi
    0x2298e14: ret
    */
    xp2::unimplemented(0x2298e10);
}

// XP2 pending 0x2298e40
void Improvement_ValidFeature::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2298e40: mov    QWORD PTR [rdi+0x58],rsi
    0x2298e44: ret
    */
    xp2::unimplemented(0x2298e40);
}

// XP2 pending 0x22e02f0
void Improvement_ValidFeature::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e02f0: mov    DWORD PTR [rdi+0x14],esi
    0x22e02f3: ret
    */
    xp2::unimplemented(0x22e02f0);
}

// XP2 pending 0x231cb60
void Improvement_ValidFeature::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cb60: ret
    */
    xp2::unimplemented(0x231cb60);
}

} // namespace xp2::GameCore::Definition
