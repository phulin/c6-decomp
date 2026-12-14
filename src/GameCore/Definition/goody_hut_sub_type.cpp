#include "GameCore/Definition/goody_hut_sub_type.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fa260
void GoodyHutSubType::SetDescription(const char * description) {
    /* XP2 assembly
    0x21fa260: push   r14
    0x21fa262: push   rbx
    0x21fa263: push   rax
    0x21fa264: mov    rbx,rdi
    0x21fa267: test   rsi,rsi
    0x21fa26a: je     21fa296
    0x21fa26c: mov    r14,rsp
    0x21fa26f: mov    rdi,r14
    0x21fa272: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fa277: add    rbx,0x40
    0x21fa27b: mov    rdi,rbx
    0x21fa27e: mov    rsi,r14
    0x21fa281: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fa286: mov    rdi,rsp
    0x21fa289: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fa28e: add    rsp,0x8
    0x21fa292: pop    rbx
    0x21fa293: pop    r14
    0x21fa295: ret
    0x21fa296: add    rbx,0x40
    0x21fa29a: mov    rdi,rbx
    0x21fa29d: add    rsp,0x8
    0x21fa2a1: pop    rbx
    0x21fa2a2: pop    r14
    0x21fa2a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fa2a9: mov    rbx,rax
    0x21fa2ac: mov    rdi,rsp
    0x21fa2af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fa2b4: mov    rdi,rbx
    0x21fa2b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21fa260);
}

// XP2 pending 0x21fa2c0
void GoodyHutSubType::SetGoodyHut(const char * goodyHut) {
    /* XP2 assembly
    0x21fa2c0: add    rdi,0x28
    0x21fa2c4: test   rsi,rsi
    0x21fa2c7: je     21fa2ce
    0x21fa2c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa2ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fa2c0);
}

// XP2 pending 0x21fa2e0
void GoodyHutSubType::SetModifierID(const char * modifierID) {
    /* XP2 assembly
    0x21fa2e0: add    rdi,0x30
    0x21fa2e4: test   rsi,rsi
    0x21fa2e7: je     21fa2ee
    0x21fa2e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa2ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fa2e0);
}

// XP2 pending 0x21fa300
void GoodyHutSubType::SetSubTypeGoodyHut(const char * subTypeGoodyHut) {
    /* XP2 assembly
    0x21fa300: push   r14
    0x21fa302: push   rbx
    0x21fa303: push   rax
    0x21fa304: mov    rbx,rsi
    0x21fa307: mov    r14,rdi
    0x21fa30a: lea    rdi,[r14+0x38]
    0x21fa30e: test   rbx,rbx
    0x21fa311: je     21fa325
    0x21fa313: mov    rsi,rbx
    0x21fa316: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa31b: mov    rdi,rbx
    0x21fa31e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fa323: jmp    21fa32c
    0x21fa325: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fa32a: xor    eax,eax
    0x21fa32c: mov    DWORD PTR [r14+0x18],eax
    0x21fa330: add    rsp,0x8
    0x21fa334: pop    rbx
    0x21fa335: pop    r14
    0x21fa337: ret
    */
    ::xp2::unimplemented(0x21fa300);
}

