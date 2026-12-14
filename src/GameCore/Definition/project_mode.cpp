#include "GameCore/Definition/project_mode.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2206b60
void Project_MODE::SetPrereqImprovement(const char* prereqImprovement) {
    if (prereqImprovement) m_PrereqImprovement = prereqImprovement;
    else m_PrereqImprovement.reset();
    m_PrereqImprovementHash = prereqImprovement ? c6::initialization::MakeHash(prereqImprovement) : 0;
}

// Linux XP2 RVA 0x2206be0
void Project_MODE::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
    m_ProjectTypeHash = projectType ? c6::initialization::MakeHash(projectType) : 0;
}

// Linux XP2 RVA 0x2206c20
void Project_MODE::SetResourceType(const char* resourceType) {
    if (resourceType) m_ResourceType = resourceType;
    else m_ResourceType.reset();
    m_ResourceTypeHash = resourceType ? c6::initialization::MakeHash(resourceType) : 0;
}

// XP2 pending 0x2243500
void Project_MODE::Construct() {
    /* XP2 assembly
    0x2243500: push   r15
    0x2243502: push   r14
    0x2243504: push   r12
    0x2243506: push   rbx
    0x2243507: push   rax
    0x2243508: mov    rbx,rdi
    0x224350b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2243510: mov    rax,QWORD PTR [rip+0x18dcad9]        # 3b1fff0 <vtable for GameCore::Definition::Project_MODE+0xf9708>
    0x2243517: add    rax,0x10
    0x224351b: mov    QWORD PTR [rbx],rax
    0x224351e: lea    r14,[rbx+0x28]
    0x2243522: mov    rdi,r14
    0x2243525: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224352a: lea    r12,[rbx+0x30]
    0x224352e: mov    rdi,r12
    0x2243531: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2243536: lea    rdi,[rbx+0x40]
    0x224353a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224353f: add    rsp,0x8
    0x2243543: pop    rbx
    0x2243544: pop    r12
    0x2243546: pop    r14
    0x2243548: pop    r15
    0x224354a: ret
    0x224354b: mov    r15,rax
    0x224354e: mov    rdi,r12
    0x2243551: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2243556: jmp    224355b
    0x2243558: mov    r15,rax
    0x224355b: mov    rdi,r14
    0x224355e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2243563: jmp    2243568
    0x2243565: mov    r15,rax
    0x2243568: mov    rdi,rbx
    0x224356b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2243570: mov    rdi,r15
    0x2243573: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2243500);
}

// XP2 pending 0x227ed50
// XP2 pending 0x227ed90
void Project_MODE::Destruct() {
    /* XP2 assembly
    0x227ed50: push   rbx
    0x227ed51: mov    rbx,rdi
    0x227ed54: mov    rax,QWORD PTR [rip+0x18a1295]        # 3b1fff0 <vtable for GameCore::Definition::Project_MODE+0xf9708>
    0x227ed5b: add    rax,0x10
    0x227ed5f: mov    QWORD PTR [rbx],rax
    0x227ed62: lea    rdi,[rbx+0x40]
    0x227ed66: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ed6b: lea    rdi,[rbx+0x30]
    0x227ed6f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ed74: lea    rdi,[rbx+0x28]
    0x227ed78: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ed7d: mov    rdi,rbx
    0x227ed80: pop    rbx
    0x227ed81: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ed90: push   rbx
    0x227ed91: mov    rbx,rdi
    0x227ed94: call   1f7a250 <GameCore::Definition::Project_MODE::~Project_MODE()@plt>
    0x227ed99: mov    rdi,rbx
    0x227ed9c: pop    rbx
    0x227ed9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ed50);
}

// XP2 pending 0x231d5d0
void Project_MODE::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d5d0: push   r14
    0x231d5d2: push   rbx
    0x231d5d3: push   rax
    0x231d5d4: mov    r14,rsi
    0x231d5d7: mov    rbx,rdi
    0x231d5da: call   1f6ecb0 <GameCore::Definition::Project_MODE::GetTypeName() const@plt>
    0x231d5df: mov    rdi,rbx
    0x231d5e2: mov    rsi,r14
    0x231d5e5: mov    rdx,rax
    0x231d5e8: add    rsp,0x8
    0x231d5ec: pop    rbx
    0x231d5ed: pop    r14
    0x231d5ef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d5d0);
}

// Linux XP2 RVA 0x231d600
const char* Project_MODE::GetTypeName() const {
    return m_ProjectType.c_str();
}

} // namespace GameCore::Definition
