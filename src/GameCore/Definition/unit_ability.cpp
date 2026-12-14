#include "GameCore/Definition/unit_ability.hpp"

namespace GameCore::Definition {

// XP2 pending 0x20dfbb0
const GameCore::Definition::UnitAbilityModifierReferenceCollection & UnitAbility::GetUnitAbilityModifierCollection() const {
    /* XP2 assembly
    0x20dfbb0: lea    rax,[rdi+0x50]
    0x20dfbb4: ret
    */
    ::xp2::unimplemented(0x20dfbb0);
}

// XP2 pending 0x221c1a0
void UnitAbility::SetDescription(const char * description) {
    /* XP2 assembly
    0x221c1a0: push   r14
    0x221c1a2: push   rbx
    0x221c1a3: push   rax
    0x221c1a4: mov    rbx,rdi
    0x221c1a7: test   rsi,rsi
    0x221c1aa: je     221c1d6
    0x221c1ac: mov    r14,rsp
    0x221c1af: mov    rdi,r14
    0x221c1b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221c1b7: add    rbx,0x30
    0x221c1bb: mov    rdi,rbx
    0x221c1be: mov    rsi,r14
    0x221c1c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221c1c6: mov    rdi,rsp
    0x221c1c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c1ce: add    rsp,0x8
    0x221c1d2: pop    rbx
    0x221c1d3: pop    r14
    0x221c1d5: ret
    0x221c1d6: add    rbx,0x30
    0x221c1da: mov    rdi,rbx
    0x221c1dd: add    rsp,0x8
    0x221c1e1: pop    rbx
    0x221c1e2: pop    r14
    0x221c1e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221c1e9: mov    rbx,rax
    0x221c1ec: mov    rdi,rsp
    0x221c1ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c1f4: mov    rdi,rbx
    0x221c1f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221c1a0);
}

// XP2 pending 0x221c200
void UnitAbility::SetName(const char * name) {
    /* XP2 assembly
    0x221c200: push   r14
    0x221c202: push   rbx
    0x221c203: push   rax
    0x221c204: mov    rbx,rdi
    0x221c207: test   rsi,rsi
    0x221c20a: je     221c236
    0x221c20c: mov    r14,rsp
    0x221c20f: mov    rdi,r14
    0x221c212: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x221c217: add    rbx,0x40
    0x221c21b: mov    rdi,rbx
    0x221c21e: mov    rsi,r14
    0x221c221: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x221c226: mov    rdi,rsp
    0x221c229: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c22e: add    rsp,0x8
    0x221c232: pop    rbx
    0x221c233: pop    r14
    0x221c235: ret
    0x221c236: add    rbx,0x40
    0x221c23a: mov    rdi,rbx
    0x221c23d: add    rsp,0x8
    0x221c241: pop    rbx
    0x221c242: pop    r14
    0x221c244: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x221c249: mov    rbx,rax
    0x221c24c: mov    rdi,rsp
    0x221c24f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221c254: mov    rdi,rbx
    0x221c257: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x221c200);
}

// XP2 pending 0x221c260
void UnitAbility::SetUnitAbilityType(const char * unitAbilityType) {
    /* XP2 assembly
    0x221c260: push   r14
    0x221c262: push   rbx
    0x221c263: push   rax
    0x221c264: mov    rbx,rsi
    0x221c267: mov    r14,rdi
    0x221c26a: lea    rdi,[r14+0x20]
    0x221c26e: test   rbx,rbx
    0x221c271: je     221c285
    0x221c273: mov    rsi,rbx
    0x221c276: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c27b: mov    rdi,rbx
    0x221c27e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x221c283: jmp    221c28c
    0x221c285: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221c28a: xor    eax,eax
    0x221c28c: mov    DWORD PTR [r14+0x18],eax
    0x221c290: add    rsp,0x8
    0x221c294: pop    rbx
    0x221c295: pop    r14
    0x221c297: ret
    */
    ::xp2::unimplemented(0x221c260);
}

// XP2 pending 0x2275210
void UnitAbility::Construct() {
    /* XP2 assembly
    0x2275210: push   r15
    0x2275212: push   r14
    0x2275214: push   r12
    0x2275216: push   rbx
    0x2275217: push   rax
    0x2275218: mov    rbx,rdi
    0x227521b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2275220: mov    rax,QWORD PTR [rip+0x18950d1]        # 3b0a2f8 <vtable for GameCore::Definition::UnitAbility+0xe24d0>
    0x2275227: add    rax,0x10
    0x227522b: mov    QWORD PTR [rbx],rax
    0x227522e: lea    r14,[rbx+0x20]
    0x2275232: mov    rdi,r14
    0x2275235: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227523a: lea    r12,[rbx+0x30]
    0x227523e: mov    rdi,r12
    0x2275241: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2275246: lea    rdi,[rbx+0x40]
    0x227524a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227524f: add    rbx,0x50
    0x2275253: mov    rdi,rbx
    0x2275256: add    rsp,0x8
    0x227525a: pop    rbx
    0x227525b: pop    r12
    0x227525d: pop    r14
    0x227525f: pop    r15
    0x2275261: jmp    1f3a730 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::DefinitionReferenceCollection()@plt>
    0x2275266: mov    r15,rax
    0x2275269: mov    rdi,r12
    0x227526c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2275271: jmp    2275276
    0x2275273: mov    r15,rax
    0x2275276: mov    rdi,r14
    0x2275279: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227527e: jmp    2275283
    0x2275280: mov    r15,rax
    0x2275283: mov    rdi,rbx
    0x2275286: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227528b: mov    rdi,r15
    0x227528e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2275210);
}

// XP2 pending 0x22752a0
void UnitAbility::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22752a0: mov    DWORD PTR [rdi+0x10],esi
    0x22752a3: ret
    */
    ::xp2::unimplemented(0x22752a0);
}

// XP2 pending 0x22752b0
void UnitAbility::SetIsInactive(bool inactive) {
    /* XP2 assembly
    0x22752b0: mov    al,BYTE PTR [rdi+0x28]
    0x22752b3: and    al,0xfe
    0x22752b5: or     al,sil
    0x22752b8: mov    BYTE PTR [rdi+0x28],al
    0x22752bb: ret
    */
    ::xp2::unimplemented(0x22752b0);
}

// XP2 pending 0x22752c0
void UnitAbility::SetIsPermanent(bool permanent) {
    /* XP2 assembly
    0x22752c0: mov    al,BYTE PTR [rdi+0x28]
    0x22752c3: add    sil,sil
    0x22752c6: and    al,0xfd
    0x22752c8: or     al,sil
    0x22752cb: mov    BYTE PTR [rdi+0x28],al
    0x22752ce: ret
    */
    ::xp2::unimplemented(0x22752c0);
}

// XP2 pending 0x22752d0
void UnitAbility::SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned) {
    /* XP2 assembly
    0x22752d0: mov    al,BYTE PTR [rdi+0x28]
    0x22752d3: shl    sil,0x2
    0x22752d7: and    al,0xfb
    0x22752d9: or     al,sil
    0x22752dc: mov    BYTE PTR [rdi+0x28],al
    0x22752df: ret
    */
    ::xp2::unimplemented(0x22752d0);
}

