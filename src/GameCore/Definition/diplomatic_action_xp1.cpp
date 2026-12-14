#include "GameCore/Definition/diplomatic_action_xp1.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f2d40
void DiplomaticAction_XP1::SetAllianceType(const char * allianceType) {
    /* XP2 assembly
    0x21f2d40: push   r14
    0x21f2d42: push   rbx
    0x21f2d43: push   rax
    0x21f2d44: mov    rbx,rdi
    0x21f2d47: test   rsi,rsi
    0x21f2d4a: je     21f2d76
    0x21f2d4c: mov    r14,rsp
    0x21f2d4f: mov    rdi,r14
    0x21f2d52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2d57: add    rbx,0x28
    0x21f2d5b: mov    rdi,rbx
    0x21f2d5e: mov    rsi,r14
    0x21f2d61: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2d66: mov    rdi,rsp
    0x21f2d69: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2d6e: add    rsp,0x8
    0x21f2d72: pop    rbx
    0x21f2d73: pop    r14
    0x21f2d75: ret
    0x21f2d76: add    rbx,0x28
    0x21f2d7a: mov    rdi,rbx
    0x21f2d7d: add    rsp,0x8
    0x21f2d81: pop    rbx
    0x21f2d82: pop    r14
    0x21f2d84: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f2d89: mov    rbx,rax
    0x21f2d8c: mov    rdi,rsp
    0x21f2d8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2d94: mov    rdi,rbx
    0x21f2d97: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f2d40);
}

// XP2 pending 0x21f2da0
void DiplomaticAction_XP1::SetDiplomaticActionType(const char * diplomaticActionType) {
    /* XP2 assembly
    0x21f2da0: push   r14
    0x21f2da2: push   rbx
    0x21f2da3: push   rax
    0x21f2da4: mov    rbx,rsi
    0x21f2da7: mov    r14,rdi
    0x21f2daa: lea    rdi,[r14+0x20]
    0x21f2dae: test   rbx,rbx
    0x21f2db1: je     21f2dc5
    0x21f2db3: mov    rsi,rbx
    0x21f2db6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f2dbb: mov    rdi,rbx
    0x21f2dbe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f2dc3: jmp    21f2dcc
    0x21f2dc5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f2dca: xor    eax,eax
    0x21f2dcc: mov    DWORD PTR [r14+0x18],eax
    0x21f2dd0: add    rsp,0x8
    0x21f2dd4: pop    rbx
    0x21f2dd5: pop    r14
    0x21f2dd7: ret
    */
    ::xp2::unimplemented(0x21f2da0);
}

// XP2 pending 0x21f2de0
void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationType(const char * requiresGoldenAgeCommemorationType) {
    /* XP2 assembly
    0x21f2de0: push   r14
    0x21f2de2: push   rbx
    0x21f2de3: push   rax
    0x21f2de4: mov    rbx,rdi
    0x21f2de7: test   rsi,rsi
    0x21f2dea: je     21f2e16
    0x21f2dec: mov    r14,rsp
    0x21f2def: mov    rdi,r14
    0x21f2df2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f2df7: add    rbx,0x38
    0x21f2dfb: mov    rdi,rbx
    0x21f2dfe: mov    rsi,r14
    0x21f2e01: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f2e06: mov    rdi,rsp
    0x21f2e09: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2e0e: add    rsp,0x8
    0x21f2e12: pop    rbx
    0x21f2e13: pop    r14
    0x21f2e15: ret
    0x21f2e16: add    rbx,0x38
    0x21f2e1a: mov    rdi,rbx
    0x21f2e1d: add    rsp,0x8
    0x21f2e21: pop    rbx
    0x21f2e22: pop    r14
    0x21f2e24: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f2e29: mov    rbx,rax
    0x21f2e2c: mov    rdi,rsp
    0x21f2e2f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f2e34: mov    rdi,rbx
    0x21f2e37: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f2de0);
}

// XP2 pending 0x222c2c0
void DiplomaticAction_XP1::Construct() {
    /* XP2 assembly
    0x222c2c0: push   r15
    0x222c2c2: push   r14
    0x222c2c4: push   r12
    0x222c2c6: push   rbx
    0x222c2c7: push   rax
    0x222c2c8: mov    rbx,rdi
    0x222c2cb: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222c2d0: mov    rax,QWORD PTR [rip+0x18e1929]        # 3b0dc00 <vtable for GameCore::Definition::DiplomaticAction_XP1+0xe96d8>
    0x222c2d7: add    rax,0x10
    0x222c2db: mov    QWORD PTR [rbx],rax
    0x222c2de: lea    r14,[rbx+0x20]
    0x222c2e2: mov    rdi,r14
    0x222c2e5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222c2ea: lea    r12,[rbx+0x28]
    0x222c2ee: mov    rdi,r12
    0x222c2f1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c2f6: lea    rdi,[rbx+0x38]
    0x222c2fa: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c2ff: add    rsp,0x8
    0x222c303: pop    rbx
    0x222c304: pop    r12
    0x222c306: pop    r14
    0x222c308: pop    r15
    0x222c30a: ret
    0x222c30b: mov    r15,rax
    0x222c30e: mov    rdi,r12
    0x222c311: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222c316: jmp    222c31b
    0x222c318: mov    r15,rax
    0x222c31b: mov    rdi,r14
    0x222c31e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222c323: jmp    222c328
    0x222c325: mov    r15,rax
    0x222c328: mov    rdi,rbx
    0x222c32b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222c330: mov    rdi,r15
    0x222c333: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222c2c0);
}

// XP2 pending 0x222c340
void DiplomaticAction_XP1::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222c340: mov    DWORD PTR [rdi+0x10],esi
    0x222c343: ret
    */
    ::xp2::unimplemented(0x222c340);
}

