#include "GameCore/Definition/great_work_object_type.hpp"

namespace GameCore::Definition {

// XP2 pending 0x203b900
const GameCore::Definition::PseudoYield * GreatWorkObjectType::GetPseudoYieldReference() const {
    /* XP2 assembly
    0x203b900: mov    rax,QWORD PTR [rdi+0x58]
    0x203b904: ret
    */
    ::xp2::unimplemented(0x203b900);
}

// XP2 pending 0x21fda60
void GreatWorkObjectType::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    /* XP2 assembly
    0x21fda60: push   r14
    0x21fda62: push   rbx
    0x21fda63: push   rax
    0x21fda64: mov    rbx,rsi
    0x21fda67: mov    r14,rdi
    0x21fda6a: lea    rdi,[r14+0x20]
    0x21fda6e: test   rbx,rbx
    0x21fda71: je     21fda85
    0x21fda73: mov    rsi,rbx
    0x21fda76: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fda7b: mov    rdi,rbx
    0x21fda7e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fda83: jmp    21fda8c
    0x21fda85: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fda8a: xor    eax,eax
    0x21fda8c: mov    DWORD PTR [r14+0x18],eax
    0x21fda90: add    rsp,0x8
    0x21fda94: pop    rbx
    0x21fda95: pop    r14
    0x21fda97: ret
    */
    ::xp2::unimplemented(0x21fda60);
}

// XP2 pending 0x21fdaa0
void GreatWorkObjectType::SetIconString(const char * iconString) {
    /* XP2 assembly
    0x21fdaa0: add    rdi,0x28
    0x21fdaa4: test   rsi,rsi
    0x21fdaa7: je     21fdaae
    0x21fdaa9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fdaae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fdaa0);
}

// XP2 pending 0x21fdac0
void GreatWorkObjectType::SetName(const char * name) {
    /* XP2 assembly
    0x21fdac0: add    rdi,0x30
    0x21fdac4: test   rsi,rsi
    0x21fdac7: je     21fdace
    0x21fdac9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fdace: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fdac0);
}

// XP2 pending 0x21fdae0
void GreatWorkObjectType::SetPseudoYieldType(const char * pseudoYieldType) {
    /* XP2 assembly
    0x21fdae0: add    rdi,0x38
    0x21fdae4: test   rsi,rsi
    0x21fdae7: je     21fdaee
    0x21fdae9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fdaee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21fdae0);
}

// XP2 pending 0x2238f90
void GreatWorkObjectType::Construct() {
    /* XP2 assembly
    0x2238f90: push   r15
    0x2238f92: push   r14
    0x2238f94: push   r13
    0x2238f96: push   r12
    0x2238f98: push   rbx
    0x2238f99: mov    rbx,rdi
    0x2238f9c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2238fa1: mov    rax,QWORD PTR [rip+0x18e12c8]        # 3b1a270 <vtable for GameCore::Definition::GreatWorkObjectType+0xf4b48>
    0x2238fa8: add    rax,0x10
    0x2238fac: mov    QWORD PTR [rbx],rax
    0x2238faf: lea    r14,[rbx+0x20]
    0x2238fb3: mov    rdi,r14
    0x2238fb6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2238fbb: lea    r15,[rbx+0x28]
    0x2238fbf: mov    rdi,r15
    0x2238fc2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2238fc7: lea    r13,[rbx+0x30]
    0x2238fcb: mov    rdi,r13
    0x2238fce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2238fd3: lea    rdi,[rbx+0x38]
    0x2238fd7: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2238fdc: add    rbx,0x40
    0x2238fe0: mov    rdi,rbx
    0x2238fe3: pop    rbx
    0x2238fe4: pop    r12
    0x2238fe6: pop    r13
    0x2238fe8: pop    r14
    0x2238fea: pop    r15
    0x2238fec: jmp    1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x2238ff1: mov    r12,rax
    0x2238ff4: mov    rdi,r13
    0x2238ff7: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2238ffc: jmp    2239001
    0x2238ffe: mov    r12,rax
    0x2239001: mov    rdi,r15
    0x2239004: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239009: jmp    223900e
    0x223900b: mov    r12,rax
    0x223900e: mov    rdi,r14
    0x2239011: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239016: jmp    223901b
    0x2239018: mov    r12,rax
    0x223901b: mov    rdi,rbx
    0x223901e: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2239023: mov    rdi,r12
    0x2239026: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2238f90);
}

// XP2 pending 0x2239030
void GreatWorkObjectType::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2239030: mov    DWORD PTR [rdi+0x10],esi
    0x2239033: ret
    */
    ::xp2::unimplemented(0x2239030);
}