// XP2 pending 0x2281450
// XP2 pending 0x2281490
void UnitAbility::Destruct() {
    /* XP2 assembly
    0x2281450: push   rbx
    0x2281451: mov    rbx,rdi
    0x2281454: mov    rax,QWORD PTR [rip+0x1888e9d]        # 3b0a2f8 <vtable for GameCore::Definition::UnitAbility+0xe24d0>
    0x228145b: add    rax,0x10
    0x228145f: mov    QWORD PTR [rbx],rax
    0x2281462: lea    rdi,[rbx+0x50]
    0x2281466: call   1eed420 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::~DefinitionReferenceCollection()@plt>
    0x228146b: lea    rdi,[rbx+0x40]
    0x228146f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281474: lea    rdi,[rbx+0x30]
    0x2281478: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228147d: lea    rdi,[rbx+0x20]
    0x2281481: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281486: mov    rdi,rbx
    0x2281489: pop    rbx
    0x228148a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281490: push   rbx
    0x2281491: mov    rbx,rdi
    0x2281494: call   1f3c7a0 <GameCore::Definition::UnitAbility::~UnitAbility()@plt>
    0x2281499: mov    rdi,rbx
    0x228149c: pop    rbx
    0x228149d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281450);
}

// XP2 pending 0x2311d60
void UnitAbility::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2311d60: mov    DWORD PTR [rdi+0x14],esi
    0x2311d63: ret
    */
    ::xp2::unimplemented(0x2311d60);
}

// XP2 pending 0x231ee70
void UnitAbility::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ee70: push   r14
    0x231ee72: push   rbx
    0x231ee73: push   rax
    0x231ee74: mov    r14,rsi
    0x231ee77: mov    rbx,rdi
    0x231ee7a: call   1efe5d0 <GameCore::Definition::UnitAbility::GetTypeName() const@plt>
    0x231ee7f: mov    rdi,rbx
    0x231ee82: mov    rsi,r14
    0x231ee85: mov    rdx,rax
    0x231ee88: add    rsp,0x8
    0x231ee8c: pop    rbx
    0x231ee8d: pop    r14
    0x231ee8f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ee70);
}

// XP2 pending 0x23249a0
int32_t UnitAbility::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23249a0: mov    eax,DWORD PTR [rdi+0x10]
    0x23249a3: ret
    */
    ::xp2::unimplemented(0x23249a0);
}

// XP2 pending 0x2324c80
void UnitAbility::SetUnitAbilityModifierCollection(GameCore::Definition::UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection) {
    /* XP2 assembly
    0x2324c80: add    rdi,0x50
    0x2324c84: jmp    1f79170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAbilityModifier>&&)@plt>
    */
    ::xp2::unimplemented(0x2324c80);
}

// XP2 pending 0x295b9e0
const char * UnitAbility::GetName() const {
    /* XP2 assembly
    0x295b9e0: push   rbx
    0x295b9e1: mov    rbx,rdi
    0x295b9e4: add    rbx,0x40
    0x295b9e8: mov    rdi,rbx
    0x295b9eb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x295b9f0: test   al,al
    0x295b9f2: je     295ba05
    0x295b9f4: mov    rdi,rbx
    0x295b9f7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x295b9fc: mov    rdi,rax
    0x295b9ff: pop    rbx
    0x295ba00: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x295ba05: xor    eax,eax
    0x295ba07: pop    rbx
    0x295ba08: ret
    */
    ::xp2::unimplemented(0x295b9e0);
}

} // namespace GameCore::Definition
