#include "GameCore/Definition/policy.hpp"

namespace GameCore::Definition {

// XP2 pending 0x210c7d0
int32_t Policy::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210c7d0: mov    eax,DWORD PTR [rdi+0x10]
    0x210c7d3: ret
    */
    ::xp2::unimplemented(0x210c7d0);
}

// XP2 pending 0x2205320
void Policy::SetDescription(const char * description) {
    /* XP2 assembly
    0x2205320: push   r14
    0x2205322: push   rbx
    0x2205323: push   rax
    0x2205324: mov    rbx,rdi
    0x2205327: test   rsi,rsi
    0x220532a: je     2205356
    0x220532c: mov    r14,rsp
    0x220532f: mov    rdi,r14
    0x2205332: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205337: add    rbx,0x38
    0x220533b: mov    rdi,rbx
    0x220533e: mov    rsi,r14
    0x2205341: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205346: mov    rdi,rsp
    0x2205349: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220534e: add    rsp,0x8
    0x2205352: pop    rbx
    0x2205353: pop    r14
    0x2205355: ret
    0x2205356: add    rbx,0x38
    0x220535a: mov    rdi,rbx
    0x220535d: add    rsp,0x8
    0x2205361: pop    rbx
    0x2205362: pop    r14
    0x2205364: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205369: mov    rbx,rax
    0x220536c: mov    rdi,rsp
    0x220536f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205374: mov    rdi,rbx
    0x2205377: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2205320);
}

// XP2 pending 0x2205380
void Policy::SetGovernmentSlotType(const char * governmentSlotType) {
    /* XP2 assembly
    0x2205380: add    rdi,0x20
    0x2205384: test   rsi,rsi
    0x2205387: je     220538e
    0x2205389: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220538e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2205380);
}

// XP2 pending 0x22053a0
void Policy::SetName(const char * name) {
    /* XP2 assembly
    0x22053a0: add    rdi,0x28
    0x22053a4: test   rsi,rsi
    0x22053a7: je     22053ae
    0x22053a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22053ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22053a0);
}

// XP2 pending 0x22053c0
void Policy::SetPolicyType(const char * policyType) {
    /* XP2 assembly
    0x22053c0: push   r14
    0x22053c2: push   rbx
    0x22053c3: push   rax
    0x22053c4: mov    rbx,rsi
    0x22053c7: mov    r14,rdi
    0x22053ca: lea    rdi,[r14+0x30]
    0x22053ce: test   rbx,rbx
    0x22053d1: je     22053e5
    0x22053d3: mov    rsi,rbx
    0x22053d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22053db: mov    rdi,rbx
    0x22053de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22053e3: jmp    22053ec
    0x22053e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22053ea: xor    eax,eax
    0x22053ec: mov    DWORD PTR [r14+0x18],eax
    0x22053f0: add    rsp,0x8
    0x22053f4: pop    rbx
    0x22053f5: pop    r14
    0x22053f7: ret
    */
    ::xp2::unimplemented(0x22053c0);
}

// XP2 pending 0x2205400
void Policy::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x2205400: push   r14
    0x2205402: push   rbx
    0x2205403: push   rax
    0x2205404: mov    rbx,rdi
    0x2205407: test   rsi,rsi
    0x220540a: je     2205436
    0x220540c: mov    r14,rsp
    0x220540f: mov    rdi,r14
    0x2205412: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205417: add    rbx,0x48
    0x220541b: mov    rdi,rbx
    0x220541e: mov    rsi,r14
    0x2205421: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205426: mov    rdi,rsp
    0x2205429: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220542e: add    rsp,0x8
    0x2205432: pop    rbx
    0x2205433: pop    r14
    0x2205435: ret
    0x2205436: add    rbx,0x48
    0x220543a: mov    rdi,rbx
    0x220543d: add    rsp,0x8
    0x2205441: pop    rbx
    0x2205442: pop    r14
    0x2205444: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2205449: mov    rbx,rax
    0x220544c: mov    rdi,rsp
    0x220544f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2205454: mov    rdi,rbx
    0x2205457: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2205400);
}