// XP2 pending 0x222c350
void DiplomaticAction_XP1::SetIsRequiresAllianceSoonToEnd(bool requiresAllianceSoonToEnd) {
    /* XP2 assembly
    0x222c350: mov    al,BYTE PTR [rdi+0x48]
    0x222c353: and    al,0xfe
    0x222c355: or     al,sil
    0x222c358: mov    BYTE PTR [rdi+0x48],al
    0x222c35b: ret
    */
    ::xp2::unimplemented(0x222c350);
}

// XP2 pending 0x222c360
void DiplomaticAction_XP1::SetIsRequiresBrokenPromise(bool requiresBrokenPromise) {
    /* XP2 assembly
    0x222c360: mov    al,BYTE PTR [rdi+0x48]
    0x222c363: add    sil,sil
    0x222c366: and    al,0xfd
    0x222c368: or     al,sil
    0x222c36b: mov    BYTE PTR [rdi+0x48],al
    0x222c36e: ret
    */
    ::xp2::unimplemented(0x222c360);
}

// XP2 pending 0x222c370
void DiplomaticAction_XP1::SetIsRequiresDifferentLateGovernment(bool requiresDifferentLateGovernment) {
    /* XP2 assembly
    0x222c370: mov    al,BYTE PTR [rdi+0x48]
    0x222c373: shl    sil,0x2
    0x222c377: and    al,0xfb
    0x222c379: or     al,sil
    0x222c37c: mov    BYTE PTR [rdi+0x48],al
    0x222c37f: ret
    */
    ::xp2::unimplemented(0x222c370);
}

// XP2 pending 0x227a720
// XP2 pending 0x227a760
void DiplomaticAction_XP1::Destruct() {
    /* XP2 assembly
    0x227a720: push   rbx
    0x227a721: mov    rbx,rdi
    0x227a724: mov    rax,QWORD PTR [rip+0x18934d5]        # 3b0dc00 <vtable for GameCore::Definition::DiplomaticAction_XP1+0xe96d8>
    0x227a72b: add    rax,0x10
    0x227a72f: mov    QWORD PTR [rbx],rax
    0x227a732: lea    rdi,[rbx+0x38]
    0x227a736: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a73b: lea    rdi,[rbx+0x28]
    0x227a73f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a744: lea    rdi,[rbx+0x20]
    0x227a748: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a74d: mov    rdi,rbx
    0x227a750: pop    rbx
    0x227a751: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a760: push   rbx
    0x227a761: mov    rbx,rdi
    0x227a764: call   1f4a980 <GameCore::Definition::DiplomaticAction_XP1::~DiplomaticAction_XP1()@plt>
    0x227a769: mov    rdi,rbx
    0x227a76c: pop    rbx
    0x227a76d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a720);
}

// XP2 pending 0x228c090
int32_t DiplomaticAction_XP1::GetDatabaseRowId() const {
    /* XP2 assembly
    0x228c090: mov    eax,DWORD PTR [rdi+0x10]
    0x228c093: ret
    */
    ::xp2::unimplemented(0x228c090);
}

// XP2 pending 0x228c0b0
void DiplomaticAction_XP1::SetAllianceReference(const GameCore::Definition::Alliance * allianceReference) {
    /* XP2 assembly
    0x228c0b0: mov    QWORD PTR [rdi+0x50],rsi
    0x228c0b4: ret
    */
    ::xp2::unimplemented(0x228c0b0);
}

// XP2 pending 0x228c0e0
void DiplomaticAction_XP1::SetRequiresGoldenAgeCommemorationTypeReference(const GameCore::Definition::CommemorationType * requiresGoldenAgeCommemorationTypeReference) {
    /* XP2 assembly
    0x228c0e0: mov    QWORD PTR [rdi+0x58],rsi
    0x228c0e4: ret
    */
    ::xp2::unimplemented(0x228c0e0);
}

// XP2 pending 0x22be3a0
void DiplomaticAction_XP1::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22be3a0: mov    DWORD PTR [rdi+0x14],esi
    0x22be3a3: ret
    */
    ::xp2::unimplemented(0x22be3a0);
}

// XP2 pending 0x231b800
void DiplomaticAction_XP1::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b800: push   r14
    0x231b802: push   rbx
    0x231b803: push   rax
    0x231b804: mov    r14,rsi
    0x231b807: mov    rbx,rdi
    0x231b80a: call   1f69dc0 <GameCore::Definition::DiplomaticAction_XP1::GetTypeName() const@plt>
    0x231b80f: mov    rdi,rbx
    0x231b812: mov    rsi,r14
    0x231b815: mov    rdx,rax
    0x231b818: add    rsp,0x8
    0x231b81c: pop    rbx
    0x231b81d: pop    r14
    0x231b81f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b800);
}

// XP2 pending 0x231b830
const char * DiplomaticAction_XP1::GetTypeName() const {
    /* XP2 assembly
    0x231b830: add    rdi,0x20
    0x231b834: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231b830);
}

} // namespace GameCore::Definition
