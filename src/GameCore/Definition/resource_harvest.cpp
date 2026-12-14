#include "GameCore/Definition/resource_harvest.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215dc0
void Resource_Harvest::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x2215e20
void Resource_Harvest::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
}

// Linux XP2 RVA 0x2215e40
void Resource_Harvest::SetYieldType(const char* yieldType) {
    m_YieldType = yieldType ? yieldType : "";
    m_YieldTypeHash = yieldType ? c6::initialization::MakeHash(yieldType) : 0;
}

// XP2 pending 0x226c960
void Resource_Harvest::Construct() {
    /* XP2 assembly
    0x226c960: push   r15
    0x226c962: push   r14
    0x226c964: push   r12
    0x226c966: push   rbx
    0x226c967: push   rax
    0x226c968: mov    rbx,rdi
    0x226c96b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c970: mov    rax,QWORD PTR [rip+0x18a8661]        # 3b14fd8 <vtable for GameCore::Definition::Resource_Harvest+0xeddb0>
    0x226c977: add    rax,0x10
    0x226c97b: mov    QWORD PTR [rbx],rax
    0x226c97e: lea    r14,[rbx+0x20]
    0x226c982: mov    rdi,r14
    0x226c985: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c98a: lea    r12,[rbx+0x28]
    0x226c98e: mov    rdi,r12
    0x226c991: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c996: lea    rdi,[rbx+0x30]
    0x226c99a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x226c99f: add    rsp,0x8
    0x226c9a3: pop    rbx
    0x226c9a4: pop    r12
    0x226c9a6: pop    r14
    0x226c9a8: pop    r15
    0x226c9aa: ret
    0x226c9ab: mov    r15,rax
    0x226c9ae: mov    rdi,r12
    0x226c9b1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226c9b6: jmp    226c9bb
    0x226c9b8: mov    r15,rax
    0x226c9bb: mov    rdi,r14
    0x226c9be: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226c9c3: jmp    226c9c8
    0x226c9c5: mov    r15,rax
    0x226c9c8: mov    rdi,rbx
    0x226c9cb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226c9d0: mov    rdi,r15
    0x226c9d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226c960);
}

// XP2 pending 0x227fe40
// XP2 pending 0x227fe80
void Resource_Harvest::Destruct() {
    /* XP2 assembly
    0x227fe40: push   rbx
    0x227fe41: mov    rbx,rdi
    0x227fe44: mov    rax,QWORD PTR [rip+0x189518d]        # 3b14fd8 <vtable for GameCore::Definition::Resource_Harvest+0xeddb0>
    0x227fe4b: add    rax,0x10
    0x227fe4f: mov    QWORD PTR [rbx],rax
    0x227fe52: lea    rdi,[rbx+0x30]
    0x227fe56: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227fe5b: lea    rdi,[rbx+0x28]
    0x227fe5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fe64: lea    rdi,[rbx+0x20]
    0x227fe68: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fe6d: mov    rdi,rbx
    0x227fe70: pop    rbx
    0x227fe71: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fe80: push   rbx
    0x227fe81: mov    rbx,rdi
    0x227fe84: call   1f9af30 <GameCore::Definition::Resource_Harvest::~Resource_Harvest()@plt>
    0x227fe89: mov    rdi,rbx
    0x227fe8c: pop    rbx
    0x227fe8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227fe40);
}

// XP2 pending 0x231dec0
void Resource_Harvest::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dec0: ret
    */
    ::xp2::unimplemented(0x231dec0);
}

} // namespace GameCore::Definition
