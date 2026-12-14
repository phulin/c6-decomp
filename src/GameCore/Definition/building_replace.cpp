#include "GameCore/Definition/building_replace.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ed920
void BuildingReplace::SetCivUniqueBuildingType(const char* civUniqueBuildingType) {
    m_CivUniqueBuildingType = civUniqueBuildingType ? civUniqueBuildingType : "";
    m_CivUniqueBuildingTypeHash = civUniqueBuildingType ? c6::initialization::MakeHash(civUniqueBuildingType) : 0;
}

// Linux XP2 RVA 0x21ed960
void BuildingReplace::SetReplacesBuildingType(const char* replacesBuildingType) {
    m_ReplacesBuildingType = replacesBuildingType ? replacesBuildingType : "";
}

// XP2 pending 0x2226c40
void BuildingReplace::Construct() {
    /* XP2 assembly
    0x2226c40: push   r15
    0x2226c42: push   r14
    0x2226c44: push   rbx
    0x2226c45: mov    rbx,rdi
    0x2226c48: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2226c4d: mov    rax,QWORD PTR [rip+0x18f403c]        # 3b1ac90 <vtable for GameCore::Definition::BuildingReplace+0xf70a8>
    0x2226c54: add    rax,0x10
    0x2226c58: mov    QWORD PTR [rbx],rax
    0x2226c5b: lea    r14,[rbx+0x20]
    0x2226c5f: mov    rdi,r14
    0x2226c62: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226c67: lea    rdi,[rbx+0x28]
    0x2226c6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226c70: pop    rbx
    0x2226c71: pop    r14
    0x2226c73: pop    r15
    0x2226c75: ret
    0x2226c76: mov    r15,rax
    0x2226c79: mov    rdi,r14
    0x2226c7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2226c81: jmp    2226c86
    0x2226c83: mov    r15,rax
    0x2226c86: mov    rdi,rbx
    0x2226c89: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2226c8e: mov    rdi,r15
    0x2226c91: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2226c40);
}

// XP2 pending 0x2279450
// XP2 pending 0x2279480
void BuildingReplace::Destruct() {
    /* XP2 assembly
    0x2279450: push   rbx
    0x2279451: mov    rbx,rdi
    0x2279454: mov    rax,QWORD PTR [rip+0x18a1835]        # 3b1ac90 <vtable for GameCore::Definition::BuildingReplace+0xf70a8>
    0x227945b: add    rax,0x10
    0x227945f: mov    QWORD PTR [rbx],rax
    0x2279462: lea    rdi,[rbx+0x28]
    0x2279466: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227946b: lea    rdi,[rbx+0x20]
    0x227946f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279474: mov    rdi,rbx
    0x2279477: pop    rbx
    0x2279478: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279480: push   rbx
    0x2279481: mov    rbx,rdi
    0x2279484: call   1f17110 <GameCore::Definition::BuildingReplace::~BuildingReplace()@plt>
    0x2279489: mov    rdi,rbx
    0x227948c: pop    rbx
    0x227948d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2279450);
}

// XP2 pending 0x231b170
void BuildingReplace::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b170: ret
    */
    ::xp2::unimplemented(0x231b170);
}

} // namespace GameCore::Definition
