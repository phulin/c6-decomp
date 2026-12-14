#include "GameCore/Definition/adjacency_yield_change.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e7550
void Adjacency_YieldChange::SetAdjacentDistrict(const char* adjacentDistrict) {
    if (adjacentDistrict) m_AdjacentDistrict = adjacentDistrict;
    else m_AdjacentDistrict.reset();
}

// Linux XP2 RVA 0x21e75b0
void Adjacency_YieldChange::SetAdjacentFeature(const char* adjacentFeature) {
    if (adjacentFeature) m_AdjacentFeature = adjacentFeature;
    else m_AdjacentFeature.reset();
}

// Linux XP2 RVA 0x21e7610
void Adjacency_YieldChange::SetAdjacentImprovement(const char* adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.reset();
}

// Linux XP2 RVA 0x21e7670
void Adjacency_YieldChange::SetAdjacentResourceClass(const char* adjacentResourceClass) {
    m_AdjacentResourceClass = adjacentResourceClass ? adjacentResourceClass : "";
}

// Linux XP2 RVA 0x21e7690
void Adjacency_YieldChange::SetAdjacentTerrain(const char* adjacentTerrain) {
    if (adjacentTerrain) m_AdjacentTerrain = adjacentTerrain;
    else m_AdjacentTerrain.reset();
}

// Linux XP2 RVA 0x21e76f0
void Adjacency_YieldChange::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21e7710
void Adjacency_YieldChange::SetID(const char* iD) {
    m_ID = iD ? iD : "";
}

// Linux XP2 RVA 0x21e7730
void Adjacency_YieldChange::SetObsoleteCivic(const char* obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.reset();
}

// Linux XP2 RVA 0x21e7790
void Adjacency_YieldChange::SetObsoleteTech(const char* obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.reset();
}

// Linux XP2 RVA 0x21e7800
void Adjacency_YieldChange::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21e7870
void Adjacency_YieldChange::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21e78e0
void Adjacency_YieldChange::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
}

// XP2 pending 0x221f9f0
void Adjacency_YieldChange::Construct() {
    /* XP2 assembly
    0x221f9f0: push   rbp
    0x221f9f1: push   r15
    0x221f9f3: push   r14
    0x221f9f5: push   r13
    0x221f9f7: push   r12
    0x221f9f9: push   rbx
    0x221f9fa: sub    rsp,0x38
    0x221f9fe: mov    r12,rdi
    0x221fa01: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x221fa06: mov    rax,QWORD PTR [rip+0x18f0d13]        # 3b10720 <vtable for GameCore::Definition::Adjacency_YieldChange+0xed378>
    0x221fa0d: add    rax,0x10
    0x221fa11: mov    QWORD PTR [r12],rax
    0x221fa15: lea    rbp,[r12+0x20]
    0x221fa1a: mov    rdi,rbp
    0x221fa1d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x221fa22: lea    r15,[r12+0x28]
    0x221fa27: mov    rdi,r15
    0x221fa2a: mov    QWORD PTR [rsp+0x30],rbp
    0x221fa2f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x221fa34: lea    r13,[r12+0x30]
    0x221fa39: mov    rdi,r13
    0x221fa3c: mov    QWORD PTR [rsp+0x28],r15
    0x221fa41: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x221fa46: lea    rbx,[r12+0x38]
    0x221fa4b: mov    rdi,rbx
    0x221fa4e: mov    QWORD PTR [rsp+0x20],r13
    0x221fa53: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x221fa58: lea    r14,[r12+0x40]
    0x221fa5d: mov    rdi,r14
    0x221fa60: mov    QWORD PTR [rsp+0x18],rbx
    0x221fa65: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fa6a: lea    rbp,[r12+0x50]
    0x221fa6f: mov    rdi,rbp
    0x221fa72: mov    QWORD PTR [rsp+0x10],r14
    0x221fa77: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fa7c: lea    rbx,[r12+0x60]
    0x221fa81: mov    rdi,rbx
    0x221fa84: mov    QWORD PTR [rsp+0x8],rbp
    0x221fa89: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fa8e: mov    QWORD PTR [rsp],rbx
    0x221fa92: lea    rbx,[r12+0x70]
    0x221fa97: mov    rdi,rbx
    0x221fa9a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fa9f: mov    r13,r12
    0x221faa2: sub    r13,0xffffffffffffff80
    0x221faa6: mov    rdi,r13
    0x221faa9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221faae: lea    rbp,[r12+0x90]
    0x221fab6: mov    rdi,rbp
    0x221fab9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fabe: lea    r14,[r12+0xa0]
    0x221fac6: mov    rdi,r14
    0x221fac9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221face: lea    rdi,[r12+0xb0]
    0x221fad6: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x221fadb: add    rsp,0x38
    0x221fadf: pop    rbx
    0x221fae0: pop    r12
    0x221fae2: pop    r13
    0x221fae4: pop    r14
    0x221fae6: pop    r15
    0x221fae8: pop    rbp
    0x221fae9: ret
    0x221faea: mov    r15,rax
    0x221faed: mov    rdi,r14
    0x221faf0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221faf5: jmp    221fafa
    0x221faf7: mov    r15,rax
    0x221fafa: mov    rdi,rbp
    0x221fafd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb02: jmp    221fb07
    0x221fb04: mov    r15,rax
    0x221fb07: mov    rdi,r13
    0x221fb0a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb0f: jmp    221fb14
    0x221fb11: mov    r15,rax
    0x221fb14: mov    rdi,rbx
    0x221fb17: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb1c: jmp    221fb21
    0x221fb1e: mov    r15,rax
    0x221fb21: mov    rdi,QWORD PTR [rsp]
    0x221fb25: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb2a: mov    rdi,QWORD PTR [rsp+0x8]
    0x221fb2f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb34: mov    rdi,QWORD PTR [rsp+0x10]
    0x221fb39: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x221fb3e: mov    rdi,QWORD PTR [rsp+0x18]
    0x221fb43: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221fb48: mov    rdi,QWORD PTR [rsp+0x20]
    0x221fb4d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221fb52: mov    rdi,QWORD PTR [rsp+0x28]
    0x221fb57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221fb5c: mov    rdi,QWORD PTR [rsp+0x30]
    0x221fb61: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x221fb66: mov    rdi,r12
    0x221fb69: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x221fb6e: mov    rdi,r15
    0x221fb71: call   1f76d40 <_Unwind_Resume@plt>
    0x221fb76: mov    r15,rax
    0x221fb79: jmp    221fb2a
    0x221fb7b: mov    r15,rax
    0x221fb7e: jmp    221fb34
    0x221fb80: mov    r15,rax
    0x221fb83: jmp    221fb3e
    0x221fb85: mov    r15,rax
    0x221fb88: jmp    221fb48
    0x221fb8a: mov    r15,rax
    0x221fb8d: jmp    221fb52
    0x221fb8f: mov    r15,rax
    0x221fb92: jmp    221fb5c
    0x221fb94: mov    r15,rax
    0x221fb97: jmp    221fb66
    */
    ::xp2::unimplemented(0x221f9f0);
}

