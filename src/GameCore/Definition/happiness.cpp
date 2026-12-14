#include "GameCore/Definition/happiness.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe3b0
void Happiness::SetHappinessType(const char* happinessType) {
    m_HappinessType = happinessType ? happinessType : "";
    m_HappinessTypeHash = happinessType ? c6::initialization::MakeHash(happinessType) : 0;
}

// Linux XP2 RVA 0x21fe3f0
void Happiness::SetName(const char* name) {
    m_Name = name ? name : "";
}

// XP2 pending 0x22397c0
void Happiness::Construct() {
    /* XP2 assembly
    0x22397c0: push   r15
    0x22397c2: push   r14
    0x22397c4: push   rbx
    0x22397c5: mov    rbx,rdi
    0x22397c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22397cd: mov    rax,QWORD PTR [rip+0x18d4b3c]        # 3b0e310 <vtable for GameCore::Definition::Happiness+0xe8a68>
    0x22397d4: add    rax,0x10
    0x22397d8: mov    QWORD PTR [rbx],rax
    0x22397db: lea    rdi,[rbx+0x20]
    0x22397df: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22397e4: lea    rdi,[rbx+0x28]
    0x22397e8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22397ed: lea    rdi,[rbx+0x30]
    0x22397f1: call   1f2af20 <GameCore::Optional<float>::Optional()@plt>
    0x22397f6: lea    rdi,[rbx+0x38]
    0x22397fa: call   1f2af20 <GameCore::Optional<float>::Optional()@plt>
    0x22397ff: lea    r14,[rbx+0x40]
    0x2239803: mov    rdi,r14
    0x2239806: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223980b: lea    rdi,[rbx+0x48]
    0x223980f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2239814: pop    rbx
    0x2239815: pop    r14
    0x2239817: pop    r15
    0x2239819: ret
    0x223981a: mov    r15,rax
    0x223981d: mov    rdi,r14
    0x2239820: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2239825: jmp    223982a
    0x2239827: mov    r15,rax
    0x223982a: mov    rdi,rbx
    0x223982d: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2239832: mov    rdi,r15
    0x2239835: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22397c0);
}

// XP2 pending 0x227d0f0
// XP2 pending 0x227d120
void Happiness::Destruct() {
    /* XP2 assembly
    0x227d0f0: push   rbx
    0x227d0f1: mov    rbx,rdi
    0x227d0f4: mov    rax,QWORD PTR [rip+0x1891215]        # 3b0e310 <vtable for GameCore::Definition::Happiness+0xe8a68>
    0x227d0fb: add    rax,0x10
    0x227d0ff: mov    QWORD PTR [rbx],rax
    0x227d102: lea    rdi,[rbx+0x48]
    0x227d106: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d10b: lea    rdi,[rbx+0x40]
    0x227d10f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d114: mov    rdi,rbx
    0x227d117: pop    rbx
    0x227d118: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d120: push   rbx
    0x227d121: mov    rbx,rdi
    0x227d124: call   1e1c190 <GameCore::Definition::Happiness::~Happiness()@plt>
    0x227d129: mov    rdi,rbx
    0x227d12c: pop    rbx
    0x227d12d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d0f0);
}

// XP2 pending 0x231c940
void Happiness::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c940: push   r14
    0x231c942: push   rbx
    0x231c943: push   rax
    0x231c944: mov    r14,rsi
    0x231c947: mov    rbx,rdi
    0x231c94a: call   1e60fa0 <GameCore::Definition::Happiness::GetTypeName() const@plt>
    0x231c94f: mov    rdi,rbx
    0x231c952: mov    rsi,r14
    0x231c955: mov    rdx,rax
    0x231c958: add    rsp,0x8
    0x231c95c: pop    rbx
    0x231c95d: pop    r14
    0x231c95f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231c940);
}

// Linux XP2 RVA 0x2907630
const char* Happiness::GetHappinessType() const {
    return m_HappinessType.c_str();
}

// Linux XP2 RVA 0x295d400
const char* Happiness::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
