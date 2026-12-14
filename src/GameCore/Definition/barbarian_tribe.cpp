#include "GameCore/Definition/barbarian_tribe.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9990
void BarbarianTribe::SetCityAttackOperation(const char* cityAttackOperation) {
    m_CityAttackOperation = cityAttackOperation ? cityAttackOperation : "";
}

// Linux XP2 RVA 0x21e99b0
void BarbarianTribe::SetDefenderTag(const char* defenderTag) {
    m_DefenderTag = defenderTag ? defenderTag : "";
}

// Linux XP2 RVA 0x21e99d0
void BarbarianTribe::SetMeleeTag(const char* meleeTag) {
    m_MeleeTag = meleeTag ? meleeTag : "";
}

// Linux XP2 RVA 0x21e99f0
void BarbarianTribe::SetName(const char* name) {
    if (name) m_Name = name;
    else m_Name.reset();
}

// Linux XP2 RVA 0x21e9a50
void BarbarianTribe::SetRaidingBehaviorTree(const char* raidingBehaviorTree) {
    m_RaidingBehaviorTree = raidingBehaviorTree ? raidingBehaviorTree : "";
}

// Linux XP2 RVA 0x21e9a70
void BarbarianTribe::SetRangedTag(const char* rangedTag) {
    m_RangedTag = rangedTag ? rangedTag : "";
}

// Linux XP2 RVA 0x21e9a90
void BarbarianTribe::SetRequiredResource(const char* requiredResource) {
    if (requiredResource) m_RequiredResource = requiredResource;
    else m_RequiredResource.reset();
}

// Linux XP2 RVA 0x21e9b00
void BarbarianTribe::SetScoutingBehaviorTree(const char* scoutingBehaviorTree) {
    m_ScoutingBehaviorTree = scoutingBehaviorTree ? scoutingBehaviorTree : "";
}

// Linux XP2 RVA 0x21e9b20
void BarbarianTribe::SetScoutTag(const char* scoutTag) {
    m_ScoutTag = scoutTag ? scoutTag : "";
}

// Linux XP2 RVA 0x21e9b40
void BarbarianTribe::SetSiegeTag(const char* siegeTag) {
    m_SiegeTag = siegeTag ? siegeTag : "";
}

// Linux XP2 RVA 0x21e9b60
void BarbarianTribe::SetSupportTag(const char* supportTag) {
    if (supportTag) m_SupportTag = supportTag;
    else m_SupportTag.reset();
}

// Linux XP2 RVA 0x21e9bd0
void BarbarianTribe::SetTribeType(const char* tribeType) {
    m_TribeType = tribeType ? tribeType : "";
    m_TribeTypeHash = tribeType ? c6::initialization::MakeHash(tribeType) : 0;
}

// XP2 pending 0x2221f40
void BarbarianTribe::Construct() {
    /* XP2 assembly
    0x2221f40: push   rbp
    0x2221f41: push   r15
    0x2221f43: push   r14
    0x2221f45: push   r13
    0x2221f47: push   r12
    0x2221f49: push   rbx
    0x2221f4a: sub    rsp,0x38
    0x2221f4e: mov    rbx,rdi
    0x2221f51: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2221f56: mov    rax,QWORD PTR [rip+0x18f729b]        # 3b191f8 <vtable for GameCore::Definition::BarbarianTribe+0xf5a50>
    0x2221f5d: add    rax,0x10
    0x2221f61: mov    QWORD PTR [rbx],rax
    0x2221f64: lea    rbp,[rbx+0x30]
    0x2221f68: mov    rdi,rbp
    0x2221f6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221f70: lea    r15,[rbx+0x38]
    0x2221f74: mov    rdi,r15
    0x2221f77: mov    QWORD PTR [rsp+0x30],rbp
    0x2221f7c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221f81: lea    r12,[rbx+0x40]
    0x2221f85: mov    rdi,r12
    0x2221f88: mov    QWORD PTR [rsp+0x28],r15
    0x2221f8d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221f92: lea    r14,[rbx+0x48]
    0x2221f96: mov    rdi,r14
    0x2221f99: mov    QWORD PTR [rsp+0x20],r12
    0x2221f9e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fa3: lea    r13,[rbx+0x50]
    0x2221fa7: mov    rdi,r13
    0x2221faa: mov    QWORD PTR [rsp+0x18],r14
    0x2221faf: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fb4: lea    rbp,[rbx+0x58]
    0x2221fb8: mov    rdi,rbp
    0x2221fbb: mov    QWORD PTR [rsp+0x10],r13
    0x2221fc0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fc5: mov    QWORD PTR [rsp+0x8],rbp
    0x2221fca: lea    rbp,[rbx+0x60]
    0x2221fce: mov    rdi,rbp
    0x2221fd1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fd6: lea    r12,[rbx+0x68]
    0x2221fda: mov    rdi,r12
    0x2221fdd: mov    QWORD PTR [rsp],rbp
    0x2221fe1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fe6: lea    r13,[rbx+0x70]
    0x2221fea: mov    rdi,r13
    0x2221fed: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221ff2: lea    rbp,[rbx+0x78]
    0x2221ff6: mov    rdi,rbp
    0x2221ff9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221ffe: lea    r14,[rbx+0x88]
    0x2222005: mov    rdi,r14
    0x2222008: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222200d: lea    rdi,[rbx+0x98]
    0x2222014: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2222019: lea    rdi,[rbx+0xb0]
    0x2222020: call   1eb5fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::DefinitionReferenceCollection()@plt>
    0x2222025: add    rbx,0xd0
    0x222202c: mov    rdi,rbx
    0x222202f: add    rsp,0x38
    0x2222033: pop    rbx
    0x2222034: pop    r12
    0x2222036: pop    r13
    0x2222038: pop    r14
    0x222203a: pop    r15
    0x222203c: pop    rbp
    0x222203d: jmp    1e6c470 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::DefinitionReferenceCollection()@plt>
    0x2222042: mov    r15,rax
    0x2222045: mov    rdi,r14
    0x2222048: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222204d: jmp    2222052
    0x222204f: mov    r15,rax
    0x2222052: mov    rdi,rbp
    0x2222055: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222205a: jmp    222205f
    0x222205c: mov    r15,rax
    0x222205f: mov    rdi,r13
    0x2222062: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222067: jmp    222206c
    0x2222069: mov    r15,rax
    0x222206c: mov    rdi,r12
    0x222206f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222074: jmp    2222079
    0x2222076: mov    r15,rax
    0x2222079: mov    rdi,QWORD PTR [rsp]
    0x222207d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222082: mov    rdi,QWORD PTR [rsp+0x8]
    0x2222087: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222208c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2222091: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222096: mov    rdi,QWORD PTR [rsp+0x18]
    0x222209b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220a0: mov    rdi,QWORD PTR [rsp+0x20]
    0x22220a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220aa: mov    rdi,QWORD PTR [rsp+0x28]
    0x22220af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220b4: mov    rdi,QWORD PTR [rsp+0x30]
    0x22220b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220be: mov    rdi,rbx
    0x22220c1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22220c6: mov    rdi,r15
    0x22220c9: call   1f76d40 <_Unwind_Resume@plt>
    0x22220ce: mov    r15,rax
    0x22220d1: jmp    2222082
    0x22220d3: mov    r15,rax
    0x22220d6: jmp    222208c
    0x22220d8: mov    r15,rax
    0x22220db: jmp    2222096
    0x22220dd: mov    r15,rax
    0x22220e0: jmp    22220a0
    0x22220e2: mov    r15,rax
    0x22220e5: jmp    22220aa
    0x22220e7: mov    r15,rax
    0x22220ea: jmp    22220b4
    0x22220ec: mov    r15,rax
    0x22220ef: jmp    22220be
    */
    ::xp2::unimplemented(0x2221f40);
}

