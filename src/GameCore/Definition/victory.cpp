#include "GameCore/Definition/victory.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221ec10
void Victory::SetBlurb(const char* blurb) {
    m_Blurb = blurb ? blurb : "";
}

// Linux XP2 RVA 0x221ec30
void Victory::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221ec90
void Victory::SetIcon(const char* icon) {
    if (icon) m_Icon = icon;
    else m_Icon.reset();
}

// Linux XP2 RVA 0x221ecf0
void Victory::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221ed10
void Victory::SetRequirementSetId(const char* requirementSetId) {
    m_RequirementSetId = requirementSetId ? requirementSetId : "";
}

// Linux XP2 RVA 0x221ed30
void Victory::SetVictoryType(const char* victoryType) {
    m_VictoryType = victoryType ? victoryType : "";
    m_VictoryTypeHash = victoryType ? c6::initialization::MakeHash(victoryType) : 0;
}

// XP2 pending 0x2277620
void Victory::Construct() {
    /* XP2 assembly
    0x2277620: push   rbp
    0x2277621: push   r15
    0x2277623: push   r14
    0x2277625: push   r13
    0x2277627: push   r12
    0x2277629: push   rbx
    0x227762a: push   rax
    0x227762b: mov    rbx,rdi
    0x227762e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2277633: mov    rax,QWORD PTR [rip+0x18a05be]        # 3b17bf8 <vtable for GameCore::Definition::Victory+0xef910>
    0x227763a: add    rax,0x10
    0x227763e: mov    QWORD PTR [rbx],rax
    0x2277641: lea    r14,[rbx+0x20]
    0x2277645: mov    rdi,r14
    0x2277648: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x227764d: lea    r15,[rbx+0x28]
    0x2277651: mov    rdi,r15
    0x2277654: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277659: lea    r12,[rbx+0x30]
    0x227765d: mov    rdi,r12
    0x2277660: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277665: lea    rbp,[rbx+0x38]
    0x2277669: mov    rdi,rbp
    0x227766c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2277671: lea    r13,[rbx+0x40]
    0x2277675: mov    rdi,r13
    0x2277678: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x227767d: lea    rdi,[rbx+0x50]
    0x2277681: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2277686: add    rbx,0x61
    0x227768a: mov    rdi,rbx
    0x227768d: add    rsp,0x8
    0x2277691: pop    rbx
    0x2277692: pop    r12
    0x2277694: pop    r13
    0x2277696: pop    r14
    0x2277698: pop    r15
    0x227769a: pop    rbp
    0x227769b: jmp    1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x22776a0: mov    QWORD PTR [rsp],rax
    0x22776a4: mov    rdi,r13
    0x22776a7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22776ac: jmp    22776b2
    0x22776ae: mov    QWORD PTR [rsp],rax
    0x22776b2: mov    rdi,rbp
    0x22776b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776ba: jmp    22776c0
    0x22776bc: mov    QWORD PTR [rsp],rax
    0x22776c0: mov    rdi,r12
    0x22776c3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776c8: jmp    22776ce
    0x22776ca: mov    QWORD PTR [rsp],rax
    0x22776ce: mov    rdi,r15
    0x22776d1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776d6: jmp    22776dc
    0x22776d8: mov    QWORD PTR [rsp],rax
    0x22776dc: mov    rdi,r14
    0x22776df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22776e4: mov    rdi,rbx
    0x22776e7: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22776ec: mov    rdi,QWORD PTR [rsp]
    0x22776f0: call   1f76d40 <_Unwind_Resume@plt>
    0x22776f5: mov    QWORD PTR [rsp],rax
    0x22776f9: jmp    22776e4
    */
    ::xp2::unimplemented(0x2277620);
}

// XP2 pending 0x2281c30
// XP2 pending 0x2281c90
void Victory::Destruct() {
    /* XP2 assembly
    0x2281c30: push   rbx
    0x2281c31: mov    rbx,rdi
    0x2281c34: mov    rax,QWORD PTR [rip+0x1895fbd]        # 3b17bf8 <vtable for GameCore::Definition::Victory+0xef910>
    0x2281c3b: add    rax,0x10
    0x2281c3f: mov    QWORD PTR [rbx],rax
    0x2281c42: lea    rdi,[rbx+0x50]
    0x2281c46: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281c4b: lea    rdi,[rbx+0x40]
    0x2281c4f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2281c54: lea    rdi,[rbx+0x38]
    0x2281c58: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c5d: lea    rdi,[rbx+0x30]
    0x2281c61: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c66: lea    rdi,[rbx+0x28]
    0x2281c6a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c6f: lea    rdi,[rbx+0x20]
    0x2281c73: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281c78: mov    rdi,rbx
    0x2281c7b: pop    rbx
    0x2281c7c: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281c90: push   rbx
    0x2281c91: mov    rbx,rdi
    0x2281c94: call   1f494b0 <GameCore::Definition::Victory::~Victory()@plt>
    0x2281c99: mov    rdi,rbx
    0x2281c9c: pop    rbx
    0x2281c9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2281c30);
}

// XP2 pending 0x231f260
void Victory::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f260: push   r14
    0x231f262: push   rbx
    0x231f263: push   rax
    0x231f264: mov    r14,rsi
    0x231f267: mov    rbx,rdi
    0x231f26a: call   1f94140 <GameCore::Definition::Victory::GetTypeName() const@plt>
    0x231f26f: mov    rdi,rbx
    0x231f272: mov    rsi,r14
    0x231f275: mov    rdx,rax
    0x231f278: add    rsp,0x8
    0x231f27c: pop    rbx
    0x231f27d: pop    r14
    0x231f27f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231f260);
}

// Linux XP2 RVA 0x2907470
const char* Victory::GetVictoryType() const {
    return m_VictoryType.c_str();
}

// Linux XP2 RVA 0x295c900
const char* Victory::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
