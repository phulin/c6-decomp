#include "GameCore/Definition/diplomatic_action_xp2.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f2fe0
void DiplomaticAction_XP2::SetDiplomaticActionType(const char* diplomaticActionType) {
    m_DiplomaticActionType = diplomaticActionType ? diplomaticActionType : "";
    m_DiplomaticActionTypeHash = diplomaticActionType ? c6::initialization::MakeHash(diplomaticActionType) : 0;
}

// Linux XP2 RVA 0x21f3020
void DiplomaticAction_XP2::SetPromiseType(const char* promiseType) {
    if (promiseType) m_PromiseType = promiseType;
    else m_PromiseType.reset();
    m_PromiseTypeHash = promiseType ? c6::initialization::MakeHash(promiseType) : 0;
}

// Linux XP2 RVA 0x21f30a0
void DiplomaticAction_XP2::SetRequiredPromise(const char* requiredPromise) {
    if (requiredPromise) m_RequiredPromise = requiredPromise;
    else m_RequiredPromise.reset();
    m_RequiredPromiseHash = requiredPromise ? c6::initialization::MakeHash(requiredPromise) : 0;
}

// XP2 pending 0x222c580
void DiplomaticAction_XP2::Construct() {
    /* XP2 assembly
    0x222c580: push   r15
    0x222c582: push   r14
    0x222c584: push   r12
    0x222c586: push   rbx
    0x222c587: push   rax
    0x222c588: mov    rbx,rdi
    0x222c58b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222c590: mov    rax,QWORD PTR [rip+0x18ec2f9]        # 3b18890 <vtable for GameCore::Definition::DiplomaticAction_XP2+0xf4328>
    0x222c597: add    rax,0x10
    0x222c59b: mov    QWORD PTR [rbx],rax
    0x222c59e: lea    r14,[rbx+0x38]
    0x222c5a2: mov    rdi,r14
    0x222c5a5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222c5aa: lea    r12,[rbx+0x40]
    0x222c5ae: mov    rdi,r12
    0x222c5b1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c5b6: lea    rdi,[rbx+0x50]
    0x222c5ba: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222c5bf: add    rsp,0x8
    0x222c5c3: pop    rbx
    0x222c5c4: pop    r12
    0x222c5c6: pop    r14
    0x222c5c8: pop    r15
    0x222c5ca: ret
    0x222c5cb: mov    r15,rax
    0x222c5ce: mov    rdi,r12
    0x222c5d1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222c5d6: jmp    222c5db
    0x222c5d8: mov    r15,rax
    0x222c5db: mov    rdi,r14
    0x222c5de: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222c5e3: jmp    222c5e8
    0x222c5e5: mov    r15,rax
    0x222c5e8: mov    rdi,rbx
    0x222c5eb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222c5f0: mov    rdi,r15
    0x222c5f3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x222c580);
}

// XP2 pending 0x227a780
// XP2 pending 0x227a7c0
void DiplomaticAction_XP2::Destruct() {
    /* XP2 assembly
    0x227a780: push   rbx
    0x227a781: mov    rbx,rdi
    0x227a784: mov    rax,QWORD PTR [rip+0x189e105]        # 3b18890 <vtable for GameCore::Definition::DiplomaticAction_XP2+0xf4328>
    0x227a78b: add    rax,0x10
    0x227a78f: mov    QWORD PTR [rbx],rax
    0x227a792: lea    rdi,[rbx+0x50]
    0x227a796: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a79b: lea    rdi,[rbx+0x40]
    0x227a79f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227a7a4: lea    rdi,[rbx+0x38]
    0x227a7a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227a7ad: mov    rdi,rbx
    0x227a7b0: pop    rbx
    0x227a7b1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227a7c0: push   rbx
    0x227a7c1: mov    rbx,rdi
    0x227a7c4: call   1f0cd50 <GameCore::Definition::DiplomaticAction_XP2::~DiplomaticAction_XP2()@plt>
    0x227a7c9: mov    rdi,rbx
    0x227a7cc: pop    rbx
    0x227a7cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227a780);
}

// XP2 pending 0x231b860
void DiplomaticAction_XP2::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231b860: push   r14
    0x231b862: push   rbx
    0x231b863: push   rax
    0x231b864: mov    r14,rsi
    0x231b867: mov    rbx,rdi
    0x231b86a: call   1f3fcf0 <GameCore::Definition::DiplomaticAction_XP2::GetTypeName() const@plt>
    0x231b86f: mov    rdi,rbx
    0x231b872: mov    rsi,r14
    0x231b875: mov    rdx,rax
    0x231b878: add    rsp,0x8
    0x231b87c: pop    rbx
    0x231b87d: pop    r14
    0x231b87f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231b860);
}

// Linux XP2 RVA 0x231b890
const char* DiplomaticAction_XP2::GetTypeName() const {
    return m_DiplomaticActionType.c_str();
}

} // namespace GameCore::Definition
