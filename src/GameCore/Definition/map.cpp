#include "GameCore/Definition/map.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2201e50
void Map::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x2201eb0
void Map::SetMapSizeType(const char* mapSizeType) {
    m_MapSizeType = mapSizeType ? mapSizeType : "";
    m_MapSizeTypeHash = mapSizeType ? c6::initialization::MakeHash(mapSizeType) : 0;
}

// Linux XP2 RVA 0x2201ef0
void Map::SetName(const char* name) {
    m_Name = name ? name : "";
}

// XP2 pending 0x223e600
void Map::Construct() {
    /* XP2 assembly
    0x223e600: push   r15
    0x223e602: push   r14
    0x223e604: push   r12
    0x223e606: push   rbx
    0x223e607: push   rax
    0x223e608: mov    rbx,rdi
    0x223e60b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e610: mov    rax,QWORD PTR [rip+0x18d2201]        # 3b10818 <vtable for GameCore::Definition::Map+0xea8f0>
    0x223e617: add    rax,0x10
    0x223e61b: mov    QWORD PTR [rbx],rax
    0x223e61e: lea    r14,[rbx+0x60]
    0x223e622: mov    rdi,r14
    0x223e625: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e62a: lea    r12,[rbx+0x68]
    0x223e62e: mov    rdi,r12
    0x223e631: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e636: lea    rdi,[rbx+0x70]
    0x223e63a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223e63f: sub    rbx,0xffffffffffffff80
    0x223e643: mov    rdi,rbx
    0x223e646: add    rsp,0x8
    0x223e64a: pop    rbx
    0x223e64b: pop    r12
    0x223e64d: pop    r14
    0x223e64f: pop    r15
    0x223e651: jmp    1eddd90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::DefinitionReferenceCollection()@plt>
    0x223e656: mov    r15,rax
    0x223e659: mov    rdi,r12
    0x223e65c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e661: jmp    223e666
    0x223e663: mov    r15,rax
    0x223e666: mov    rdi,r14
    0x223e669: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e66e: jmp    223e673
    0x223e670: mov    r15,rax
    0x223e673: mov    rdi,rbx
    0x223e676: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e67b: mov    rdi,r15
    0x223e67e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223e600);
}

// XP2 pending 0x227dda0
// XP2 pending 0x227dde0
void Map::Destruct() {
    /* XP2 assembly
    0x227dda0: push   rbx
    0x227dda1: mov    rbx,rdi
    0x227dda4: mov    rax,QWORD PTR [rip+0x1892a6d]        # 3b10818 <vtable for GameCore::Definition::Map+0xea8f0>
    0x227ddab: add    rax,0x10
    0x227ddaf: mov    QWORD PTR [rbx],rax
    0x227ddb2: sub    rdi,0xffffffffffffff80
    0x227ddb6: call   1e93ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Map_GreatPersonClass>::~DefinitionReferenceCollection()@plt>
    0x227ddbb: lea    rdi,[rbx+0x70]
    0x227ddbf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ddc4: lea    rdi,[rbx+0x68]
    0x227ddc8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ddcd: lea    rdi,[rbx+0x60]
    0x227ddd1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ddd6: mov    rdi,rbx
    0x227ddd9: pop    rbx
    0x227ddda: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227dde0: push   rbx
    0x227dde1: mov    rbx,rdi
    0x227dde4: call   1f200f0 <GameCore::Definition::Map::~Map()@plt>
    0x227dde9: mov    rdi,rbx
    0x227ddec: pop    rbx
    0x227dded: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227dda0);
}

// XP2 pending 0x231cdd0
void Map::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cdd0: push   r14
    0x231cdd2: push   rbx
    0x231cdd3: push   rax
    0x231cdd4: mov    r14,rsi
    0x231cdd7: mov    rbx,rdi
    0x231cdda: call   1eb5150 <GameCore::Definition::Map::GetTypeName() const@plt>
    0x231cddf: mov    rdi,rbx
    0x231cde2: mov    rsi,r14
    0x231cde5: mov    rdx,rax
    0x231cde8: add    rsp,0x8
    0x231cdec: pop    rbx
    0x231cded: pop    r14
    0x231cdef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231cdd0);
}

// Linux XP2 RVA 0x231ce00
const char* Map::GetTypeName() const {
    return m_MapSizeType.c_str();
}

// Linux XP2 RVA 0x2907330
const char* Map::GetMapSizeType() const {
    return m_MapSizeType.c_str();
}

// Linux XP2 RVA 0x295bce0
const char* Map::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
