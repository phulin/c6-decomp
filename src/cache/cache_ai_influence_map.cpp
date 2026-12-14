
#if 0 // XP2 scaffold
// GameCore::Cache::AI::InfluenceMap
// XP2 pending 0x27086f0
GameCore::Cache::AI::InfluenceMap::InfluenceMap(GameCore::Cache::Player::Instance * pkParent) {
    /* XP2 assembly
    0x27086f0: mov    QWORD PTR [rdi],rsi
    0x27086f3: add    rdi,0x8
    0x27086f7: jmp    1ed74e0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x27086f0";
}
// XP2 pending 0x2708700
GameCore::Cache::AI::InfluenceMap::~InfluenceMap() {
    /* XP2 assembly
    0x2708700: add    rdi,0x8
    0x2708704: jmp    1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2708700";
}
// XP2 pending 0x2708710
void GameCore::Cache::AI::InfluenceMap::Initialize(const GameCore::AI::InfluenceMap * pkMap) {
    /* XP2 assembly
    0x2708710: xor    edx,edx
    0x2708712: jmp    1e58180 <GameCore::Cache::AI::InfluenceMap::Update(GameCore::AI::InfluenceMap const*, bool)@plt>
    */
    throw "TODO: reconstruct 0x2708710";
}
// XP2 pending 0x2708810
void GameCore::Cache::AI::InfluenceMap::Uninitialize() {
    /* XP2 assembly
    0x2708810: ret
    */
    throw "TODO: reconstruct 0x2708810";
}
// XP2 pending 0x2708720
void GameCore::Cache::AI::InfluenceMap::Update(const GameCore::AI::InfluenceMap * pkInfluenceMap, bool bSyncCheck) {
    /* XP2 assembly
    0x2708720: push   r15
    0x2708722: push   r14
    0x2708724: push   r13
    0x2708726: push   r12
    0x2708728: push   rbx
    0x2708729: sub    rsp,0x20
    0x270872d: mov    r14,rsi
    0x2708730: mov    r12,rdi
    0x2708733: test   edx,edx
    0x2708735: je     27087a8
    0x2708737: mov    rdi,r14
    0x270873a: call   1e97850 <GameCore::AI::InfluenceMap::NumCells() const@plt>
    0x270873f: mov    ebx,eax
    0x2708741: lea    r13,[rsp+0x8]
    0x2708746: mov    rdi,r13
    0x2708749: call   1ed74e0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270874e: mov    r15d,ebx
    0x2708751: mov    rdi,r13
    0x2708754: mov    rsi,r15
    0x2708757: call   1e3d9d0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x270875c: mov    rdi,r14
    0x270875f: call   1e53020 <GameCore::AI::InfluenceMap::front() const@plt>
    0x2708764: test   rax,rax
    0x2708767: je     270879e
    0x2708769: lea    rdi,[rsp+0x8]
    0x270876e: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2708773: cmp    eax,r15d
    0x2708776: jne    270879e
    0x2708778: lea    rdi,[rsp+0x8]
    0x270877d: call   1e37920 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2708782: mov    rbx,rax
    0x2708785: mov    rdi,r14
    0x2708788: call   1e53020 <GameCore::AI::InfluenceMap::front() const@plt>
    0x270878d: add    r15,r15
    0x2708790: mov    rdi,rbx
    0x2708793: mov    rsi,rax
    0x2708796: mov    rdx,r15
    0x2708799: call   1e25e30 <memcpy@plt>
    0x270879e: lea    rdi,[rsp+0x8]
    0x27087a3: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27087a8: mov    rdi,r14
    0x27087ab: call   1e97850 <GameCore::AI::InfluenceMap::NumCells() const@plt>
    0x27087b0: add    r12,0x8
    0x27087b4: mov    ebx,eax
    0x27087b6: mov    rdi,r12
    0x27087b9: mov    rsi,rbx
    0x27087bc: call   1e3d9d0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27087c1: mov    rdi,r14
    0x27087c4: call   1e53020 <GameCore::AI::InfluenceMap::front() const@plt>
    0x27087c9: mov    r14,rax
    0x27087cc: test   r14,r14
    0x27087cf: je     27087ea
    0x27087d1: mov    rdi,r12
    0x27087d4: call   1e37920 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27087d9: add    rbx,rbx
    0x27087dc: mov    rdi,rax
    0x27087df: mov    rsi,r14
    0x27087e2: mov    rdx,rbx
    0x27087e5: call   1e25e30 <memcpy@plt>
    0x27087ea: add    rsp,0x20
    0x27087ee: pop    rbx
    0x27087ef: pop    r12
    0x27087f1: pop    r13
    0x27087f3: pop    r14
    0x27087f5: pop    r15
    0x27087f7: ret
    0x27087f8: mov    rbx,rax
    0x27087fb: lea    rdi,[rsp+0x8]
    0x2708800: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2708805: mov    rdi,rbx
    0x2708808: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2708720";
}
// XP2 pending 0x2708820
void GameCore::Cache::AI::InfluenceMap::Update(const GameCore::Cache::AI::InfluenceMap::ShortArray & kArray) {
    /* XP2 assembly
    0x2708820: add    rdi,0x8
    0x2708824: jmp    1e699a0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x2708820";
}
// XP2 pending 0x2c898f0
uint GameCore::Cache::AI::InfluenceMap::NumCells() const {
    /* XP2 assembly
    0x2c898f0: add    rdi,0x8
    0x2c898f4: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x2c898f0";
}
// XP2 pending 0x2708890
int GameCore::Cache::AI::InfluenceMap::Find(uint index) const {
    /* XP2 assembly
    0x2708890: push   rbp
    0x2708891: push   rbx
    0x2708892: push   rax
    0x2708893: mov    ebp,esi
    0x2708895: mov    rbx,rdi
    0x2708898: add    rbx,0x8
    0x270889c: mov    rdi,rbx
    0x270889f: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x27088a4: mov    ecx,eax
    0x27088a6: mov    eax,0xffffffff
    0x27088ab: cmp    ecx,ebp
    0x27088ad: jbe    27088bc
    0x27088af: mov    esi,ebp
    0x27088b1: mov    rdi,rbx
    0x27088b4: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x27088b9: movsx  eax,WORD PTR [rax]
    0x27088bc: add    rsp,0x8
    0x27088c0: pop    rbx
    0x27088c1: pop    rbp
    0x27088c2: ret
    */
    throw "TODO: reconstruct 0x2708890";
}
// XP2 pending 0x27088d0
int GameCore::Cache::AI::InfluenceMap::Find(GameCore::PlotCoord plot) const {
    /* XP2 assembly
    0x27088d0: xor    eax,eax
    0x27088d2: ret
    */
    throw "TODO: reconstruct 0x27088d0";
}
// XP2 pending 0x2708830
void GameCore::Cache::AI::InfluenceMap::Fill(const GameCore::AI::InfluenceMap * pkInfluenceMap, GameCore::Cache::AI::InfluenceMap::ShortArray * pkBuffer) {
    /* XP2 assembly
    0x2708830: push   r15
    0x2708832: push   r14
    0x2708834: push   rbx
    0x2708835: mov    r15,rsi
    0x2708838: mov    r14,rdi
    0x270883b: call   1e97850 <GameCore::AI::InfluenceMap::NumCells() const@plt>
    0x2708840: mov    ebx,eax
    0x2708842: mov    rdi,r15
    0x2708845: mov    rsi,rbx
    0x2708848: call   1e3d9d0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x270884d: mov    rdi,r14
    0x2708850: call   1e53020 <GameCore::AI::InfluenceMap::front() const@plt>
    0x2708855: test   rax,rax
    0x2708858: je     2708883
    0x270885a: mov    rdi,r15
    0x270885d: call   1e37920 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2708862: mov    r15,rax
    0x2708865: mov    rdi,r14
    0x2708868: call   1e53020 <GameCore::AI::InfluenceMap::front() const@plt>
    0x270886d: add    rbx,rbx
    0x2708870: mov    rdi,r15
    0x2708873: mov    rsi,rax
    0x2708876: mov    rdx,rbx
    0x2708879: pop    rbx
    0x270887a: pop    r14
    0x270887c: pop    r15
    0x270887e: jmp    1e25e30 <memcpy@plt>
    0x2708883: pop    rbx
    0x2708884: pop    r14
    0x2708886: pop    r15
    0x2708888: ret
    */
    throw "TODO: reconstruct 0x2708830";
}
#endif // XP2 scaffold
