#include "GameCore/Definition/barbarian_tribe_name.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21ea170
void BarbarianTribeName::SetRaidingBehaviorTree(const char * raidingBehaviorTree) {
    /* XP2 assembly
    0x21ea170: push   r14
    0x21ea172: push   rbx
    0x21ea173: push   rax
    0x21ea174: mov    rbx,rdi
    0x21ea177: test   rsi,rsi
    0x21ea17a: je     21ea1a6
    0x21ea17c: mov    r14,rsp
    0x21ea17f: mov    rdi,r14
    0x21ea182: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ea187: add    rbx,0x60
    0x21ea18b: mov    rdi,rbx
    0x21ea18e: mov    rsi,r14
    0x21ea191: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ea196: mov    rdi,rsp
    0x21ea199: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea19e: add    rsp,0x8
    0x21ea1a2: pop    rbx
    0x21ea1a3: pop    r14
    0x21ea1a5: ret
    0x21ea1a6: add    rbx,0x60
    0x21ea1aa: mov    rdi,rbx
    0x21ea1ad: add    rsp,0x8
    0x21ea1b1: pop    rbx
    0x21ea1b2: pop    r14
    0x21ea1b4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ea1b9: mov    rbx,rax
    0x21ea1bc: mov    rdi,rsp
    0x21ea1bf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea1c4: mov    rdi,rbx
    0x21ea1c7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ea170);
}

// XP2 pending 0x21ea1d0
void BarbarianTribeName::SetScoutingBehaviorTree(const char * scoutingBehaviorTree) {
    /* XP2 assembly
    0x21ea1d0: push   r14
    0x21ea1d2: push   rbx
    0x21ea1d3: push   rax
    0x21ea1d4: mov    rbx,rdi
    0x21ea1d7: test   rsi,rsi
    0x21ea1da: je     21ea206
    0x21ea1dc: mov    r14,rsp
    0x21ea1df: mov    rdi,r14
    0x21ea1e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ea1e7: add    rbx,0x70
    0x21ea1eb: mov    rdi,rbx
    0x21ea1ee: mov    rsi,r14
    0x21ea1f1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ea1f6: mov    rdi,rsp
    0x21ea1f9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea1fe: add    rsp,0x8
    0x21ea202: pop    rbx
    0x21ea203: pop    r14
    0x21ea205: ret
    0x21ea206: add    rbx,0x70
    0x21ea20a: mov    rdi,rbx
    0x21ea20d: add    rsp,0x8
    0x21ea211: pop    rbx
    0x21ea212: pop    r14
    0x21ea214: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ea219: mov    rbx,rax
    0x21ea21c: mov    rdi,rsp
    0x21ea21f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea224: mov    rdi,rbx
    0x21ea227: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ea1d0);
}

// XP2 pending 0x21ea230
void BarbarianTribeName::SetTribeDisplayName(const char * tribeDisplayName) {
    /* XP2 assembly
    0x21ea230: add    rdi,0x48
    0x21ea234: test   rsi,rsi
    0x21ea237: je     21ea23e
    0x21ea239: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ea23e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21ea230);
}

// XP2 pending 0x21ea250
void BarbarianTribeName::SetTribeNameType(const char * tribeNameType) {
    /* XP2 assembly
    0x21ea250: push   r14
    0x21ea252: push   rbx
    0x21ea253: push   rax
    0x21ea254: mov    rbx,rsi
    0x21ea257: mov    r14,rdi
    0x21ea25a: lea    rdi,[r14+0x50]
    0x21ea25e: test   rbx,rbx
    0x21ea261: je     21ea275
    0x21ea263: mov    rsi,rbx
    0x21ea266: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ea26b: mov    rdi,rbx
    0x21ea26e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ea273: jmp    21ea27c
    0x21ea275: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ea27a: xor    eax,eax
    0x21ea27c: mov    DWORD PTR [r14+0x18],eax
    0x21ea280: add    rsp,0x8
    0x21ea284: pop    rbx
    0x21ea285: pop    r14
    0x21ea287: ret
    */
    ::xp2::unimplemented(0x21ea250);
}

// XP2 pending 0x21ea290
void BarbarianTribeName::SetTribeType(const char * tribeType) {
    /* XP2 assembly
    0x21ea290: add    rdi,0x58
    0x21ea294: test   rsi,rsi
    0x21ea297: je     21ea29e
    0x21ea299: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ea29e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21ea290);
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

// XP2 pending 0x2222660
void BarbarianTribeName::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2222660: mov    DWORD PTR [rdi+0x10],esi
    0x2222663: ret
    */
    ::xp2::unimplemented(0x2222660);
}