// XP2 pending 0x2239040
void GreatWorkObjectType::SetValue(int32_t value) {
    /* XP2 assembly
    0x2239040: mov    DWORD PTR [rdi+0x1c],esi
    0x2239043: ret
    */
    ::xp2::unimplemented(0x2239040);
}

// XP2 pending 0x227ced0
// XP2 pending 0x227cf20
void GreatWorkObjectType::Destruct() {
    /* XP2 assembly
    0x227ced0: push   rbx
    0x227ced1: mov    rbx,rdi
    0x227ced4: mov    rax,QWORD PTR [rip+0x189d395]        # 3b1a270 <vtable for GameCore::Definition::GreatWorkObjectType+0xf4b48>
    0x227cedb: add    rax,0x10
    0x227cedf: mov    QWORD PTR [rbx],rax
    0x227cee2: lea    rdi,[rbx+0x40]
    0x227cee6: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x227ceeb: lea    rdi,[rbx+0x38]
    0x227ceef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cef4: lea    rdi,[rbx+0x30]
    0x227cef8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cefd: lea    rdi,[rbx+0x28]
    0x227cf01: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cf06: lea    rdi,[rbx+0x20]
    0x227cf0a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227cf0f: mov    rdi,rbx
    0x227cf12: pop    rbx
    0x227cf13: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227cf20: push   rbx
    0x227cf21: mov    rbx,rdi
    0x227cf24: call   1f4afd0 <GameCore::Definition::GreatWorkObjectType::~GreatWorkObjectType()@plt>
    0x227cf29: mov    rdi,rbx
    0x227cf2c: pop    rbx
    0x227cf2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ced0);
}

// XP2 pending 0x2287770
int32_t GreatWorkObjectType::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2287770: mov    eax,DWORD PTR [rdi+0x10]
    0x2287773: ret
    */
    ::xp2::unimplemented(0x2287770);
}

// XP2 pending 0x22968c0
void GreatWorkObjectType::SetBuildingCollection(GameCore::Definition::BuildingReferenceCollection && buildingCollection) {
    /* XP2 assembly
    0x22968c0: add    rdi,0x40
    0x22968c4: jmp    1e12350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    ::xp2::unimplemented(0x22968c0);
}

// XP2 pending 0x22968f0
void GreatWorkObjectType::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    /* XP2 assembly
    0x22968f0: mov    QWORD PTR [rdi+0x58],rsi
    0x22968f4: ret
    */
    ::xp2::unimplemented(0x22968f0);
}

// XP2 pending 0x22da9d0
void GreatWorkObjectType::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22da9d0: mov    DWORD PTR [rdi+0x14],esi
    0x22da9d3: ret
    */
    ::xp2::unimplemented(0x22da9d0);
}

// XP2 pending 0x231c890
void GreatWorkObjectType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c890: push   r14
    0x231c892: push   rbx
    0x231c893: push   rax
    0x231c894: mov    r14,rsi
    0x231c897: mov    rbx,rdi
    0x231c89a: call   1eda950 <GameCore::Definition::GreatWorkObjectType::GetTypeName() const@plt>
    0x231c89f: mov    rdi,rbx
    0x231c8a2: mov    rsi,r14
    0x231c8a5: mov    rdx,rax
    0x231c8a8: add    rsp,0x8
    0x231c8ac: pop    rbx
    0x231c8ad: pop    r14
    0x231c8af: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c890);
}

} // namespace GameCore::Definition
