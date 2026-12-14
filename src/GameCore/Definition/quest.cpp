#include "GameCore/Definition/quest.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22079c0
void Quest::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x22079e0
void Quest::SetIconString(const char* iconString) {
    m_IconString = iconString ? iconString : "";
}

// Linux XP2 RVA 0x2207a00
void Quest::SetInstanceDescription(const char* instanceDescription) {
    if (instanceDescription) m_InstanceDescription = instanceDescription;
    else m_InstanceDescription.reset();
}

// Linux XP2 RVA 0x2207a60
void Quest::SetInstanceName(const char* instanceName) {
    if (instanceName) m_InstanceName = instanceName;
    else m_InstanceName.reset();
}

// Linux XP2 RVA 0x2207ac0
void Quest::SetInstanceReward(const char* instanceReward) {
    if (instanceReward) m_InstanceReward = instanceReward;
    else m_InstanceReward.reset();
}

// Linux XP2 RVA 0x2207b20
void Quest::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x2207b40
void Quest::SetQuestType(const char* questType) {
    m_QuestType = questType ? questType : "";
    m_QuestTypeHash = questType ? c6::initialization::MakeHash(questType) : 0;
}

// Linux XP2 RVA 0x2207b80
void Quest::SetReward(const char* reward) {
    m_Reward = reward ? reward : "";
}

// XP2 pending 0x2244210
void Quest::Construct() {
    /* XP2 assembly
    0x2244210: push   rbp
    0x2244211: push   r15
    0x2244213: push   r14
    0x2244215: push   r13
    0x2244217: push   r12
    0x2244219: push   rbx
    0x224421a: sub    rsp,0x18
    0x224421e: mov    rbx,rdi
    0x2244221: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2244226: mov    rax,QWORD PTR [rip+0x18d9773]        # 3b1d9a0 <vtable for GameCore::Definition::Quest+0xf6eb8>
    0x224422d: add    rax,0x10
    0x2244231: mov    QWORD PTR [rbx],rax
    0x2244234: lea    r14,[rbx+0x20]
    0x2244238: mov    rdi,r14
    0x224423b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244240: lea    rbp,[rbx+0x28]
    0x2244244: mov    rdi,rbp
    0x2244247: mov    QWORD PTR [rsp+0x10],r14
    0x224424c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244251: lea    r12,[rbx+0x30]
    0x2244255: mov    rdi,r12
    0x2244258: mov    QWORD PTR [rsp+0x8],rbp
    0x224425d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2244262: lea    r13,[rbx+0x38]
    0x2244266: mov    rdi,r13
    0x2244269: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224426e: lea    rbp,[rbx+0x40]
    0x2244272: mov    rdi,rbp
    0x2244275: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x224427a: lea    r14,[rbx+0x48]
    0x224427e: mov    rdi,r14
    0x2244281: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2244286: lea    r15,[rbx+0x58]
    0x224428a: mov    rdi,r15
    0x224428d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2244292: lea    rdi,[rbx+0x68]
    0x2244296: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x224429b: add    rsp,0x18
    0x224429f: pop    rbx
    0x22442a0: pop    r12
    0x22442a2: pop    r13
    0x22442a4: pop    r14
    0x22442a6: pop    r15
    0x22442a8: pop    rbp
    0x22442a9: ret
    0x22442aa: mov    QWORD PTR [rsp],rax
    0x22442ae: mov    rdi,r15
    0x22442b1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22442b6: jmp    22442bc
    0x22442b8: mov    QWORD PTR [rsp],rax
    0x22442bc: mov    rdi,r14
    0x22442bf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22442c4: jmp    22442ca
    0x22442c6: mov    QWORD PTR [rsp],rax
    0x22442ca: mov    rdi,rbp
    0x22442cd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22442d2: jmp    22442d8
    0x22442d4: mov    QWORD PTR [rsp],rax
    0x22442d8: mov    rdi,r13
    0x22442db: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22442e0: jmp    22442e6
    0x22442e2: mov    QWORD PTR [rsp],rax
    0x22442e6: mov    rdi,r12
    0x22442e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22442ee: mov    rdi,QWORD PTR [rsp+0x8]
    0x22442f3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22442f8: mov    rdi,QWORD PTR [rsp+0x10]
    0x22442fd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2244302: mov    rdi,rbx
    0x2244305: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224430a: mov    rdi,QWORD PTR [rsp]
    0x224430e: call   1f76d40 <_Unwind_Resume@plt>
    0x2244313: mov    QWORD PTR [rsp],rax
    0x2244317: jmp    22442ee
    0x2244319: mov    QWORD PTR [rsp],rax
    0x224431d: jmp    22442f8
    0x224431f: mov    QWORD PTR [rsp],rax
    0x2244323: jmp    2244302
    */
    ::xp2::unimplemented(0x2244210);
}

// XP2 pending 0x227f050
// XP2 pending 0x227f0c0
void Quest::Destruct() {
    /* XP2 assembly
    0x227f050: push   rbx
    0x227f051: mov    rbx,rdi
    0x227f054: mov    rax,QWORD PTR [rip+0x189e945]        # 3b1d9a0 <vtable for GameCore::Definition::Quest+0xf6eb8>
    0x227f05b: add    rax,0x10
    0x227f05f: mov    QWORD PTR [rbx],rax
    0x227f062: lea    rdi,[rbx+0x68]
    0x227f066: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f06b: lea    rdi,[rbx+0x58]
    0x227f06f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f074: lea    rdi,[rbx+0x48]
    0x227f078: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227f07d: lea    rdi,[rbx+0x40]
    0x227f081: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f086: lea    rdi,[rbx+0x38]
    0x227f08a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f08f: lea    rdi,[rbx+0x30]
    0x227f093: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f098: lea    rdi,[rbx+0x28]
    0x227f09c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f0a1: lea    rdi,[rbx+0x20]
    0x227f0a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f0aa: mov    rdi,rbx
    0x227f0ad: pop    rbx
    0x227f0ae: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f0c0: push   rbx
    0x227f0c1: mov    rbx,rdi
    0x227f0c4: call   1f4c3c0 <GameCore::Definition::Quest::~Quest()@plt>
    0x227f0c9: mov    rdi,rbx
    0x227f0cc: pop    rbx
    0x227f0cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f050);
}

// XP2 pending 0x231d840
void Quest::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231d840: push   r14
    0x231d842: push   rbx
    0x231d843: push   rax
    0x231d844: mov    r14,rsi
    0x231d847: mov    rbx,rdi
    0x231d84a: call   1e1eb00 <GameCore::Definition::Quest::GetTypeName() const@plt>
    0x231d84f: mov    rdi,rbx
    0x231d852: mov    rsi,r14
    0x231d855: mov    rdx,rax
    0x231d858: add    rsp,0x8
    0x231d85c: pop    rbx
    0x231d85d: pop    r14
    0x231d85f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231d840);
}

// Linux XP2 RVA 0x231d870
const char* Quest::GetTypeName() const {
    return m_QuestType.c_str();
}

// Linux XP2 RVA 0x2c95770
const char* Quest::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x2c970a0
const char* Quest::GetInstanceDescription() const {
    return m_InstanceDescription ? m_InstanceDescription->c_str() : nullptr;
}

} // namespace GameCore::Definition