// XP2 pending 0x2205460
void Policy::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2205460: push   r14
    0x2205462: push   rbx
    0x2205463: push   rax
    0x2205464: mov    rbx,rdi
    0x2205467: test   rsi,rsi
    0x220546a: je     2205496
    0x220546c: mov    r14,rsp
    0x220546f: mov    rdi,r14
    0x2205472: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2205477: add    rbx,0x58
    0x220547b: mov    rdi,rbx
    0x220547e: mov    rsi,r14
    0x2205481: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2205486: mov    rdi,rsp
    0x2205489: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220548e: add    rsp,0x8
    0x2205492: pop    rbx
    0x2205493: pop    r14
    0x2205495: ret
    0x2205496: add    rbx,0x58
    0x220549a: mov    rdi,rbx
    0x220549d: add    rsp,0x8
    0x22054a1: pop    rbx
    0x22054a2: pop    r14
    0x22054a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22054a9: mov    rbx,rax
    0x22054ac: mov    rdi,rsp
    0x22054af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22054b4: mov    rdi,rbx
    0x22054b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2205460);
}

// XP2 pending 0x2241660
void Policy::Construct() {
    /* XP2 assembly
    0x2241660: push   rbp
    0x2241661: push   r15
    0x2241663: push   r14
    0x2241665: push   r13
    0x2241667: push   r12
    0x2241669: push   rbx
    0x224166a: push   rax
    0x224166b: mov    rbx,rdi
    0x224166e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2241673: mov    rax,QWORD PTR [rip+0x18d84b6]        # 3b19b30 <vtable for GameCore::Definition::Policy+0xf3488>
    0x224167a: add    rax,0x10
    0x224167e: mov    QWORD PTR [rbx],rax
    0x2241681: lea    r14,[rbx+0x20]
    0x2241685: mov    rdi,r14
    0x2241688: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224168d: lea    r15,[rbx+0x28]
    0x2241691: mov    rdi,r15
    0x2241694: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2241699: lea    r12,[rbx+0x30]
    0x224169d: mov    rdi,r12
    0x22416a0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22416a5: lea    rbp,[rbx+0x38]
    0x22416a9: mov    rdi,rbp
    0x22416ac: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22416b1: lea    r13,[rbx+0x48]
    0x22416b5: mov    rdi,r13
    0x22416b8: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22416bd: lea    rdi,[rbx+0x58]
    0x22416c1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22416c6: lea    rdi,[rbx+0x69]
    0x22416ca: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22416cf: add    rbx,0x70
    0x22416d3: mov    rdi,rbx
    0x22416d6: add    rsp,0x8
    0x22416da: pop    rbx
    0x22416db: pop    r12
    0x22416dd: pop    r13
    0x22416df: pop    r14
    0x22416e1: pop    r15
    0x22416e3: pop    rbp
    0x22416e4: jmp    1f8bed0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::DefinitionReferenceCollection()@plt>
    0x22416e9: mov    QWORD PTR [rsp],rax
    0x22416ed: mov    rdi,r13
    0x22416f0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22416f5: jmp    22416fb
    0x22416f7: mov    QWORD PTR [rsp],rax
    0x22416fb: mov    rdi,rbp
    0x22416fe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2241703: jmp    2241709
    0x2241705: mov    QWORD PTR [rsp],rax
    0x2241709: mov    rdi,r12
    0x224170c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2241711: jmp    2241717
    0x2241713: mov    QWORD PTR [rsp],rax
    0x2241717: mov    rdi,r15
    0x224171a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224171f: jmp    2241725
    0x2241721: mov    QWORD PTR [rsp],rax
    0x2241725: mov    rdi,r14
    0x2241728: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x224172d: mov    rdi,rbx
    0x2241730: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2241735: mov    rdi,QWORD PTR [rsp]
    0x2241739: call   1f76d40 <_Unwind_Resume@plt>
    0x224173e: mov    QWORD PTR [rsp],rax
    0x2241742: jmp    224172d
    */
    ::xp2::unimplemented(0x2241660);
}

// XP2 pending 0x2241750
void Policy::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2241750: mov    DWORD PTR [rdi+0x10],esi
    0x2241753: ret
    */
    ::xp2::unimplemented(0x2241750);
}

// XP2 pending 0x2241760
void Policy::SetIsExplicitUnlock(bool explicitUnlock) {
    /* XP2 assembly
    0x2241760: mov    al,BYTE PTR [rdi+0x68]
    0x2241763: and    al,0xfe
    0x2241765: or     al,sil
    0x2241768: mov    BYTE PTR [rdi+0x68],al
    0x224176b: ret
    */
    ::xp2::unimplemented(0x2241760);
}

