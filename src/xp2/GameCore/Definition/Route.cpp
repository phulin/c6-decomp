#include "xp2/GameCore/Definition/Route.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216840
void Route::SetDescription(const char * description) {
    /* XP2 assembly
    0x2216840: add    rdi,0x28
    0x2216844: test   rsi,rsi
    0x2216847: je     221684e
    0x2216849: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221684e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216840);
}

// XP2 pending 0x2216860
void Route::SetName(const char * name) {
    /* XP2 assembly
    0x2216860: add    rdi,0x30
    0x2216864: test   rsi,rsi
    0x2216867: je     221686e
    0x2216869: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221686e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216860);
}

// XP2 pending 0x2216880
void Route::SetPrereqEra(const char * prereqEra) {
    /* XP2 assembly
    0x2216880: push   r14
    0x2216882: push   rbx
    0x2216883: push   rax
    0x2216884: mov    rbx,rdi
    0x2216887: test   rsi,rsi
    0x221688a: je     22168b6
    0x221688c: mov    r14,rsp
    0x221688f: mov    rdi,r14
    0x2216892: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2216897: add    rbx,0x40
    0x221689b: mov    rdi,rbx
    0x221689e: mov    rsi,r14
    0x22168a1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22168a6: mov    rdi,rsp
    0x22168a9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22168ae: add    rsp,0x8
    0x22168b2: pop    rbx
    0x22168b3: pop    r14
    0x22168b5: ret
    0x22168b6: add    rbx,0x40
    0x22168ba: mov    rdi,rbx
    0x22168bd: add    rsp,0x8
    0x22168c1: pop    rbx
    0x22168c2: pop    r14
    0x22168c4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22168c9: mov    rbx,rax
    0x22168cc: mov    rdi,rsp
    0x22168cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22168d4: mov    rdi,rbx
    0x22168d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2216880);
}

// XP2 pending 0x22168e0
void Route::SetRouteType(const char * routeType) {
    /* XP2 assembly
    0x22168e0: push   r14
    0x22168e2: push   rbx
    0x22168e3: push   rax
    0x22168e4: mov    rbx,rsi
    0x22168e7: mov    r14,rdi
    0x22168ea: lea    rdi,[r14+0x38]
    0x22168ee: test   rbx,rbx
    0x22168f1: je     2216905
    0x22168f3: mov    rsi,rbx
    0x22168f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22168fb: mov    rdi,rbx
    0x22168fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2216903: jmp    221690c
    0x2216905: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x221690a: xor    eax,eax
    0x221690c: mov    DWORD PTR [r14+0x18],eax
    0x2216910: add    rsp,0x8
    0x2216914: pop    rbx
    0x2216915: pop    r14
    0x2216917: ret
    */
    xp2::unimplemented(0x22168e0);
}

// XP2 pending 0x226d110
Route::Route() {
    /* XP2 assembly
    0x226d110: push   r15
    0x226d112: push   r14
    0x226d114: push   r13
    0x226d116: push   r12
    0x226d118: push   rbx
    0x226d119: mov    rbx,rdi
    0x226d11c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226d121: mov    rax,QWORD PTR [rip+0x18aeb20]        # 3b1bc48 <vtable for GameCore::Definition::Route+0xf48a0>
    0x226d128: add    rax,0x10
    0x226d12c: mov    QWORD PTR [rbx],rax
    0x226d12f: lea    r14,[rbx+0x28]
    0x226d133: mov    rdi,r14
    0x226d136: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d13b: lea    r15,[rbx+0x30]
    0x226d13f: mov    rdi,r15
    0x226d142: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d147: lea    r13,[rbx+0x38]
    0x226d14b: mov    rdi,r13
    0x226d14e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d153: lea    rdi,[rbx+0x40]
    0x226d157: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226d15c: add    rbx,0x60
    0x226d160: mov    rdi,rbx
    0x226d163: pop    rbx
    0x226d164: pop    r12
    0x226d166: pop    r13
    0x226d168: pop    r14
    0x226d16a: pop    r15
    0x226d16c: jmp    1fa6a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>::DefinitionReferenceCollection()@plt>
    0x226d171: mov    r12,rax
    0x226d174: mov    rdi,r13
    0x226d177: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d17c: jmp    226d181
    0x226d17e: mov    r12,rax
    0x226d181: mov    rdi,r15
    0x226d184: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d189: jmp    226d18e
    0x226d18b: mov    r12,rax
    0x226d18e: mov    rdi,r14
    0x226d191: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d196: jmp    226d19b
    0x226d198: mov    r12,rax
    0x226d19b: mov    rdi,rbx
    0x226d19e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226d1a3: mov    rdi,r12
    0x226d1a6: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226d110);
}

// XP2 pending 0x226d1b0
void Route::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226d1b0: mov    DWORD PTR [rdi+0x10],esi
    0x226d1b3: ret
    */
    xp2::unimplemented(0x226d1b0);
}

// XP2 pending 0x226d1c0
void Route::SetMovementCost(float movementCost) {
    /* XP2 assembly
    0x226d1c0: movss  DWORD PTR [rdi+0x20],xmm0
    0x226d1c5: ret
    */
    xp2::unimplemented(0x226d1c0);
}