// XP2 pending 0x2235a70
void GoodyHutSubType::Construct() {
    /* XP2 assembly
    0x2235a70: push   r15
    0x2235a72: push   r14
    0x2235a74: push   r13
    0x2235a76: push   r12
    0x2235a78: push   rbx
    0x2235a79: mov    rbx,rdi
    0x2235a7c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235a81: mov    rax,QWORD PTR [rip+0x18d22a0]        # 3b07d28 <vtable for GameCore::Definition::GoodyHutSubType+0xe2bc0>
    0x2235a88: add    rax,0x10
    0x2235a8c: mov    QWORD PTR [rbx],rax
    0x2235a8f: lea    r14,[rbx+0x28]
    0x2235a93: mov    rdi,r14
    0x2235a96: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235a9b: lea    r15,[rbx+0x30]
    0x2235a9f: mov    rdi,r15
    0x2235aa2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235aa7: lea    r13,[rbx+0x38]
    0x2235aab: mov    rdi,r13
    0x2235aae: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235ab3: lea    rdi,[rbx+0x40]
    0x2235ab7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235abc: pop    rbx
    0x2235abd: pop    r12
    0x2235abf: pop    r13
    0x2235ac1: pop    r14
    0x2235ac3: pop    r15
    0x2235ac5: ret
    0x2235ac6: mov    r12,rax
    0x2235ac9: mov    rdi,r13
    0x2235acc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235ad1: jmp    2235ad6
    0x2235ad3: mov    r12,rax
    0x2235ad6: mov    rdi,r15
    0x2235ad9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235ade: jmp    2235ae3
    0x2235ae0: mov    r12,rax
    0x2235ae3: mov    rdi,r14
    0x2235ae6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235aeb: jmp    2235af0
    0x2235aed: mov    r12,rax
    0x2235af0: mov    rdi,rbx
    0x2235af3: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235af8: mov    rdi,r12
    0x2235afb: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2235a70);
}

// XP2 pending 0x2235b00
void GoodyHutSubType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2235b00: mov    DWORD PTR [rdi+0x10],esi
    0x2235b03: ret
    */
    ::xp2::unimplemented(0x2235b00);
}

// XP2 pending 0x2235b10
void GoodyHutSubType::SetIsExperience(bool experience) {
    /* XP2 assembly
    0x2235b10: mov    al,BYTE PTR [rdi+0x50]
    0x2235b13: and    al,0xfe
    0x2235b15: or     al,sil
    0x2235b18: mov    BYTE PTR [rdi+0x50],al
    0x2235b1b: ret
    */
    ::xp2::unimplemented(0x2235b10);
}

// XP2 pending 0x2235b20
void GoodyHutSubType::SetHeal(int32_t heal) {
    /* XP2 assembly
    0x2235b20: mov    DWORD PTR [rdi+0x1c],esi
    0x2235b23: ret
    */
    ::xp2::unimplemented(0x2235b20);
}

// XP2 pending 0x2235b30
void GoodyHutSubType::SetIsMinOneCity(bool minOneCity) {
    /* XP2 assembly
    0x2235b30: mov    al,BYTE PTR [rdi+0x50]
    0x2235b33: add    sil,sil
    0x2235b36: and    al,0xfd
    0x2235b38: or     al,sil
    0x2235b3b: mov    BYTE PTR [rdi+0x50],al
    0x2235b3e: ret
    */
    ::xp2::unimplemented(0x2235b30);
}

// XP2 pending 0x2235b40
void GoodyHutSubType::SetIsRelic(bool relic) {
    /* XP2 assembly
    0x2235b40: mov    al,BYTE PTR [rdi+0x50]
    0x2235b43: shl    sil,0x2
    0x2235b47: and    al,0xfb
    0x2235b49: or     al,sil
    0x2235b4c: mov    BYTE PTR [rdi+0x50],al
    0x2235b4f: ret
    */
    ::xp2::unimplemented(0x2235b40);
}

// XP2 pending 0x2235b50
void GoodyHutSubType::SetIsRequiresUnit(bool requiresUnit) {
    /* XP2 assembly
    0x2235b50: mov    al,BYTE PTR [rdi+0x50]
    0x2235b53: shl    sil,0x3
    0x2235b57: and    al,0xf7
    0x2235b59: or     al,sil
    0x2235b5c: mov    BYTE PTR [rdi+0x50],al
    0x2235b5f: ret
    */
    ::xp2::unimplemented(0x2235b50);
}

// XP2 pending 0x2235b60
void GoodyHutSubType::SetIsTrader(bool trader) {
    /* XP2 assembly
    0x2235b60: mov    al,BYTE PTR [rdi+0x50]
    0x2235b63: shl    sil,0x4
    0x2235b67: and    al,0xef
    0x2235b69: or     al,sil
    0x2235b6c: mov    BYTE PTR [rdi+0x50],al
    0x2235b6f: ret
    */
    ::xp2::unimplemented(0x2235b60);
}

// XP2 pending 0x2235b70
void GoodyHutSubType::SetTurn(int32_t turn) {
    /* XP2 assembly
    0x2235b70: mov    DWORD PTR [rdi+0x20],esi
    0x2235b73: ret
    */
    ::xp2::unimplemented(0x2235b70);
}

