#include "xp2/GameCore/Definition/Adjacent_AppealYieldChange.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e7d50
void Adjacent_AppealYieldChange::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21e7d50: push   r14
    0x21e7d52: push   rbx
    0x21e7d53: push   rax
    0x21e7d54: mov    rbx,rsi
    0x21e7d57: mov    r14,rdi
    0x21e7d5a: lea    rdi,[r14+0x28]
    0x21e7d5e: test   rbx,rbx
    0x21e7d61: je     21e7d75
    0x21e7d63: mov    rsi,rbx
    0x21e7d66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e7d6b: mov    rdi,rbx
    0x21e7d6e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e7d73: jmp    21e7d7c
    0x21e7d75: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e7d7a: xor    eax,eax
    0x21e7d7c: mov    DWORD PTR [r14+0x18],eax
    0x21e7d80: add    rsp,0x8
    0x21e7d84: pop    rbx
    0x21e7d85: pop    r14
    0x21e7d87: ret
    */
    xp2::unimplemented(0x21e7d50);
}

// XP2 pending 0x21e7d90
void Adjacent_AppealYieldChange::SetDescription(const char * description) {
    /* XP2 assembly
    0x21e7d90: add    rdi,0x30
    0x21e7d94: test   rsi,rsi
    0x21e7d97: je     21e7d9e
    0x21e7d99: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e7d9e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e7d90);
}

// XP2 pending 0x21e7db0
void Adjacent_AppealYieldChange::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21e7db0: add    rdi,0x38
    0x21e7db4: test   rsi,rsi
    0x21e7db7: je     21e7dbe
    0x21e7db9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e7dbe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e7db0);
}

// XP2 pending 0x21e7dd0
void Adjacent_AppealYieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x21e7dd0: add    rdi,0x40
    0x21e7dd4: test   rsi,rsi
    0x21e7dd7: je     21e7dde
    0x21e7dd9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e7dde: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e7dd0);
}

// XP2 pending 0x22205b0
Adjacent_AppealYieldChange::Adjacent_AppealYieldChange() {
    /* XP2 assembly
    0x22205b0: push   r15
    0x22205b2: push   r14
    0x22205b4: push   r13
    0x22205b6: push   r12
    0x22205b8: push   rbx
    0x22205b9: mov    rbx,rdi
    0x22205bc: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22205c1: mov    rax,QWORD PTR [rip+0x18f0598]        # 3b10b60 <vtable for GameCore::Definition::Adjacent_AppealYieldChange+0xed778>
    0x22205c8: add    rax,0x10
    0x22205cc: mov    QWORD PTR [rbx],rax
    0x22205cf: lea    r14,[rbx+0x28]
    0x22205d3: mov    rdi,r14
    0x22205d6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22205db: lea    r15,[rbx+0x30]
    0x22205df: mov    rdi,r15
    0x22205e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22205e7: lea    r13,[rbx+0x38]
    0x22205eb: mov    rdi,r13
    0x22205ee: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22205f3: lea    rdi,[rbx+0x40]
    0x22205f7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22205fc: pop    rbx
    0x22205fd: pop    r12
    0x22205ff: pop    r13
    0x2220601: pop    r14
    0x2220603: pop    r15
    0x2220605: ret
    0x2220606: mov    r12,rax
    0x2220609: mov    rdi,r13
    0x222060c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2220611: jmp    2220616
    0x2220613: mov    r12,rax
    0x2220616: mov    rdi,r15
    0x2220619: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222061e: jmp    2220623
    0x2220620: mov    r12,rax
    0x2220623: mov    rdi,r14
    0x2220626: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222062b: jmp    2220630
    0x222062d: mov    r12,rax
    0x2220630: mov    rdi,rbx
    0x2220633: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2220638: mov    rdi,r12
    0x222063b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22205b0);
}

// XP2 pending 0x2220640
void Adjacent_AppealYieldChange::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2220640: mov    DWORD PTR [rdi+0x10],esi
    0x2220643: ret
    */
    xp2::unimplemented(0x2220640);
}

// XP2 pending 0x2220650
void Adjacent_AppealYieldChange::SetMaximumValue(int32_t maximumValue) {
    /* XP2 assembly
    0x2220650: mov    DWORD PTR [rdi+0x1c],esi
    0x2220653: ret
    */
    xp2::unimplemented(0x2220650);
}

// XP2 pending 0x2220660
void Adjacent_AppealYieldChange::SetMinimumValue(int32_t minimumValue) {
    /* XP2 assembly
    0x2220660: mov    DWORD PTR [rdi+0x20],esi
    0x2220663: ret
    */
    xp2::unimplemented(0x2220660);
}

// XP2 pending 0x2220670
void Adjacent_AppealYieldChange::SetIsUnimproved(bool unimproved) {
    /* XP2 assembly
    0x2220670: mov    al,BYTE PTR [rdi+0x48]
    0x2220673: and    al,0xfe
    0x2220675: or     al,sil
    0x2220678: mov    BYTE PTR [rdi+0x48],al
    0x222067b: ret
    */
    xp2::unimplemented(0x2220670);
}

// XP2 pending 0x2220680
void Adjacent_AppealYieldChange::SetYieldChange(int32_t yieldChange) {
    /* XP2 assembly
    0x2220680: mov    DWORD PTR [rdi+0x24],esi
    0x2220683: ret
    */
    xp2::unimplemented(0x2220680);
}

// XP2 pending 0x22780f0
// XP2 pending 0x2278130
Adjacent_AppealYieldChange::~Adjacent_AppealYieldChange() {
    /* XP2 assembly
    0x22780f0: push   rbx
    0x22780f1: mov    rbx,rdi
    0x22780f4: mov    rax,QWORD PTR [rip+0x1898a65]        # 3b10b60 <vtable for GameCore::Definition::Adjacent_AppealYieldChange+0xed778>
    0x22780fb: add    rax,0x10
    0x22780ff: mov    QWORD PTR [rbx],rax
    0x2278102: lea    rdi,[rbx+0x40]
    0x2278106: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227810b: lea    rdi,[rbx+0x38]
    0x227810f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278114: lea    rdi,[rbx+0x30]
    0x2278118: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227811d: lea    rdi,[rbx+0x28]
    0x2278121: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278126: mov    rdi,rbx
    0x2278129: pop    rbx
    0x227812a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278130: push   rbx
    0x2278131: mov    rbx,rdi
    0x2278134: call   1f84fd0 <GameCore::Definition::Adjacent_AppealYieldChange::~Adjacent_AppealYieldChange()@plt>
    0x2278139: mov    rdi,rbx
    0x227813c: pop    rbx
    0x227813d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22780f0);
}

// XP2 pending 0x2282240
int32_t Adjacent_AppealYieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282240: mov    eax,DWORD PTR [rdi+0x10]
    0x2282243: ret
    */
    xp2::unimplemented(0x2282240);
}

// XP2 pending 0x2282260
void Adjacent_AppealYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2282260: mov    QWORD PTR [rdi+0x50],rsi
    0x2282264: ret
    */
    xp2::unimplemented(0x2282260);
}

// XP2 pending 0x22a6b10
void Adjacent_AppealYieldChange::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22a6b10: mov    DWORD PTR [rdi+0x14],esi
    0x22a6b13: ret
    */
    xp2::unimplemented(0x22a6b10);
}

// XP2 pending 0x231a980
void Adjacent_AppealYieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231a980: ret
    */
    xp2::unimplemented(0x231a980);
}

} // namespace xp2::GameCore::Definition
