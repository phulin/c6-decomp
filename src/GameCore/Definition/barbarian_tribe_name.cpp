#include "GameCore/Definition/barbarian_tribe_name.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ea170
void BarbarianTribeName::SetRaidingBehaviorTree(const char* raidingBehaviorTree) {
    if (raidingBehaviorTree) m_RaidingBehaviorTree = raidingBehaviorTree;
    else m_RaidingBehaviorTree.reset();
}

// Linux XP2 RVA 0x21ea1d0
void BarbarianTribeName::SetScoutingBehaviorTree(const char* scoutingBehaviorTree) {
    if (scoutingBehaviorTree) m_ScoutingBehaviorTree = scoutingBehaviorTree;
    else m_ScoutingBehaviorTree.reset();
}

// Linux XP2 RVA 0x21ea230
void BarbarianTribeName::SetTribeDisplayName(const char* tribeDisplayName) {
    m_TribeDisplayName = tribeDisplayName ? tribeDisplayName : "";
}

// Linux XP2 RVA 0x21ea250
void BarbarianTribeName::SetTribeNameType(const char* tribeNameType) {
    m_TribeNameType = tribeNameType ? tribeNameType : "";
    m_TribeNameTypeHash = tribeNameType ? c6::initialization::MakeHash(tribeNameType) : 0;
}

// Linux XP2 RVA 0x21ea290
void BarbarianTribeName::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
}

// XP2 pending 0x2222570
void BarbarianTribeName::Construct() {
    /* XP2 assembly
    0x2222570: push   rbp
    0x2222571: push   r15
    0x2222573: push   r14
    0x2222575: push   r13
    0x2222577: push   r12
    0x2222579: push   rbx
    0x222257a: push   rax
    0x222257b: mov    rbx,rdi
    0x222257e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2222583: mov    rax,QWORD PTR [rip+0x18f133e]        # 3b138c8 <vtable for GameCore::Definition::BarbarianTribeName+0xf00a0>
    0x222258a: add    rax,0x10
    0x222258e: mov    QWORD PTR [rbx],rax
    0x2222591: lea    rdi,[rbx+0x1c]
    0x2222595: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222259a: lea    rdi,[rbx+0x24]
    0x222259e: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22225a3: lea    rdi,[rbx+0x2c]
    0x22225a7: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22225ac: lea    rdi,[rbx+0x34]
    0x22225b0: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22225b5: lea    rdi,[rbx+0x3c]
    0x22225b9: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22225be: lea    r14,[rbx+0x48]
    0x22225c2: mov    rdi,r14
    0x22225c5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22225ca: lea    r15,[rbx+0x50]
    0x22225ce: mov    rdi,r15
    0x22225d1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22225d6: lea    r13,[rbx+0x58]
    0x22225da: mov    rdi,r13
    0x22225dd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22225e2: lea    rbp,[rbx+0x60]
    0x22225e6: mov    rdi,rbp
    0x22225e9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22225ee: lea    rdi,[rbx+0x70]
    0x22225f2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22225f7: sub    rbx,0xffffffffffffff80
    0x22225fb: mov    rdi,rbx
    0x22225fe: add    rsp,0x8
    0x2222602: pop    rbx
    0x2222603: pop    r12
    0x2222605: pop    r13
    0x2222607: pop    r14
    0x2222609: pop    r15
    0x222260b: pop    rbp
    0x222260c: jmp    1eb5fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::DefinitionReferenceCollection()@plt>
    0x2222611: mov    r12,rax
    0x2222614: mov    rdi,rbp
    0x2222617: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222261c: jmp    2222621
    0x222261e: mov    r12,rax
    0x2222621: mov    rdi,r13
    0x2222624: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222629: jmp    222262e
    0x222262b: mov    r12,rax
    0x222262e: mov    rdi,r15
    0x2222631: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222636: jmp    222263b
    0x2222638: mov    r12,rax
    0x222263b: mov    rdi,r14
    0x222263e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222643: jmp    2222648
    0x2222645: mov    r12,rax
    0x2222648: mov    rdi,rbx
    0x222264b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2222650: mov    rdi,r12
    0x2222653: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2222570);
}

// XP2 pending 0x2278930
// XP2 pending 0x2278990
void BarbarianTribeName::Destruct() {
    /* XP2 assembly
    0x2278930: push   rbx
    0x2278931: mov    rbx,rdi
    0x2278934: mov    rax,QWORD PTR [rip+0x189af8d]        # 3b138c8 <vtable for GameCore::Definition::BarbarianTribeName+0xf00a0>
    0x227893b: add    rax,0x10
    0x227893f: mov    QWORD PTR [rbx],rax
    0x2278942: sub    rdi,0xffffffffffffff80
    0x2278946: call   1f4f480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::~DefinitionReferenceCollection()@plt>
    0x227894b: lea    rdi,[rbx+0x70]
    0x227894f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278954: lea    rdi,[rbx+0x60]
    0x2278958: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227895d: lea    rdi,[rbx+0x58]
    0x2278961: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278966: lea    rdi,[rbx+0x50]
    0x227896a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227896f: lea    rdi,[rbx+0x48]
    0x2278973: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278978: mov    rdi,rbx
    0x227897b: pop    rbx
    0x227897c: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278990: push   rbx
    0x2278991: mov    rbx,rdi
    0x2278994: call   1e46a80 <GameCore::Definition::BarbarianTribeName::~BarbarianTribeName()@plt>
    0x2278999: mov    rdi,rbx
    0x227899c: pop    rbx
    0x227899d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278930);
}

// XP2 pending 0x231ae20
void BarbarianTribeName::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ae20: push   r14
    0x231ae22: push   rbx
    0x231ae23: push   rax
    0x231ae24: mov    r14,rsi
    0x231ae27: mov    rbx,rdi
    0x231ae2a: call   1e1bf70 <GameCore::Definition::BarbarianTribeName::GetTypeName() const@plt>
    0x231ae2f: mov    rdi,rbx
    0x231ae32: mov    rsi,r14
    0x231ae35: mov    rdx,rax
    0x231ae38: add    rsp,0x8
    0x231ae3c: pop    rbx
    0x231ae3d: pop    r14
    0x231ae3f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ae20);
}

// Linux XP2 RVA 0x231ae50
const char* BarbarianTribeName::GetTypeName() const {
    return m_TribeNameType.c_str();
}

// Linux XP2 RVA 0x2829460
const char* BarbarianTribeName::GetTribeNameType() const {
    return m_TribeNameType.c_str();
}

// Linux XP2 RVA 0x2829760
const char* BarbarianTribeName::GetScoutingBehaviorTree() const {
    return m_ScoutingBehaviorTree ? m_ScoutingBehaviorTree->c_str() : nullptr;
}

// Linux XP2 RVA 0x28298f0
const char* BarbarianTribeName::GetRaidingBehaviorTree() const {
    return m_RaidingBehaviorTree ? m_RaidingBehaviorTree->c_str() : nullptr;
}

} // namespace GameCore::Definition
