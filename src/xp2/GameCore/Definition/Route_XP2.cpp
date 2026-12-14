#include "xp2/GameCore/Definition/Route_XP2.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2189e60
uint32_t Route_XP2::GetCollectionIndex() const {
    /* XP2 assembly
    0x2189e60: mov    eax,DWORD PTR [rdi+0x14]
    0x2189e63: ret
    */
    xp2::unimplemented(0x2189e60);
}

// XP2 pending 0x2216d00
void Route_XP2::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x2216d00: push   r14
    0x2216d02: push   rbx
    0x2216d03: push   rax
    0x2216d04: mov    rbx,rdi
    0x2216d07: test   rsi,rsi
    0x2216d0a: je     2216d36
    0x2216d0c: mov    r14,rsp
    0x2216d0f: mov    rdi,r14
    0x2216d12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2216d17: add    rbx,0x28
    0x2216d1b: mov    rdi,rbx
    0x2216d1e: mov    rsi,r14
    0x2216d21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2216d26: mov    rdi,rsp
    0x2216d29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2216d2e: add    rsp,0x8
    0x2216d32: pop    rbx
    0x2216d33: pop    r14
    0x2216d35: ret
    0x2216d36: add    rbx,0x28
    0x2216d3a: mov    rdi,rbx
    0x2216d3d: add    rsp,0x8
    0x2216d41: pop    rbx
    0x2216d42: pop    r14
    0x2216d44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2216d49: mov    rbx,rax
    0x2216d4c: mov    rdi,rsp
    0x2216d4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2216d54: mov    rdi,rbx
    0x2216d57: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2216d00);
}

// XP2 pending 0x2216d60
void Route_XP2::SetRouteType(const char * routeType) {
    /* XP2 assembly
    0x2216d60: push   r14
    0x2216d62: push   rbx
    0x2216d63: push   rax
    0x2216d64: mov    rbx,rsi
    0x2216d67: mov    r14,rdi
    0x2216d6a: lea    rdi,[r14+0x20]
    0x2216d6e: test   rbx,rbx
    0x2216d71: je     2216d85
    0x2216d73: mov    rsi,rbx
    0x2216d76: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216d7b: mov    rdi,rbx
    0x2216d7e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2216d83: jmp    2216d8c
    0x2216d85: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2216d8a: xor    eax,eax
    0x2216d8c: mov    DWORD PTR [r14+0x18],eax
    0x2216d90: add    rsp,0x8
    0x2216d94: pop    rbx
    0x2216d95: pop    r14
    0x2216d97: ret
    */
    xp2::unimplemented(0x2216d60);
}

// XP2 pending 0x226d930
Route_XP2::Route_XP2() {
    /* XP2 assembly
    0x226d930: push   r15
    0x226d932: push   r14
    0x226d934: push   rbx
    0x226d935: mov    rbx,rdi
    0x226d938: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226d93d: mov    rax,QWORD PTR [rip+0x18a3664]        # 3b10fa8 <vtable for GameCore::Definition::Route_XP2+0xe9b40>
    0x226d944: add    rax,0x10
    0x226d948: mov    QWORD PTR [rbx],rax
    0x226d94b: lea    r14,[rbx+0x20]
    0x226d94f: mov    rdi,r14
    0x226d952: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d957: lea    rdi,[rbx+0x28]
    0x226d95b: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226d960: pop    rbx
    0x226d961: pop    r14
    0x226d963: pop    r15
    0x226d965: ret
    0x226d966: mov    r15,rax
    0x226d969: mov    rdi,r14
    0x226d96c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d971: jmp    226d976
    0x226d973: mov    r15,rax
    0x226d976: mov    rdi,rbx
    0x226d979: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226d97e: mov    rdi,r15
    0x226d981: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226d930);
}

// XP2 pending 0x226d990
void Route_XP2::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226d990: mov    DWORD PTR [rdi+0x10],esi
    0x226d993: ret
    */
    xp2::unimplemented(0x226d990);
}

// XP2 pending 0x226d9a0
void Route_XP2::SetIsBuildOnlyWithUnit(bool buildOnlyWithUnit) {
    /* XP2 assembly
    0x226d9a0: mov    al,BYTE PTR [rdi+0x38]
    0x226d9a3: and    al,0xfe
    0x226d9a5: or     al,sil
    0x226d9a8: mov    BYTE PTR [rdi+0x38],al
    0x226d9ab: ret
    */
    xp2::unimplemented(0x226d9a0);
}

// XP2 pending 0x226d9b0
void Route_XP2::SetBuildWithUnitChargeCost(int32_t buildWithUnitChargeCost) {
    /* XP2 assembly
    0x226d9b0: mov    DWORD PTR [rdi+0x1c],esi
    0x226d9b3: ret
    */
    xp2::unimplemented(0x226d9b0);
}

// XP2 pending 0x2280120
// XP2 pending 0x2280150
Route_XP2::~Route_XP2() {
    /* XP2 assembly
    0x2280120: push   rbx
    0x2280121: mov    rbx,rdi
    0x2280124: mov    rax,QWORD PTR [rip+0x1890e7d]        # 3b10fa8 <vtable for GameCore::Definition::Route_XP2+0xe9b40>
    0x228012b: add    rax,0x10
    0x228012f: mov    QWORD PTR [rbx],rax
    0x2280132: lea    rdi,[rbx+0x28]
    0x2280136: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x228013b: lea    rdi,[rbx+0x20]
    0x228013f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280144: mov    rdi,rbx
    0x2280147: pop    rbx
    0x2280148: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280150: push   rbx
    0x2280151: mov    rbx,rdi
    0x2280154: call   1e1eb10 <GameCore::Definition::Route_XP2::~Route_XP2()@plt>
    0x2280159: mov    rdi,rbx
    0x228015c: pop    rbx
    0x228015d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280120);
}

// XP2 pending 0x23018a0
void Route_XP2::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x23018a0: mov    DWORD PTR [rdi+0x14],esi
    0x23018a3: ret
    */
    xp2::unimplemented(0x23018a0);
}

// XP2 pending 0x231e160
void Route_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e160: push   r14
    0x231e162: push   rbx
    0x231e163: push   rax
    0x231e164: mov    r14,rsi
    0x231e167: mov    rbx,rdi
    0x231e16a: call   1f55c00 <GameCore::Definition::Route_XP2::GetTypeName() const@plt>
    0x231e16f: mov    rdi,rbx
    0x231e172: mov    rsi,r14
    0x231e175: mov    rdx,rax
    0x231e178: add    rsp,0x8
    0x231e17c: pop    rbx
    0x231e17d: pop    r14
    0x231e17f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e160);
}

// XP2 pending 0x231e190
const char * Route_XP2::GetTypeName() const {
    /* XP2 assembly
    0x231e190: add    rdi,0x20
    0x231e194: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231e190);
}

// XP2 pending 0x2320ad0
int32_t Route_XP2::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2320ad0: mov    eax,DWORD PTR [rdi+0x10]
    0x2320ad3: ret
    */
    xp2::unimplemented(0x2320ad0);
}

// XP2 pending 0x2320af0
void Route_XP2::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2320af0: mov    QWORD PTR [rdi+0x40],rsi
    0x2320af4: ret
    */
    xp2::unimplemented(0x2320af0);
}

// XP2 pending 0x2320b20
void Route_XP2::SetRouteReference(const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320b20: mov    QWORD PTR [rdi+0x48],rsi
    0x2320b24: ret
    */
    xp2::unimplemented(0x2320b20);
}

} // namespace xp2::GameCore::Definition