// XP2 pending 0x2241770
void Policy::SetIsRequiresGovernmentUnlock(const ::xp2::Type<"GameCore::Optional<bool>"> & requiresGovernmentUnlock) {
    /* XP2 assembly
    0x2241770: add    rdi,0x69
    0x2241774: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    ::xp2::unimplemented(0x2241770);
}

// XP2 pending 0x227e890
// XP2 pending 0x227e8f0
void Policy::Destruct() {
    /* XP2 assembly
    0x227e890: push   rbx
    0x227e891: mov    rbx,rdi
    0x227e894: mov    rax,QWORD PTR [rip+0x189b295]        # 3b19b30 <vtable for GameCore::Definition::Policy+0xf3488>
    0x227e89b: add    rax,0x10
    0x227e89f: mov    QWORD PTR [rbx],rax
    0x227e8a2: lea    rdi,[rbx+0x70]
    0x227e8a6: call   1f5c340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::~DefinitionReferenceCollection()@plt>
    0x227e8ab: lea    rdi,[rbx+0x58]
    0x227e8af: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e8b4: lea    rdi,[rbx+0x48]
    0x227e8b8: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e8bd: lea    rdi,[rbx+0x38]
    0x227e8c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227e8c6: lea    rdi,[rbx+0x30]
    0x227e8ca: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e8cf: lea    rdi,[rbx+0x28]
    0x227e8d3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e8d8: lea    rdi,[rbx+0x20]
    0x227e8dc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e8e1: mov    rdi,rbx
    0x227e8e4: pop    rbx
    0x227e8e5: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e8f0: push   rbx
    0x227e8f1: mov    rbx,rdi
    0x227e8f4: call   1f99ad0 <GameCore::Definition::Policy::~Policy()@plt>
    0x227e8f9: mov    rdi,rbx
    0x227e8fc: pop    rbx
    0x227e8fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227e890);
}

// XP2 pending 0x229aa20
void Policy::SetPolicyModifiers(GameCore::Definition::PolicyModifierReferenceCollection && policyModifiers) {
    /* XP2 assembly
    0x229aa20: add    rdi,0x70
    0x229aa24: jmp    1f0f040 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::PolicyModifier>&&)@plt>
    */
    ::xp2::unimplemented(0x229aa20);
}

// XP2 pending 0x229aae0
void Policy::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x229aae0: mov    QWORD PTR [rdi+0x88],rsi
    0x229aae7: ret
    */
    ::xp2::unimplemented(0x229aae0);
}

// XP2 pending 0x229ab10
void Policy::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x229ab10: mov    QWORD PTR [rdi+0x90],rsi
    0x229ab17: ret
    */
    ::xp2::unimplemented(0x229ab10);
}

// XP2 pending 0x229ab40
void Policy::SetSlotReference(const GameCore::Definition::GovernmentSlot * slotReference) {
    /* XP2 assembly
    0x229ab40: mov    QWORD PTR [rdi+0x98],rsi
    0x229ab47: ret
    */
    ::xp2::unimplemented(0x229ab40);
}

// XP2 pending 0x22ef820
void Policy::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ef820: mov    DWORD PTR [rdi+0x14],esi
    0x22ef823: ret
    */
    ::xp2::unimplemented(0x22ef820);
}

// XP2 pending 0x231d450
void Policy::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d450: push   r14
    0x231d452: push   rbx
    0x231d453: push   rax
    0x231d454: mov    r14,rsi
    0x231d457: mov    rbx,rdi
    0x231d45a: call   1e18500 <GameCore::Definition::Policy::GetTypeName() const@plt>
    0x231d45f: mov    rdi,rbx
    0x231d462: mov    rsi,r14
    0x231d465: mov    rdx,rax
    0x231d468: add    rsp,0x8
    0x231d46c: pop    rbx
    0x231d46d: pop    r14
    0x231d46f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d450);
}

// XP2 pending 0x2849c90
const char * Policy::GetGovernmentSlotType() const {
    /* XP2 assembly
    0x2849c90: add    rdi,0x20
    0x2849c94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2849c90);
}

// XP2 pending 0x295ba60
const char * Policy::GetName() const {
    /* XP2 assembly
    0x295ba60: add    rdi,0x28
    0x295ba64: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x295ba60);
}

} // namespace GameCore::Definition
