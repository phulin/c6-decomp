
#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeName
// XP2 pending 0x2222570
GameCore::Definition::BarbarianTribeName::BarbarianTribeName() {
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
    throw "TODO: reconstruct 0x2222570";
}
// XP2 pending 0x2278930
GameCore::Definition::BarbarianTribeName::~BarbarianTribeName() {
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
    throw "TODO: reconstruct 0x2278930";
}
// XP2 pending 0x2278990
GameCore::Definition::BarbarianTribeName::~BarbarianTribeName() {
    /* XP2 assembly
    0x2278990: push   rbx
    0x2278991: mov    rbx,rdi
    0x2278994: call   1e46a80 <GameCore::Definition::BarbarianTribeName::~BarbarianTribeName()@plt>
    0x2278999: mov    rdi,rbx
    0x227899c: pop    rbx
    0x227899d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2278990";
}
// XP2 pending 0x2283840
int32 GameCore::Definition::BarbarianTribeName::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2283840: mov    eax,DWORD PTR [rdi+0x10]
    0x2283843: ret
    */
    throw "TODO: reconstruct 0x2283840";
}
// XP2 pending 0x2222660
void GameCore::Definition::BarbarianTribeName::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2222660: mov    DWORD PTR [rdi+0x10],esi
    0x2222663: ret
    */
    throw "TODO: reconstruct 0x2222660";
}
// XP2 pending 0x22add50
void GameCore::Definition::BarbarianTribeName::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22add50: mov    DWORD PTR [rdi+0x14],esi
    0x22add53: ret
    */
    throw "TODO: reconstruct 0x22add50";
}
// XP2 pending 0x22ae280
uint32 GameCore::Definition::BarbarianTribeName::GetTypeHash() const {
    /* XP2 assembly
    0x22ae280: mov    eax,DWORD PTR [rdi+0x18]
    0x22ae283: ret
    */
    throw "TODO: reconstruct 0x22ae280";
}
// XP2 pending 0x231ae50
const char * GameCore::Definition::BarbarianTribeName::GetTypeName() const {
    /* XP2 assembly
    0x231ae50: add    rdi,0x50
    0x231ae54: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x231ae50";
}
// XP2 pending 0x2222670
void GameCore::Definition::BarbarianTribeName::SetNumMilitary(const GameCore::Optional<int> & numMilitary) {
    /* XP2 assembly
    0x2222670: add    rdi,0x1c
    0x2222674: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x2222670";
}
// XP2 pending 0x22226a0
void GameCore::Definition::BarbarianTribeName::SetNumScouts(const GameCore::Optional<int> & numScouts) {
    /* XP2 assembly
    0x22226a0: add    rdi,0x24
    0x22226a4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x22226a0";
}
// XP2 pending 0x22226b0
void GameCore::Definition::BarbarianTribeName::SetPercentRangedUnits(const GameCore::Optional<int> & percentRangedUnits) {
    /* XP2 assembly
    0x22226b0: add    rdi,0x2c
    0x22226b4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x22226b0";
}
// XP2 pending 0x28298f0
const char * GameCore::Definition::BarbarianTribeName::GetRaidingBehaviorTree() const {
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
    throw "TODO: reconstruct 0x28298f0";
}
// XP2 pending 0x21ea170
void GameCore::Definition::BarbarianTribeName::SetRaidingBehaviorTree(const char * raidingBehaviorTree) {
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
    throw "TODO: reconstruct 0x21ea170";
}
// XP2 pending 0x22226c0
void GameCore::Definition::BarbarianTribeName::SetRaidingBoldness(const GameCore::Optional<int> & raidingBoldness) {
    /* XP2 assembly
    0x22226c0: add    rdi,0x34
    0x22226c4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x22226c0";
}
// XP2 pending 0x2829760
const char * GameCore::Definition::BarbarianTribeName::GetScoutingBehaviorTree() const {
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
    throw "TODO: reconstruct 0x2829760";
}
// XP2 pending 0x21ea1d0
void GameCore::Definition::BarbarianTribeName::SetScoutingBehaviorTree(const char * scoutingBehaviorTree) {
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
    throw "TODO: reconstruct 0x21ea1d0";
}
// XP2 pending 0x21ea230
void GameCore::Definition::BarbarianTribeName::SetTribeDisplayName(const char * tribeDisplayName) {
    /* XP2 assembly
    0x21ea230: add    rdi,0x48
    0x21ea234: test   rsi,rsi
    0x21ea237: je     21ea23e
    0x21ea239: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ea23e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ea230";
}
// XP2 pending 0x2829460
const char * GameCore::Definition::BarbarianTribeName::GetTribeNameType() const {
    /* XP2 assembly
    0x2829460: add    rdi,0x50
    0x2829464: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2829460";
}
// XP2 pending 0x21ea250
void GameCore::Definition::BarbarianTribeName::SetTribeNameType(const char * tribeNameType) {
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
    throw "TODO: reconstruct 0x21ea250";
}
// XP2 pending 0x21ea290
void GameCore::Definition::BarbarianTribeName::SetTribeType(const char * tribeType) {
    /* XP2 assembly
    0x21ea290: add    rdi,0x58
    0x21ea294: test   rsi,rsi
    0x21ea297: je     21ea29e
    0x21ea299: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ea29e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21ea290";
}
// XP2 pending 0x22226d0
void GameCore::Definition::BarbarianTribeName::SetTurnsToWarriorSpawn(const GameCore::Optional<int> & turnsToWarriorSpawn) {
    /* XP2 assembly
    0x22226d0: add    rdi,0x3c
    0x22226d4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    throw "TODO: reconstruct 0x22226d0";
}
// XP2 pending 0x2829950
const GameCore::Definition::BarbarianAttackForceReferenceCollection & GameCore::Definition::BarbarianTribeName::GetAttackCollection() const {
    /* XP2 assembly
    0x2829950: sub    rdi,0xffffffffffffff80
    0x2829954: mov    rax,rdi
    0x2829957: ret
    */
    throw "TODO: reconstruct 0x2829950";
}
// XP2 pending 0x2283b60
void GameCore::Definition::BarbarianTribeName::SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection) {
    /* XP2 assembly
    0x2283b60: sub    rdi,0xffffffffffffff80
    0x2283b64: jmp    1ebf370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>&&)@plt>
    */
    throw "TODO: reconstruct 0x2283b60";
}
// XP2 pending 0x2283be0
void GameCore::Definition::BarbarianTribeName::SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference) {
    /* XP2 assembly
    0x2283be0: mov    QWORD PTR [rdi+0x98],rsi
    0x2283be7: ret
    */
    throw "TODO: reconstruct 0x2283be0";
}
// XP2 pending 0x231ae20
void GameCore::Definition::BarbarianTribeName::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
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
    throw "TODO: reconstruct 0x231ae20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder
// XP2 pending 0x2283b20
const char * GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283b20: lea    rax,[rip+0xbc12f2]        # 2e44e19 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf1f9>
    0x2283b27: ret
    */
    throw "TODO: reconstruct 0x2283b20";
}
// XP2 pending 0x2283b50
void GameCore::Definition::BarbarianTribeNameAttackCollectionPropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection) {
    /* XP2 assembly
    0x2283b50: jmp    1e07120 <GameCore::Definition::BarbarianTribeName::SetAttackCollection(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>&&)@plt>
    */
    throw "TODO: reconstruct 0x2283b50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeNameCollectionBuilder
// XP2 pending 0x21ea2b0
GameCore::Definition::BarbarianTribeName * GameCore::Definition::BarbarianTribeNameCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x21ea2b0: push   r15
    0x21ea2b2: push   r14
    0x21ea2b4: push   rbx
    0x21ea2b5: sub    rsp,0x10
    0x21ea2b9: mov    rbx,rdi
    0x21ea2bc: mov    edi,0xa0
    0x21ea2c1: call   1e72570 <operator new(unsigned long)@plt>
    0x21ea2c6: mov    r14,rax
    0x21ea2c9: xorps  xmm0,xmm0
    0x21ea2cc: movaps XMMWORD PTR [r14+0x90],xmm0
    0x21ea2d4: movaps XMMWORD PTR [r14+0x80],xmm0
    0x21ea2dc: movaps XMMWORD PTR [r14+0x70],xmm0
    0x21ea2e1: movaps XMMWORD PTR [r14+0x60],xmm0
    0x21ea2e6: movaps XMMWORD PTR [r14+0x50],xmm0
    0x21ea2eb: movaps XMMWORD PTR [r14+0x40],xmm0
    0x21ea2f0: movaps XMMWORD PTR [r14+0x30],xmm0
    0x21ea2f5: movaps XMMWORD PTR [r14+0x20],xmm0
    0x21ea2fa: movaps XMMWORD PTR [r14+0x10],xmm0
    0x21ea2ff: movaps XMMWORD PTR [r14],xmm0
    0x21ea303: mov    rdi,r14
    0x21ea306: call   1e9e3a0 <GameCore::Definition::BarbarianTribeName::BarbarianTribeName()@plt>
    0x21ea30b: mov    rax,QWORD PTR [rbx]
    0x21ea30e: xor    esi,esi
    0x21ea310: mov    rdi,rbx
    0x21ea313: call   QWORD PTR [rax+0xf8]
    0x21ea319: mov    rdi,r14
    0x21ea31c: mov    esi,eax
    0x21ea31e: call   1e72bb0 <GameCore::Definition::BarbarianTribeName::SetDatabaseRowId(int)@plt>
    0x21ea323: mov    rax,QWORD PTR [rbx]
    0x21ea326: mov    esi,0x1
    0x21ea32b: mov    rdi,rbx
    0x21ea32e: call   QWORD PTR [rax+0xd0]
    0x21ea334: cmp    eax,0x5
    0x21ea337: jne    21ea353
    0x21ea339: mov    QWORD PTR [rsp],0x0
    0x21ea341: lea    r15,[rsp+0x8]
    0x21ea346: mov    rsi,rsp
    0x21ea349: mov    rdi,r15
    0x21ea34c: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ea351: jmp    21ea377
    0x21ea353: mov    rax,QWORD PTR [rbx]
    0x21ea356: mov    esi,0x1
    0x21ea35b: mov    rdi,rbx
    0x21ea35e: call   QWORD PTR [rax+0xf8]
    0x21ea364: mov    DWORD PTR [rsp],eax
    0x21ea367: lea    r15,[rsp+0x8]
    0x21ea36c: mov    rsi,rsp
    0x21ea36f: mov    rdi,r15
    0x21ea372: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ea377: mov    rdi,r14
    0x21ea37a: mov    rsi,r15
    0x21ea37d: call   1ea0610 <GameCore::Definition::BarbarianTribeName::SetNumMilitary(GameCore::Optional<int> const&)@plt>
    0x21ea382: mov    rax,QWORD PTR [rbx]
    0x21ea385: mov    esi,0x2
    0x21ea38a: mov    rdi,rbx
    0x21ea38d: call   QWORD PTR [rax+0xd0]
    0x21ea393: cmp    eax,0x5
    0x21ea396: jne    21ea3b2
    0x21ea398: mov    QWORD PTR [rsp],0x0
    0x21ea3a0: lea    r15,[rsp+0x8]
    0x21ea3a5: mov    rsi,rsp
    0x21ea3a8: mov    rdi,r15
    0x21ea3ab: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ea3b0: jmp    21ea3d6
    0x21ea3b2: mov    rax,QWORD PTR [rbx]
    0x21ea3b5: mov    esi,0x2
    0x21ea3ba: mov    rdi,rbx
    0x21ea3bd: call   QWORD PTR [rax+0xf8]
    0x21ea3c3: mov    DWORD PTR [rsp],eax
    0x21ea3c6: lea    r15,[rsp+0x8]
    0x21ea3cb: mov    rsi,rsp
    0x21ea3ce: mov    rdi,r15
    0x21ea3d1: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ea3d6: mov    rdi,r14
    0x21ea3d9: mov    rsi,r15
    0x21ea3dc: call   1e61d60 <GameCore::Definition::BarbarianTribeName::SetNumScouts(GameCore::Optional<int> const&)@plt>
    0x21ea3e1: mov    rax,QWORD PTR [rbx]
    0x21ea3e4: mov    esi,0x3
    0x21ea3e9: mov    rdi,rbx
    0x21ea3ec: call   QWORD PTR [rax+0xd0]
    0x21ea3f2: cmp    eax,0x5
    0x21ea3f5: jne    21ea411
    0x21ea3f7: mov    QWORD PTR [rsp],0x0
    0x21ea3ff: lea    r15,[rsp+0x8]
    0x21ea404: mov    rsi,rsp
    0x21ea407: mov    rdi,r15
    0x21ea40a: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ea40f: jmp    21ea435
    0x21ea411: mov    rax,QWORD PTR [rbx]
    0x21ea414: mov    esi,0x3
    0x21ea419: mov    rdi,rbx
    0x21ea41c: call   QWORD PTR [rax+0xf8]
    0x21ea422: mov    DWORD PTR [rsp],eax
    0x21ea425: lea    r15,[rsp+0x8]
    0x21ea42a: mov    rsi,rsp
    0x21ea42d: mov    rdi,r15
    0x21ea430: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ea435: mov    rdi,r14
    0x21ea438: mov    rsi,r15
    0x21ea43b: call   1e83970 <GameCore::Definition::BarbarianTribeName::SetPercentRangedUnits(GameCore::Optional<int> const&)@plt>
    0x21ea440: mov    rax,QWORD PTR [rbx]
    0x21ea443: mov    esi,0x4
    0x21ea448: mov    rdi,rbx
    0x21ea44b: call   QWORD PTR [rax+0xd0]
    0x21ea451: cmp    eax,0x5
    0x21ea454: jne    21ea45d
    0x21ea456: xor    esi,esi
    0x21ea458: mov    rdi,r14
    0x21ea45b: jmp    21ea474
    0x21ea45d: mov    rax,QWORD PTR [rbx]
    0x21ea460: mov    esi,0x4
    0x21ea465: mov    rdi,rbx
    0x21ea468: call   QWORD PTR [rax+0xe8]
    0x21ea46e: mov    rdi,r14
    0x21ea471: mov    rsi,rax
    0x21ea474: call   1f26f00 <GameCore::Definition::BarbarianTribeName::SetRaidingBehaviorTree(char const*)@plt>
    0x21ea479: mov    rax,QWORD PTR [rbx]
    0x21ea47c: mov    esi,0x5
    0x21ea481: mov    rdi,rbx
    0x21ea484: call   QWORD PTR [rax+0xd0]
    0x21ea48a: cmp    eax,0x5
    0x21ea48d: jne    21ea4a9
    0x21ea48f: mov    QWORD PTR [rsp],0x0
    0x21ea497: lea    r15,[rsp+0x8]
    0x21ea49c: mov    rsi,rsp
    0x21ea49f: mov    rdi,r15
    0x21ea4a2: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ea4a7: jmp    21ea4cd
    0x21ea4a9: mov    rax,QWORD PTR [rbx]
    0x21ea4ac: mov    esi,0x5
    0x21ea4b1: mov    rdi,rbx
    0x21ea4b4: call   QWORD PTR [rax+0xf8]
    0x21ea4ba: mov    DWORD PTR [rsp],eax
    0x21ea4bd: lea    r15,[rsp+0x8]
    0x21ea4c2: mov    rsi,rsp
    0x21ea4c5: mov    rdi,r15
    0x21ea4c8: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ea4cd: mov    rdi,r14
    0x21ea4d0: mov    rsi,r15
    0x21ea4d3: call   1e88870 <GameCore::Definition::BarbarianTribeName::SetRaidingBoldness(GameCore::Optional<int> const&)@plt>
    0x21ea4d8: mov    rax,QWORD PTR [rbx]
    0x21ea4db: mov    esi,0x6
    0x21ea4e0: mov    rdi,rbx
    0x21ea4e3: call   QWORD PTR [rax+0xd0]
    0x21ea4e9: cmp    eax,0x5
    0x21ea4ec: jne    21ea4f5
    0x21ea4ee: xor    esi,esi
    0x21ea4f0: mov    rdi,r14
    0x21ea4f3: jmp    21ea50c
    0x21ea4f5: mov    rax,QWORD PTR [rbx]
    0x21ea4f8: mov    esi,0x6
    0x21ea4fd: mov    rdi,rbx
    0x21ea500: call   QWORD PTR [rax+0xe8]
    0x21ea506: mov    rdi,r14
    0x21ea509: mov    rsi,rax
    0x21ea50c: call   1f061a0 <GameCore::Definition::BarbarianTribeName::SetScoutingBehaviorTree(char const*)@plt>
    0x21ea511: mov    rax,QWORD PTR [rbx]
    0x21ea514: mov    esi,0x7
    0x21ea519: mov    rdi,rbx
    0x21ea51c: call   QWORD PTR [rax+0xe8]
    0x21ea522: mov    rdi,r14
    0x21ea525: mov    rsi,rax
    0x21ea528: call   1f86b40 <GameCore::Definition::BarbarianTribeName::SetTribeDisplayName(char const*)@plt>
    0x21ea52d: mov    rax,QWORD PTR [rbx]
    0x21ea530: mov    esi,0x8
    0x21ea535: mov    rdi,rbx
    0x21ea538: call   QWORD PTR [rax+0xe8]
    0x21ea53e: mov    rdi,r14
    0x21ea541: mov    rsi,rax
    0x21ea544: call   1f659c0 <GameCore::Definition::BarbarianTribeName::SetTribeNameType(char const*)@plt>
    0x21ea549: mov    rax,QWORD PTR [rbx]
    0x21ea54c: mov    esi,0x9
    0x21ea551: mov    rdi,rbx
    0x21ea554: call   QWORD PTR [rax+0xe8]
    0x21ea55a: mov    rdi,r14
    0x21ea55d: mov    rsi,rax
    0x21ea560: call   1f38cf0 <GameCore::Definition::BarbarianTribeName::SetTribeType(char const*)@plt>
    0x21ea565: mov    rax,QWORD PTR [rbx]
    0x21ea568: mov    esi,0xa
    0x21ea56d: mov    rdi,rbx
    0x21ea570: call   QWORD PTR [rax+0xd0]
    0x21ea576: cmp    eax,0x5
    0x21ea579: jne    21ea595
    0x21ea57b: mov    QWORD PTR [rsp],0x0
    0x21ea583: lea    rbx,[rsp+0x8]
    0x21ea588: mov    rsi,rsp
    0x21ea58b: mov    rdi,rbx
    0x21ea58e: call   1f3f760 <GameCore::Optional<int>::Optional(decltype(nullptr) const&)@plt>
    0x21ea593: jmp    21ea5b9
    0x21ea595: mov    rax,QWORD PTR [rbx]
    0x21ea598: mov    esi,0xa
    0x21ea59d: mov    rdi,rbx
    0x21ea5a0: call   QWORD PTR [rax+0xf8]
    0x21ea5a6: mov    DWORD PTR [rsp],eax
    0x21ea5a9: lea    rbx,[rsp+0x8]
    0x21ea5ae: mov    rsi,rsp
    0x21ea5b1: mov    rdi,rbx
    0x21ea5b4: call   1e6a160 <GameCore::Optional<int>::Optional(int const&)@plt>
    0x21ea5b9: mov    rdi,r14
    0x21ea5bc: mov    rsi,rbx
    0x21ea5bf: call   1e12420 <GameCore::Definition::BarbarianTribeName::SetTurnsToWarriorSpawn(GameCore::Optional<int> const&)@plt>
    0x21ea5c4: mov    rax,r14
    0x21ea5c7: add    rsp,0x10
    0x21ea5cb: pop    rbx
    0x21ea5cc: pop    r14
    0x21ea5ce: pop    r15
    0x21ea5d0: ret
    0x21ea5d1: mov    rbx,rax
    0x21ea5d4: mov    rdi,r14
    0x21ea5d7: call   1e79f60 <operator delete(void*)@plt>
    0x21ea5dc: mov    rdi,rbx
    0x21ea5df: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ea2b0";
}
// XP2 pending 0x21ea5f0
const char * GameCore::Definition::BarbarianTribeNameCollectionBuilder::GetBuilderCountSql() {
    /* XP2 assembly
    0x21ea5f0: lea    rax,[rip+0xc4c283]        # 2e3687a <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc5a>
    0x21ea5f7: ret
    */
    throw "TODO: reconstruct 0x21ea5f0";
}
// XP2 pending 0x21ea600
const char * GameCore::Definition::BarbarianTribeNameCollectionBuilder::GetBuilderSql() {
    /* XP2 assembly
    0x21ea600: lea    rax,[rip+0xc4c29c]        # 2e368a3 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xc83>
    0x21ea607: ret
    */
    throw "TODO: reconstruct 0x21ea600";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder
// XP2 pending 0x2283b70
const char * GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder::GetPropertySql() {
    /* XP2 assembly
    0x2283b70: lea    rax,[rip+0xbc139d]        # 2e44f14 <typeinfo name for std::__1::__function::__maybe_derive_from_binary_function<void (GameCore::Player::Instance const*)>+0xf2f4>
    0x2283b77: ret
    */
    throw "TODO: reconstruct 0x2283b70";
}
// XP2 pending 0x2283bd0
void GameCore::Definition::BarbarianTribeNameTribeTypeReferencePropertyBuilder::AssignProperty(GameCore::Definition::BarbarianTribeName * barbarianTribeName, const GameCore::Definition::BarbarianTribe * tribeTypeReference) {
    /* XP2 assembly
    0x2283bd0: jmp    1f210b0 <GameCore::Definition::BarbarianTribeName::SetTribeTypeReference(GameCore::Definition::BarbarianTribe const*)@plt>
    */
    throw "TODO: reconstruct 0x2283bd0";
}
#endif // XP2 scaffold