// XP2 pending 0x226d1d0
void Route::SetIsPlacementRequiresOwnedTile(bool placementRequiresOwnedTile) {
    /* XP2 assembly
    0x226d1d0: mov    al,BYTE PTR [rdi+0x50]
    0x226d1d3: and    al,0xfe
    0x226d1d5: or     al,sil
    0x226d1d8: mov    BYTE PTR [rdi+0x50],al
    0x226d1db: ret
    */
    xp2::unimplemented(0x226d1d0);
}

// XP2 pending 0x226d1e0
void Route::SetIsPlacementRequiresRoutePresent(bool placementRequiresRoutePresent) {
    /* XP2 assembly
    0x226d1e0: mov    al,BYTE PTR [rdi+0x50]
    0x226d1e3: add    sil,sil
    0x226d1e6: and    al,0xfd
    0x226d1e8: or     al,sil
    0x226d1eb: mov    BYTE PTR [rdi+0x50],al
    0x226d1ee: ret
    */
    xp2::unimplemented(0x226d1e0);
}

// XP2 pending 0x226d1f0
void Route::SetPlacementValue(int32_t placementValue) {
    /* XP2 assembly
    0x226d1f0: mov    DWORD PTR [rdi+0x1c],esi
    0x226d1f3: ret
    */
    xp2::unimplemented(0x226d1f0);
}

// XP2 pending 0x226d200
void Route::SetIsSupportsBridges(bool supportsBridges) {
    /* XP2 assembly
    0x226d200: mov    al,BYTE PTR [rdi+0x50]
    0x226d203: shl    sil,0x2
    0x226d207: and    al,0xfb
    0x226d209: or     al,sil
    0x226d20c: mov    BYTE PTR [rdi+0x50],al
    0x226d20f: ret
    */
    xp2::unimplemented(0x226d200);
}

// XP2 pending 0x227ffe0
// XP2 pending 0x2280030
Route::~Route() {
    /* XP2 assembly
    0x227ffe0: push   rbx
    0x227ffe1: mov    rbx,rdi
    0x227ffe4: mov    rax,QWORD PTR [rip+0x189bc5d]        # 3b1bc48 <vtable for GameCore::Definition::Route+0xf48a0>
    0x227ffeb: add    rax,0x10
    0x227ffef: mov    QWORD PTR [rbx],rax
    0x227fff2: lea    rdi,[rbx+0x60]
    0x227fff6: call   1fa8250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>::~DefinitionReferenceCollection()@plt>
    0x227fffb: lea    rdi,[rbx+0x40]
    0x227ffff: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280004: lea    rdi,[rbx+0x38]
    0x2280008: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228000d: lea    rdi,[rbx+0x30]
    0x2280011: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280016: lea    rdi,[rbx+0x28]
    0x228001a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228001f: mov    rdi,rbx
    0x2280022: pop    rbx
    0x2280023: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280030: push   rbx
    0x2280031: mov    rbx,rdi
    0x2280034: call   1eead10 <GameCore::Definition::Route::~Route()@plt>
    0x2280039: mov    rdi,rbx
    0x228003c: pop    rbx
    0x228003d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227ffe0);
}

// XP2 pending 0x2300a70
void Route::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2300a70: mov    DWORD PTR [rdi+0x14],esi
    0x2300a73: ret
    */
    xp2::unimplemented(0x2300a70);
}

// XP2 pending 0x231e0a0
void Route::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e0a0: push   r14
    0x231e0a2: push   rbx
    0x231e0a3: push   rax
    0x231e0a4: mov    r14,rsi
    0x231e0a7: mov    rbx,rdi
    0x231e0aa: call   1e52b20 <GameCore::Definition::Route::GetTypeName() const@plt>
    0x231e0af: mov    rdi,rbx
    0x231e0b2: mov    rsi,r14
    0x231e0b5: mov    rdx,rax
    0x231e0b8: add    rsp,0x8
    0x231e0bc: pop    rbx
    0x231e0bd: pop    r14
    0x231e0bf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231e0a0);
}

// XP2 pending 0x23205f0
int32_t Route::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23205f0: mov    eax,DWORD PTR [rdi+0x10]
    0x23205f3: ret
    */
    xp2::unimplemented(0x23205f0);
}

// XP2 pending 0x2320610
void Route::SetPrereqEraReference(const GameCore::Definition::Era * prereqEraReference) {
    /* XP2 assembly
    0x2320610: mov    QWORD PTR [rdi+0x58],rsi
    0x2320614: ret
    */
    xp2::unimplemented(0x2320610);
}

// XP2 pending 0x2320900
void Route::SetValidBuildUnits(GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits) {
    /* XP2 assembly
    0x2320900: add    rdi,0x60
    0x2320904: jmp    1f176c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Route_ValidBuildUnit>&&)@plt>
    */
    xp2::unimplemented(0x2320900);
}

// XP2 pending 0x295bdd0
const char * Route::GetName() const {
    /* XP2 assembly
    0x295bdd0: add    rdi,0x30
    0x295bdd4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x295bdd0);
}

} // namespace xp2::GameCore::Definition
