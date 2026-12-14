#include "GameCore/Definition/resource_condition.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215980
void Resource_Condition::SetResourceType(const char* resourceType) {
    m_ResourceType = resourceType ? resourceType : "";
    m_ResourceTypeHash = resourceType ? c6::initialization::MakeHash(resourceType) : 0;
}

// XP2 pending 0x226c4b0
void Resource_Condition::Construct() {
    /* XP2 assembly
    0x226c4b0: push   r14
    0x226c4b2: push   rbx
    0x226c4b3: push   rax
    0x226c4b4: mov    rbx,rdi
    0x226c4b7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226c4bc: mov    rax,QWORD PTR [rip+0x189ba1d]        # 3b07ee0 <vtable for GameCore::Definition::Resource_Condition+0xe0d78>
    0x226c4c3: add    rax,0x10
    0x226c4c7: mov    QWORD PTR [rbx],rax
    0x226c4ca: lea    rdi,[rbx+0x20]
    0x226c4ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226c4d3: add    rsp,0x8
    0x226c4d7: pop    rbx
    0x226c4d8: pop    r14
    0x226c4da: ret
    0x226c4db: mov    r14,rax
    0x226c4de: mov    rdi,rbx
    0x226c4e1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226c4e6: mov    rdi,r14
    0x226c4e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x226c4b0);
}

// XP2 pending 0x227fd80
// XP2 pending 0x227fdb0
void Resource_Condition::Destruct() {
    /* XP2 assembly
    0x227fd80: push   rbx
    0x227fd81: mov    rbx,rdi
    0x227fd84: mov    rax,QWORD PTR [rip+0x1888155]        # 3b07ee0 <vtable for GameCore::Definition::Resource_Condition+0xe0d78>
    0x227fd8b: add    rax,0x10
    0x227fd8f: mov    QWORD PTR [rbx],rax
    0x227fd92: lea    rdi,[rbx+0x20]
    0x227fd96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227fd9b: mov    rdi,rbx
    0x227fd9e: pop    rbx
    0x227fd9f: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227fdb0: push   rbx
    0x227fdb1: mov    rbx,rdi
    0x227fdb4: call   1ecf730 <GameCore::Definition::Resource_Condition::~Resource_Condition()@plt>
    0x227fdb9: mov    rdi,rbx
    0x227fdbc: pop    rbx
    0x227fdbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227fd80);
}

// XP2 pending 0x231ddd0
void Resource_Condition::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ddd0: push   r14
    0x231ddd2: push   rbx
    0x231ddd3: push   rax
    0x231ddd4: mov    r14,rsi
    0x231ddd7: mov    rbx,rdi
    0x231ddda: call   1ee9c80 <GameCore::Definition::Resource_Condition::GetTypeName() const@plt>
    0x231dddf: mov    rdi,rbx
    0x231dde2: mov    rsi,r14
    0x231dde5: mov    rdx,rax
    0x231dde8: add    rsp,0x8
    0x231ddec: pop    rbx
    0x231dded: pop    r14
    0x231ddef: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ddd0);
}

// Linux XP2 RVA 0x231de00
const char* Resource_Condition::GetTypeName() const {
    return m_ResourceType.c_str();
}

} // namespace GameCore::Definition
