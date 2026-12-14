
#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Experience
// XP2 pending 0x27f4620
GameCore::Cache::Unit::Experience::~Experience() {
    /* XP2 assembly
    0x27f4620: add    rdi,0x8
    0x27f4624: jmp    1e16c60 <GameCore::Cache::Unit::Experience::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x27f4620";
}
// XP2 pending 0x2801430
GameCore::Cache::Unit::Experience::Experience(GameCore::Cache::Unit::Instance * pkParent) {
    /* XP2 assembly
    0x2801430: mov    QWORD PTR [rdi],rsi
    0x2801433: add    rdi,0x8
    0x2801437: jmp    1e99110 <GameCore::Cache::Unit::Experience::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x2801430";
}
// XP2 pending 0x2801440
void GameCore::Cache::Unit::Experience::Initialize(const GameCore::Unit::Experience * pkUnitExperience, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2801440: xor    edx,edx
    0x2801442: xor    ecx,ecx
    0x2801444: jmp    1eecd00 <GameCore::Cache::Unit::Experience::Update(GameCore::Unit::Experience const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x2801440";
}
// XP2 pending 0x2801450
void GameCore::Cache::Unit::Experience::Update(const GameCore::Unit::Experience * pkUnitExperience, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2801450: push   r14
    0x2801452: push   rbx
    0x2801453: push   rax
    0x2801454: mov    r14,rsi
    0x2801457: mov    rbx,rdi
    0x280145a: test   ecx,ecx
    0x280145c: je     2801466
    0x280145e: mov    rdi,r14
    0x2801461: call   1eb51c0 <GameCore::Cache::Unit::Experience::Check(GameCore::Unit::Experience const*, GameCore::Cache::Unit::Experience::Values const&)@plt>
    0x2801466: add    rbx,0x8
    0x280146a: mov    rdi,r14
    0x280146d: mov    rsi,rbx
    0x2801470: add    rsp,0x8
    0x2801474: pop    rbx
    0x2801475: pop    r14
    0x2801477: jmp    1e40570 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::Cache::Unit::Experience::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2801450";
}
// XP2 pending 0x2801520
void GameCore::Cache::Unit::Experience::Update(const GameCore::Cache::UnitExperience::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2801520: push   r14
    0x2801522: push   rbx
    0x2801523: push   rax
    0x2801524: lea    r14,[rsi+0x8]
    0x2801528: add    rsi,0x20
    0x280152c: lea    rbx,[rdi+0x8]
    0x2801530: add    rdi,0x20
    0x2801534: call   1eb2380 <GameCore::UnitExperience::Reflection::Variants1::operator=(GameCore::UnitExperience::Reflection::Variants1 const&)@plt>
    0x2801539: mov    rdi,rbx
    0x280153c: mov    rsi,r14
    0x280153f: add    rsp,0x8
    0x2801543: pop    rbx
    0x2801544: pop    r14
    0x2801546: jmp    1ef5aa0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x2801520";
}
// XP2 pending 0x28015b0
int GameCore::Cache::Unit::Experience::GetExperiencePoints() const {
    /* XP2 assembly
    0x28015b0: mov    eax,DWORD PTR [rdi+0x20]
    0x28015b3: ret
    */
    throw "TODO: reconstruct 0x28015b0";
}
// XP2 pending 0x28015c0
int GameCore::Cache::Unit::Experience::GetExperienceForNextLevel() const {
    /* XP2 assembly
    0x28015c0: mov    eax,DWORD PTR [rdi+0x24]
    0x28015c3: ret
    */
    throw "TODO: reconstruct 0x28015c0";
}
// XP2 pending 0x28015d0
int GameCore::Cache::Unit::Experience::GetLevel() const {
    /* XP2 assembly
    0x28015d0: mov    eax,DWORD PTR [rdi+0x28]
    0x28015d3: ret
    */
    throw "TODO: reconstruct 0x28015d0";
}
// XP2 pending 0x27b09d0
bool GameCore::Cache::Unit::Experience::HasPromotion(GameCore::UnitPromotionTypes ePromotion) const {
    /* XP2 assembly
    0x27b09d0: push   rbp
    0x27b09d1: push   rbx
    0x27b09d2: push   rax
    0x27b09d3: mov    ebp,esi
    0x27b09d5: mov    rbx,rdi
    0x27b09d8: add    rbx,0x8
    0x27b09dc: mov    rdi,rbx
    0x27b09df: call   1e6e4b0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27b09e4: cmp    eax,ebp
    0x27b09e6: jbe    27b09fb
    0x27b09e8: movsxd rsi,ebp
    0x27b09eb: mov    rdi,rbx
    0x27b09ee: call   1e68000 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27b09f3: cmp    BYTE PTR [rax],0x0
    0x27b09f6: setne  al
    0x27b09f9: jmp    27b09fd
    0x27b09fb: xor    eax,eax
    0x27b09fd: add    rsp,0x8
    0x27b0a01: pop    rbx
    0x27b0a02: pop    rbp
    0x27b0a03: ret
    */
    throw "TODO: reconstruct 0x27b09d0";
}
// XP2 pending 0x28015e0
void GameCore::Cache::Unit::Experience::GetPromotions(GameCore::Cache::Unit::Experience::PromotionTypeArray & kPromotions) const {
    /* XP2 assembly
    0x28015e0: push   r15
    0x28015e2: push   r14
    0x28015e4: push   r13
    0x28015e6: push   r12
    0x28015e8: push   rbx
    0x28015e9: sub    rsp,0x10
    0x28015ed: mov    r14,rsi
    0x28015f0: mov    rbx,rdi
    0x28015f3: add    rbx,0x8
    0x28015f7: mov    rdi,rbx
    0x28015fa: call   1e5cd30 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x28015ff: mov    r15,rax
    0x2801602: mov    rdi,rbx
    0x2801605: call   1e1da40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x280160a: mov    r13,rax
    0x280160d: cmp    r15,r13
    0x2801610: je     280163f
    0x2801612: sub    r13,r15
    0x2801615: xor    ebx,ebx
    0x2801617: lea    r12,[rsp+0xc]
    0x280161c: nop    DWORD PTR [rax+0x0]
    0x2801620: cmp    BYTE PTR [r15+rbx*1],0x0
    0x2801625: je     2801636
    0x2801627: mov    DWORD PTR [rsp+0xc],ebx
    0x280162b: mov    rdi,r14
    0x280162e: mov    rsi,r12
    0x2801631: call   1f58da0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::UnitPromotionTypes&&)@plt>
    0x2801636: add    rbx,0x1
    0x280163a: cmp    r13,rbx
    0x280163d: jne    2801620
    0x280163f: add    rsp,0x10
    0x2801643: pop    rbx
    0x2801644: pop    r12
    0x2801646: pop    r13
    0x2801648: pop    r14
    0x280164a: pop    r15
    0x280164c: ret
    */
    throw "TODO: reconstruct 0x28015e0";
}
// XP2 pending 0x2801660
const char * GameCore::Cache::Unit::Experience::GetVeteranName() const {
    /* XP2 assembly
    0x2801660: add    rdi,0x30
    0x2801664: jmp    1f3d700 <String::Base<(String::Encoding)1>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x2801660";
}
// XP2 pending 0x2801650
GameCore::Cache::Unit::Instance * GameCore::Cache::Unit::Experience::GetUnit() const {
    /* XP2 assembly
    0x2801650: mov    rax,QWORD PTR [rdi]
    0x2801653: ret
    */
    throw "TODO: reconstruct 0x2801650";
}
// XP2 pending 0x28015a0
void GameCore::Cache::Unit::Experience::Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::UnitExperience::Reflection::Constants1 * pkBuffer) {
    /* XP2 assembly
    0x28015a0: ret
    */
    throw "TODO: reconstruct 0x28015a0";
}
// XP2 pending 0x2801550
void GameCore::Cache::Unit::Experience::Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::UnitExperience::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2801550: push   r14
    0x2801552: push   rbx
    0x2801553: push   rax
    0x2801554: mov    r14,rsi
    0x2801557: mov    rbx,rdi
    0x280155a: call   1fb95f8 <GameCore::Unit::Experience::GetExperiencePoints() const@plt>
    0x280155f: mov    DWORD PTR [r14],eax
    0x2801562: mov    rdi,rbx
    0x2801565: call   1fb9348 <GameCore::Unit::Experience::GetExperienceForNextLevel() const@plt>
    0x280156a: mov    DWORD PTR [r14+0x4],eax
    0x280156e: mov    rdi,rbx
    0x2801571: call   1f5d1b0 <GameCore::Unit::Experience::GetLevel() const@plt>
    0x2801576: mov    DWORD PTR [r14+0x8],eax
    0x280157a: mov    rdi,rbx
    0x280157d: call   1f24320 <GameCore::Unit::Experience::GetVeteranName() const@plt>
    0x2801582: lea    rdi,[r14+0x10]
    0x2801586: mov    rsi,rax
    0x2801589: add    rsp,0x8
    0x280158d: pop    rbx
    0x280158e: pop    r14
    0x2801590: jmp    1e67f40 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1> const&)@plt>
    */
    throw "TODO: reconstruct 0x2801550";
}
// XP2 pending 0x28014d0
void GameCore::Cache::Unit::Experience::Fill(const GameCore::Unit::Experience * pkUnitExperience, GameCore::Cache::Unit::Experience::Values & kValues) {
    /* XP2 assembly
    0x28014d0: push   r15
    0x28014d2: push   r14
    0x28014d4: push   rbx
    0x28014d5: mov    r14,rsi
    0x28014d8: mov    rbx,rdi
    0x28014db: lea    rsi,[r14+0x18]
    0x28014df: call   1f377b0 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::UnitExperience::Reflection::Variants1*)@plt>
    0x28014e4: mov    r15d,DWORD PTR [rbx+0x48]
    0x28014e8: mov    rdi,r14
    0x28014eb: mov    rsi,r15
    0x28014ee: call   1ea5b40 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x28014f3: mov    rdi,r14
    0x28014f6: call   1efab60 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x28014fb: mov    r14,rax
    0x28014fe: add    rbx,0x30
    0x2801502: mov    rdi,rbx
    0x2801505: call   1f02b50 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x280150a: mov    rdi,r14
    0x280150d: mov    rsi,rax
    0x2801510: mov    rdx,r15
    0x2801513: pop    rbx
    0x2801514: pop    r14
    0x2801516: pop    r15
    0x2801518: jmp    1e25e30 <memcpy@plt>
    */
    throw "TODO: reconstruct 0x28014d0";
}
// XP2 pending 0x2801480
void GameCore::Cache::Unit::Experience::Check(const GameCore::Unit::Experience * pkUnitExperience, const GameCore::Cache::Unit::Experience::Values & kValues) {
    /* XP2 assembly
    0x2801480: push   r14
    0x2801482: push   rbx
    0x2801483: sub    rsp,0x38
    0x2801487: mov    rbx,rdi
    0x280148a: lea    r14,[rsp+0x8]
    0x280148f: mov    rdi,r14
    0x2801492: call   1e99110 <GameCore::Cache::Unit::Experience::Values::Values()@plt>
    0x2801497: mov    rdi,rbx
    0x280149a: mov    rsi,r14
    0x280149d: call   1e40570 <GameCore::Cache::Unit::Experience::Fill(GameCore::Unit::Experience const*, GameCore::Cache::Unit::Experience::Values&)@plt>
    0x28014a2: lea    rdi,[rsp+0x8]
    0x28014a7: call   1e16c60 <GameCore::Cache::Unit::Experience::Values::~Values()@plt>
    0x28014ac: add    rsp,0x38
    0x28014b0: pop    rbx
    0x28014b1: pop    r14
    0x28014b3: ret
    0x28014b4: mov    rbx,rax
    0x28014b7: lea    rdi,[rsp+0x8]
    0x28014bc: call   1e16c60 <GameCore::Cache::Unit::Experience::Values::~Values()@plt>
    0x28014c1: mov    rdi,rbx
    0x28014c4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2801480";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Unit::Experience::Values
// XP2 pending 0x27f4660
GameCore::Cache::Unit::Experience::Values::~Values() {
    /* XP2 assembly
    0x27f4660: push   rbx
    0x27f4661: mov    rbx,rdi
    0x27f4664: lea    rdi,[rbx+0x18]
    0x27f4668: call   1e9c580 <GameCore::UnitExperience::Reflection::Variants1::~Variants1()@plt>
    0x27f466d: mov    rdi,rbx
    0x27f4670: pop    rbx
    0x27f4671: jmp    1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27f4660";
}
// XP2 pending 0x2801670
GameCore::Cache::Unit::Experience::Values::Values() {
    /* XP2 assembly
    0x2801670: push   r14
    0x2801672: push   rbx
    0x2801673: push   rax
    0x2801674: mov    rbx,rdi
    0x2801677: call   1eb0050 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280167c: lea    rdi,[rbx+0x18]
    0x2801680: call   1dfe5b0 <GameCore::UnitExperience::Reflection::Variants1::Variants1()@plt>
    0x2801685: add    rsp,0x8
    0x2801689: pop    rbx
    0x280168a: pop    r14
    0x280168c: ret
    0x280168d: mov    r14,rax
    0x2801690: mov    rdi,rbx
    0x2801693: call   1f422f0 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2801698: mov    rdi,r14
    0x280169b: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2801670";
}
#endif // XP2 scaffold