// XP2 pending 0x2222670
void BarbarianTribeName::SetNumMilitary(const ::xp2::Type<"GameCore::Optional<int>"> & numMilitary) {
    /* XP2 assembly
    0x2222670: add    rdi,0x1c
    0x2222674: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2222670);
}

// XP2 pending 0x22226a0
void BarbarianTribeName::SetNumScouts(const ::xp2::Type<"GameCore::Optional<int>"> & numScouts) {
    /* XP2 assembly
    0x22226a0: add    rdi,0x24
    0x22226a4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x22226a0);
}

// XP2 pending 0x22226b0
void BarbarianTribeName::SetPercentRangedUnits(const ::xp2::Type<"GameCore::Optional<int>"> & percentRangedUnits) {
    /* XP2 assembly
    0x22226b0: add    rdi,0x2c
    0x22226b4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x22226b0);
}

// XP2 pending 0x22226c0
void BarbarianTribeName::SetRaidingBoldness(const ::xp2::Type<"GameCore::Optional<int>"> & raidingBoldness) {
    /* XP2 assembly
    0x22226c0: add    rdi,0x34
    0x22226c4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x22226c0);
}

// XP2 pending 0x22226d0
void BarbarianTribeName::SetTurnsToWarriorSpawn(const ::xp2::Type<"GameCore::Optional<int>"> & turnsToWarriorSpawn) {
    /* XP2 assembly
    0x22226d0: add    rdi,0x3c
    0x22226d4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x22226d0);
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

// XP2 pending 0x2283840
int32_t BarbarianTribeName::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2283840: mov    eax,DWORD PTR [rdi+0x10]
    0x2283843: ret
    */
    ::xp2::unimplemented(0x2283840);
}

// XP2 pending 0x2283b60
void BarbarianTribeName::SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection) {
    /* XP2 assembly
    0x2283b60: sub    rdi,0xffffffffffffff80
    0x2283b64: jmp    1ebf370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>&&)@plt>
    */
    ::xp2::unimplemented(0x2283b60);
}

// XP2 pending 0x2283be0
void BarbarianTribeName::SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference) {
    /* XP2 assembly
    0x2283be0: mov    QWORD PTR [rdi+0x98],rsi
    0x2283be7: ret
    */
    ::xp2::unimplemented(0x2283be0);
}

// XP2 pending 0x22add50
void BarbarianTribeName::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22add50: mov    DWORD PTR [rdi+0x14],esi
    0x22add53: ret
    */
    ::xp2::unimplemented(0x22add50);
}

// XP2 pending 0x22ae280
uint32_t BarbarianTribeName::GetTypeHash() const {
    /* XP2 assembly
    0x22ae280: mov    eax,DWORD PTR [rdi+0x18]
    0x22ae283: ret
    */
    ::xp2::unimplemented(0x22ae280);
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

// XP2 pending 0x231ae50
const char * BarbarianTribeName::GetTypeName() const {
    /* XP2 assembly
    0x231ae50: add    rdi,0x50
    0x231ae54: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231ae50);
}

// XP2 pending 0x2829460
const char * BarbarianTribeName::GetTribeNameType() const {
    /* XP2 assembly
    0x2829460: add    rdi,0x50
    0x2829464: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2829460);
}

// XP2 pending 0x2829760
const char * BarbarianTribeName::GetScoutingBehaviorTree() const {
    /* XP2 assembly
    0x2829760: push   rbx
    0x2829761: mov    rbx,rdi
    0x2829764: add    rbx,0x70
    0x2829768: mov    rdi,rbx
    0x282976b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2829770: test   al,al
    0x2829772: je     2829785
    0x2829774: mov    rdi,rbx
    0x2829777: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x282977c: mov    rdi,rax
    0x282977f: pop    rbx
    0x2829780: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2829785: xor    eax,eax
    0x2829787: pop    rbx
    0x2829788: ret
    */
    ::xp2::unimplemented(0x2829760);
}

// XP2 pending 0x28298f0
const char * BarbarianTribeName::GetRaidingBehaviorTree() const {
    /* XP2 assembly
    0x28298f0: push   rbx
    0x28298f1: mov    rbx,rdi
    0x28298f4: add    rbx,0x60
    0x28298f8: mov    rdi,rbx
    0x28298fb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2829900: test   al,al
    0x2829902: je     2829915
    0x2829904: mov    rdi,rbx
    0x2829907: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x282990c: mov    rdi,rax
    0x282990f: pop    rbx
    0x2829910: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2829915: xor    eax,eax
    0x2829917: pop    rbx
    0x2829918: ret
    */
    ::xp2::unimplemented(0x28298f0);
}

// XP2 pending 0x2829950
const GameCore::Definition::BarbarianAttackForceReferenceCollection & BarbarianTribeName::GetAttackCollection() const {
    /* XP2 assembly
    0x2829950: sub    rdi,0xffffffffffffff80
    0x2829954: mov    rax,rdi
    0x2829957: ret
    */
    ::xp2::unimplemented(0x2829950);
}

} // namespace GameCore::Definition
