#include "GameCore/Definition/ai_operation_type.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8bf0
void AiOperationType::SetOperationType(const char* operationType) {
    m_OperationType = operationType ? operationType : "";
    m_OperationTypeHash = operationType ? c6::initialization::MakeHash(operationType) : 0;
}

// XP2 pending 0x22217b0
void AiOperationType::Construct() {
    /* XP2 assembly
    0x22217b0: push   r14
    0x22217b2: push   rbx
    0x22217b3: push   rax
    0x22217b4: mov    rbx,rdi
    0x22217b7: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22217bc: mov    rax,QWORD PTR [rip+0x18f13ad]        # 3b12b70 <vtable for GameCore::Definition::AiOperationType+0xef588>
    0x22217c3: add    rax,0x10
    0x22217c7: mov    QWORD PTR [rbx],rax
    0x22217ca: lea    rdi,[rbx+0x20]
    0x22217ce: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22217d3: add    rsp,0x8
    0x22217d7: pop    rbx
    0x22217d8: pop    r14
    0x22217da: ret
    0x22217db: mov    r14,rax
    0x22217de: mov    rdi,rbx
    0x22217e1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22217e6: mov    rdi,r14
    0x22217e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22217b0);
}

// XP2 pending 0x22784c0
// XP2 pending 0x22784f0
void AiOperationType::Destruct() {
    /* XP2 assembly
    0x22784c0: push   rbx
    0x22784c1: mov    rbx,rdi
    0x22784c4: mov    rax,QWORD PTR [rip+0x189a6a5]        # 3b12b70 <vtable for GameCore::Definition::AiOperationType+0xef588>
    0x22784cb: add    rax,0x10
    0x22784cf: mov    QWORD PTR [rbx],rax
    0x22784d2: lea    rdi,[rbx+0x20]
    0x22784d6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22784db: mov    rdi,rbx
    0x22784de: pop    rbx
    0x22784df: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22784f0: push   rbx
    0x22784f1: mov    rbx,rdi
    0x22784f4: call   1f0a570 <GameCore::Definition::AiOperationType::~AiOperationType()@plt>
    0x22784f9: mov    rdi,rbx
    0x22784fc: pop    rbx
    0x22784fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22784c0);
}

// XP2 pending 0x231aaf0
void AiOperationType::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231aaf0: push   r14
    0x231aaf2: push   rbx
    0x231aaf3: push   rax
    0x231aaf4: mov    r14,rsi
    0x231aaf7: mov    rbx,rdi
    0x231aafa: call   1e3df90 <GameCore::Definition::AiOperationType::GetTypeName() const@plt>
    0x231aaff: mov    rdi,rbx
    0x231ab02: mov    rsi,r14
    0x231ab05: mov    rdx,rax
    0x231ab08: add    rsp,0x8
    0x231ab0c: pop    rbx
    0x231ab0d: pop    r14
    0x231ab0f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231aaf0);
}

// Linux XP2 RVA 0x231ab20
const char* AiOperationType::GetTypeName() const {
    return m_OperationType.c_str();
}

} // namespace GameCore::Definition