// Linux XP2 RVA 0x221fba0
void Adjacency_YieldChange::SetDatabaseRowId(int32_t rowId) {
    m_DatabaseRowId = rowId;
}

// XP2 pending 0x2278030
// XP2 pending 0x22780d0
void Adjacency_YieldChange::Destruct() {
    /* XP2 assembly
    0x2278030: push   rbx
    0x2278031: mov    rbx,rdi
    0x2278034: mov    rax,QWORD PTR [rip+0x18986e5]        # 3b10720 <vtable for GameCore::Definition::Adjacency_YieldChange+0xed378>
    0x227803b: add    rax,0x10
    0x227803f: mov    QWORD PTR [rbx],rax
    0x2278042: lea    rdi,[rbx+0xb0]
    0x2278049: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227804e: lea    rdi,[rbx+0xa0]
    0x2278055: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227805a: lea    rdi,[rbx+0x90]
    0x2278061: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278066: mov    rdi,rbx
    0x2278069: sub    rdi,0xffffffffffffff80
    0x227806d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278072: lea    rdi,[rbx+0x70]
    0x2278076: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227807b: lea    rdi,[rbx+0x60]
    0x227807f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278084: lea    rdi,[rbx+0x50]
    0x2278088: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227808d: lea    rdi,[rbx+0x40]
    0x2278091: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278096: lea    rdi,[rbx+0x38]
    0x227809a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227809f: lea    rdi,[rbx+0x30]
    0x22780a3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22780a8: lea    rdi,[rbx+0x28]
    0x22780ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22780b1: lea    rdi,[rbx+0x20]
    0x22780b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22780ba: mov    rdi,rbx
    0x22780bd: pop    rbx
    0x22780be: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22780d0: push   rbx
    0x22780d1: mov    rbx,rdi
    0x22780d4: call   1f35ed0 <GameCore::Definition::Adjacency_YieldChange::~Adjacency_YieldChange()@plt>
    0x22780d9: mov    rdi,rbx
    0x22780dc: pop    rbx
    0x22780dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278030);
}

// Linux XP2 RVA 0x2281f40
int32_t Adjacency_YieldChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2281f60
void Adjacency_YieldChange::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    m_DistrictReference = districtReference;
}

// XP2 pending 0x231a970
void Adjacency_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231a970: ret
    */
    ::xp2::unimplemented(0x231a970);
}

// Linux XP2 RVA 0x2a41420
const char* Adjacency_YieldChange::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition
