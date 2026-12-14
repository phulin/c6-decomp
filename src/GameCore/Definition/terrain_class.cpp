#include "GameCore/Definition/terrain_class.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219e90
void TerrainClass::SetName(const char* name) {
    m_Name = name ? name : "";
    m_NameHash = name ? c6::initialization::MakeHash(name) : 0;
}

// Linux XP2 RVA 0x2219ed0
void TerrainClass::SetTerrainClassType(const char* terrainClassType) {
    m_TerrainClassType = terrainClassType ? terrainClassType : "";
    m_TerrainClassTypeHash = terrainClassType ? c6::initialization::MakeHash(terrainClassType) : 0;
}

// XP2 pending 0x2272630
void TerrainClass::Construct() {
    /* XP2 assembly
    0x2272630: push   r15
    0x2272632: push   r14
    0x2272634: push   rbx
    0x2272635: mov    rbx,rdi
    0x2272638: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227263d: mov    rax,QWORD PTR [rip+0x18a2384]        # 3b149c8 <vtable for GameCore::Definition::TerrainClass+0xece20>
    0x2272644: add    rax,0x10
    0x2272648: mov    QWORD PTR [rbx],rax
    0x227264b: lea    r14,[rbx+0x20]
    0x227264f: mov    rdi,r14
    0x2272652: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272657: lea    rdi,[rbx+0x28]
    0x227265b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2272660: add    rbx,0x30
    0x2272664: mov    rdi,rbx
    0x2272667: pop    rbx
    0x2272668: pop    r14
    0x227266a: pop    r15
    0x227266c: jmp    1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2272671: mov    r15,rax
    0x2272674: mov    rdi,r14
    0x2272677: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227267c: jmp    2272681
    0x227267e: mov    r15,rax
    0x2272681: mov    rdi,rbx
    0x2272684: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2272689: mov    rdi,r15
    0x227268c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2272630);
}

// XP2 pending 0x2280e20
// XP2 pending 0x2280e60
void TerrainClass::Destruct() {
    /* XP2 assembly
    0x2280e20: push   rbx
    0x2280e21: mov    rbx,rdi
    0x2280e24: mov    rax,QWORD PTR [rip+0x1893b9d]        # 3b149c8 <vtable for GameCore::Definition::TerrainClass+0xece20>
    0x2280e2b: add    rax,0x10
    0x2280e2f: mov    QWORD PTR [rbx],rax
    0x2280e32: lea    rdi,[rbx+0x30]
    0x2280e36: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x2280e3b: lea    rdi,[rbx+0x28]
    0x2280e3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280e44: lea    rdi,[rbx+0x20]
    0x2280e48: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280e4d: mov    rdi,rbx
    0x2280e50: pop    rbx
    0x2280e51: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280e60: push   rbx
    0x2280e61: mov    rbx,rdi
    0x2280e64: call   1ee60d0 <GameCore::Definition::TerrainClass::~TerrainClass()@plt>
    0x2280e69: mov    rdi,rbx
    0x2280e6c: pop    rbx
    0x2280e6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280e20);
}

// XP2 pending 0x231ea00
void TerrainClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ea00: push   r14
    0x231ea02: push   rbx
    0x231ea03: push   rax
    0x231ea04: mov    r14,rsi
    0x231ea07: mov    rbx,rdi
    0x231ea0a: call   1f163c0 <GameCore::Definition::TerrainClass::GetTypeName() const@plt>
    0x231ea0f: mov    rdi,rbx
    0x231ea12: mov    rsi,r14
    0x231ea15: mov    rdx,rax
    0x231ea18: add    rsp,0x8
    0x231ea1c: pop    rbx
    0x231ea1d: pop    r14
    0x231ea1f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ea00);
}

// Linux XP2 RVA 0x295bc90
const char* TerrainClass::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