// XP2 pending 0x2235b80
void GoodyHutSubType::SetIsUpgradeUnit(bool upgradeUnit) {
    /* XP2 assembly
    0x2235b80: mov    al,BYTE PTR [rdi+0x50]
    0x2235b83: shl    sil,0x5
    0x2235b87: and    al,0xdf
    0x2235b89: or     al,sil
    0x2235b8c: mov    BYTE PTR [rdi+0x50],al
    0x2235b8f: ret
    */
    ::xp2::unimplemented(0x2235b80);
}

// XP2 pending 0x2235b90
void GoodyHutSubType::SetWeight(int32_t weight) {
    /* XP2 assembly
    0x2235b90: mov    DWORD PTR [rdi+0x24],esi
    0x2235b93: ret
    */
    ::xp2::unimplemented(0x2235b90);
}

// XP2 pending 0x227c3b0
// XP2 pending 0x227c3f0
void GoodyHutSubType::Destruct() {
    /* XP2 assembly
    0x227c3b0: push   rbx
    0x227c3b1: mov    rbx,rdi
    0x227c3b4: mov    rax,QWORD PTR [rip+0x188b96d]        # 3b07d28 <vtable for GameCore::Definition::GoodyHutSubType+0xe2bc0>
    0x227c3bb: add    rax,0x10
    0x227c3bf: mov    QWORD PTR [rbx],rax
    0x227c3c2: lea    rdi,[rbx+0x40]
    0x227c3c6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c3cb: lea    rdi,[rbx+0x38]
    0x227c3cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c3d4: lea    rdi,[rbx+0x30]
    0x227c3d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c3dd: lea    rdi,[rbx+0x28]
    0x227c3e1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c3e6: mov    rdi,rbx
    0x227c3e9: pop    rbx
    0x227c3ea: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c3f0: push   rbx
    0x227c3f1: mov    rbx,rdi
    0x227c3f4: call   1e48180 <GameCore::Definition::GoodyHutSubType::~GoodyHutSubType()@plt>
    0x227c3f9: mov    rdi,rbx
    0x227c3fc: pop    rbx
    0x227c3fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227c3b0);
}

// XP2 pending 0x22946c0
int32_t GoodyHutSubType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22946c0: mov    eax,DWORD PTR [rdi+0x10]
    0x22946c3: ret
    */
    ::xp2::unimplemented(0x22946c0);
}

// XP2 pending 0x22cfc40
void GoodyHutSubType::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22cfc40: mov    DWORD PTR [rdi+0x14],esi
    0x22cfc43: ret
    */
    ::xp2::unimplemented(0x22cfc40);
}

// XP2 pending 0x231c200
void GoodyHutSubType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c200: push   r14
    0x231c202: push   rbx
    0x231c203: push   rax
    0x231c204: mov    r14,rsi
    0x231c207: mov    rbx,rdi
    0x231c20a: call   1fb27a0 <GameCore::Definition::GoodyHutSubType::GetTypeName() const@plt>
    0x231c20f: mov    rdi,rbx
    0x231c212: mov    rsi,r14
    0x231c215: mov    rdx,rax
    0x231c218: add    rsp,0x8
    0x231c21c: pop    rbx
    0x231c21d: pop    r14
    0x231c21f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c200);
}

// XP2 pending 0x231c230
const char * GoodyHutSubType::GetTypeName() const {
    /* XP2 assembly
    0x231c230: add    rdi,0x38
    0x231c234: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231c230);
}

// XP2 pending 0x2b07dd0
const char * GoodyHutSubType::GetDescription() const {
    /* XP2 assembly
    0x2b07dd0: push   rbx
    0x2b07dd1: mov    rbx,rdi
    0x2b07dd4: add    rbx,0x40
    0x2b07dd8: mov    rdi,rbx
    0x2b07ddb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2b07de0: test   al,al
    0x2b07de2: je     2b07df5
    0x2b07de4: mov    rdi,rbx
    0x2b07de7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2b07dec: mov    rdi,rax
    0x2b07def: pop    rbx
    0x2b07df0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2b07df5: xor    eax,eax
    0x2b07df7: pop    rbx
    0x2b07df8: ret
    */
    ::xp2::unimplemented(0x2b07dd0);
}

} // namespace GameCore::Definition