// XP2 pending 0x2278790
// XP2 pending 0x2278840
void BarbarianTribe::Destruct() {
    /* XP2 assembly
    0x2278790: push   rbx
    0x2278791: mov    rbx,rdi
    0x2278794: mov    rax,QWORD PTR [rip+0x18a0a5d]        # 3b191f8 <vtable for GameCore::Definition::BarbarianTribe+0xf5a50>
    0x227879b: add    rax,0x10
    0x227879f: mov    QWORD PTR [rbx],rax
    0x22787a2: lea    rdi,[rbx+0xd0]
    0x22787a9: call   1fa1cc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::~DefinitionReferenceCollection()@plt>
    0x22787ae: lea    rdi,[rbx+0xb0]
    0x22787b5: call   1f4f480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::~DefinitionReferenceCollection()@plt>
    0x22787ba: lea    rdi,[rbx+0x98]
    0x22787c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22787c6: lea    rdi,[rbx+0x88]
    0x22787cd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22787d2: lea    rdi,[rbx+0x78]
    0x22787d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22787db: lea    rdi,[rbx+0x70]
    0x22787df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787e4: lea    rdi,[rbx+0x68]
    0x22787e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787ed: lea    rdi,[rbx+0x60]
    0x22787f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787f6: lea    rdi,[rbx+0x58]
    0x22787fa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787ff: lea    rdi,[rbx+0x50]
    0x2278803: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278808: lea    rdi,[rbx+0x48]
    0x227880c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278811: lea    rdi,[rbx+0x40]
    0x2278815: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227881a: lea    rdi,[rbx+0x38]
    0x227881e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278823: lea    rdi,[rbx+0x30]
    0x2278827: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227882c: mov    rdi,rbx
    0x227882f: pop    rbx
    0x2278830: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278840: push   rbx
    0x2278841: mov    rbx,rdi
    0x2278844: call   1e745c0 <GameCore::Definition::BarbarianTribe::~BarbarianTribe()@plt>
    0x2278849: mov    rdi,rbx
    0x227884c: pop    rbx
    0x227884d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278790);
}

// XP2 pending 0x231ad00
void BarbarianTribe::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ad00: push   r14
    0x231ad02: push   rbx
    0x231ad03: push   rax
    0x231ad04: mov    r14,rsi
    0x231ad07: mov    rbx,rdi
    0x231ad0a: call   1f57140 <GameCore::Definition::BarbarianTribe::GetTypeName() const@plt>
    0x231ad0f: mov    rdi,rbx
    0x231ad12: mov    rsi,r14
    0x231ad15: mov    rdx,rax
    0x231ad18: add    rsp,0x8
    0x231ad1c: pop    rbx
    0x231ad1d: pop    r14
    0x231ad1f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ad00);
}

// Linux XP2 RVA 0x231ad30
const char* BarbarianTribe::GetTypeName() const {
    return m_TribeType.c_str();
}

// Linux XP2 RVA 0x2829790
const char* BarbarianTribe::GetScoutingBehaviorTree() const {
    return m_ScoutingBehaviorTree.c_str();
}

// Linux XP2 RVA 0x2829920
const char* BarbarianTribe::GetRaidingBehaviorTree() const {
    return m_RaidingBehaviorTree.c_str();
}

// Linux XP2 RVA 0x2829940
const char* BarbarianTribe::GetCityAttackOperation() const {
    return m_CityAttackOperation.c_str();
}

} // namespace GameCore::Definition
