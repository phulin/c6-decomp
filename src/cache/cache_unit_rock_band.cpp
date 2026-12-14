
#if 0 // XP2 scaffold
// GameCore::Cache::Unit::RockBand
// XP2 pending 0x2807f10
GameCore::Cache::Unit::RockBand::RockBand(GameCore::Cache::Unit::Instance * pkParent) {
    /* XP2 assembly
    0x2807f10: mov    QWORD PTR [rdi],rsi
    0x2807f13: add    rdi,0x8
    0x2807f17: jmp    1f64c50 <GameCore::UnitRockBand::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2807f10";
}
// XP2 pending 0x2807f20
void GameCore::Cache::Unit::RockBand::Initialize(const GameCore::Unit::RockBand * pkUnitRockBand, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2807f20: xor    edx,edx
    0x2807f22: xor    ecx,ecx
    0x2807f24: jmp    1f2c950 <GameCore::Cache::Unit::RockBand::Update(GameCore::Unit::RockBand const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x2807f20";
}
// XP2 pending 0x2807f30
void GameCore::Cache::Unit::RockBand::Update(const GameCore::Unit::RockBand * pkUnitRockBand, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2807f30: push   r15
    0x2807f32: push   r14
    0x2807f34: push   rbx
    0x2807f35: sub    rsp,0x10
    0x2807f39: mov    r14,rsi
    0x2807f3c: mov    rbx,rdi
    0x2807f3f: test   ecx,ecx
    0x2807f41: je     2807f59
    0x2807f43: mov    r15,rsp
    0x2807f46: mov    rdi,r15
    0x2807f49: call   1f64c50 <GameCore::UnitRockBand::Reflection::Variants1::Variants1()@plt>
    0x2807f4e: mov    rdi,r14
    0x2807f51: mov    rsi,r15
    0x2807f54: call   1e2f770 <GameCore::Cache::Unit::RockBand::Fill(GameCore::Unit::RockBand const*, GameCore::UnitRockBand::Reflection::Variants1*)@plt>
    0x2807f59: add    rbx,0x8
    0x2807f5d: mov    rdi,r14
    0x2807f60: mov    rsi,rbx
    0x2807f63: call   1e2f770 <GameCore::Cache::Unit::RockBand::Fill(GameCore::Unit::RockBand const*, GameCore::UnitRockBand::Reflection::Variants1*)@plt>
    0x2807f68: add    rsp,0x10
    0x2807f6c: pop    rbx
    0x2807f6d: pop    r14
    0x2807f6f: pop    r15
    0x2807f71: ret
    */
    throw "TODO: reconstruct 0x2807f30";
}
// XP2 pending 0x2807fc0
void GameCore::Cache::Unit::RockBand::Update(const GameCore::Cache::UnitRockBand::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2807fc0: movzx  eax,WORD PTR [rsi+0x10]
    0x2807fc4: mov    WORD PTR [rdi+0x10],ax
    0x2807fc8: mov    rax,QWORD PTR [rsi+0x8]
    0x2807fcc: mov    QWORD PTR [rdi+0x8],rax
    0x2807fd0: ret
    */
    throw "TODO: reconstruct 0x2807fc0";
}
// XP2 pending 0x2807fe0
int GameCore::Cache::Unit::RockBand::GetRockBandLevel() const {
    /* XP2 assembly
    0x2807fe0: mov    eax,DWORD PTR [rdi+0x8]
    0x2807fe3: ret
    */
    throw "TODO: reconstruct 0x2807fe0";
}
// XP2 pending 0x2807ff0
int GameCore::Cache::Unit::RockBand::GetAlbumSales() const {
    /* XP2 assembly
    0x2807ff0: mov    eax,DWORD PTR [rdi+0xc]
    0x2807ff3: ret
    */
    throw "TODO: reconstruct 0x2807ff0";
}
// XP2 pending 0x2808000
bool GameCore::Cache::Unit::RockBand::IsMaxLevel() const {
    /* XP2 assembly
    0x2808000: mov    al,BYTE PTR [rdi+0x10]
    0x2808003: ret
    */
    throw "TODO: reconstruct 0x2808000";
}
// XP2 pending 0x2808010
bool GameCore::Cache::Unit::RockBand::IsMaxPromotions() const {
    /* XP2 assembly
    0x2808010: mov    al,BYTE PTR [rdi+0x11]
    0x2808013: ret
    */
    throw "TODO: reconstruct 0x2808010";
}
// XP2 pending 0x2808020
void GameCore::Cache::Unit::RockBand::GetActivationPlots(GameCore::Cache::Unit::PlotList & kPlots, int range) const {
    /* XP2 assembly
    0x2808020: push   rbp
    0x2808021: push   r14
    0x2808023: push   rbx
    0x2808024: sub    rsp,0x10
    0x2808028: mov    r14d,edx
    0x280802b: mov    rbx,rsi
    0x280802e: call   1e0cbe0 <GameCore::Cache::Unit::RockBand::GetUnit() const@plt>
    0x2808033: lea    rbp,[rsp+0x8]
    0x2808038: mov    rdi,rbp
    0x280803b: mov    rsi,rax
    0x280803e: call   1e05490 <GameCore::Cache::Unit::Instance::GetComponentID() const@plt>
    0x2808043: mov    rdi,rbp
    0x2808046: call   1e34320 <GameCore::Unit::CManager::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x280804b: test   rax,rax
    0x280804e: je     2808066
    0x2808050: mov    rdi,rax
    0x2808053: call   1f2e760 <GameCore::Unit::Instance::GetRockBand() const@plt>
    0x2808058: mov    rdi,rax
    0x280805b: mov    rsi,rbx
    0x280805e: mov    edx,r14d
    0x2808061: call   1e9cd80 <GameCore::Unit::RockBand::GetActivationPlots(Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >&, int) const@plt>
    0x2808066: add    rsp,0x10
    0x280806a: pop    rbx
    0x280806b: pop    r14
    0x280806d: pop    rbp
    0x280806e: ret
    */
    throw "TODO: reconstruct 0x2808020";
}
// XP2 pending 0x2808080
void GameCore::Cache::Unit::RockBand::GetAreaHighlightPlots(GameCore::Cache::Unit::PlotList & kPlots) const {
    /* XP2 assembly
    0x2808080: push   rbp
    0x2808081: push   r15
    0x2808083: push   r14
    0x2808085: push   r13
    0x2808087: push   r12
    0x2808089: push   rbx
    0x280808a: sub    rsp,0x28
    0x280808e: mov    QWORD PTR [rsp+0x8],rsi
    0x2808093: mov    QWORD PTR [rsp+0x10],rdi
    0x2808098: call   1e0cbe0 <GameCore::Cache::Unit::RockBand::GetUnit() const@plt>
    0x280809d: test   rax,rax
    0x28080a0: je     2808167
    0x28080a6: mov    rdi,QWORD PTR [rsp+0x8]
    0x28080ab: call   1e27bb0 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::clear()@plt>
    0x28080b0: call   1f35400 <GameCore::Cache::Context::GetMap()@plt>
    0x28080b5: mov    r12,rax
    0x28080b8: mov    rdi,QWORD PTR [rsp+0x10]
    0x28080bd: call   1e0cbe0 <GameCore::Cache::Unit::RockBand::GetUnit() const@plt>
    0x28080c2: mov    rdi,rax
    0x28080c5: call   1fb8948 <GameCore::Cache::Unit::Instance::GetMaxMoves() const@plt>
    0x28080ca: mov    ebp,eax
    0x28080cc: neg    eax
    0x28080ce: mov    DWORD PTR [rsp],eax
    0x28080d1: cmp    ebp,eax
    0x28080d3: jl     2808167
    0x28080d9: mov    eax,ebp
    0x28080db: not    eax
    0x28080dd: mov    DWORD PTR [rsp+0x4],eax
    0x28080e1: lea    rbx,[rsp+0x20]
    0x28080e6: mov    eax,DWORD PTR [rsp]
    0x28080e9: mov    r14d,eax
    0x28080ec: nop    DWORD PTR [rax+0x0]
    0x28080f0: mov    r13d,DWORD PTR [rsp+0x4]
    0x28080f5: cmp    ebp,DWORD PTR [rsp]
    0x28080f8: jl     280815b
    0x28080fa: nop    WORD PTR [rax+rax*1+0x0]
    0x2808100: add    r13d,0x1
    0x2808104: mov    rdi,QWORD PTR [rsp+0x10]
    0x2808109: call   1e0cbe0 <GameCore::Cache::Unit::RockBand::GetUnit() const@plt>
    0x280810e: mov    rdi,rbx
    0x2808111: mov    rsi,rax
    0x2808114: call   1e11a40 <GameCore::Cache::Unit::Instance::GetLocation() const@plt>
    0x2808119: mov    rdi,r12
    0x280811c: mov    rsi,rbx
    0x280811f: mov    edx,r14d
    0x2808122: mov    ecx,r13d
    0x2808125: mov    r8d,ebp
    0x2808128: call   1eec2c0 <GameCore::Cache::Map::Instance::GetPlotFromDeltaWithRangeCheck(GameCore::PlotCoord, int, int, int) const@plt>
    0x280812d: test   rax,rax
    0x2808130: je     2808156
    0x2808132: mov    rdi,rax
    0x2808135: call   1fb8d18 <GameCore::Map::Plot::Instance::GetIndex() const@plt>
    0x280813a: lea    r15,[rsp+0x18]
    0x280813f: mov    rdi,r15
    0x2808142: mov    esi,eax
    0x2808144: call   1f2f790 <GameCore::Unit::Movement::PlotEntry::PlotEntry(int)@plt>
    0x2808149: mov    rdi,QWORD PTR [rsp+0x8]
    0x280814e: mov    rsi,r15
    0x2808151: call   1e48a30 <Types::Vector<GameCore::Unit::Movement::PlotEntry, Types::LinearAlloc::DefaultInline<GameCore::Unit::Movement::PlotEntry, 256u, 51u, 0u> >::push_back(GameCore::Unit::Movement::PlotEntry&&)@plt>
    0x2808156: cmp    r13d,ebp
    0x2808159: jl     2808100
    0x280815b: lea    eax,[r14+0x1]
    0x280815f: cmp    r14d,ebp
    0x2808162: mov    r14d,eax
    0x2808165: jl     28080f0
    0x2808167: add    rsp,0x28
    0x280816b: pop    rbx
    0x280816c: pop    r12
    0x280816e: pop    r13
    0x2808170: pop    r14
    0x2808172: pop    r15
    0x2808174: pop    rbp
    0x2808175: ret
    */
    throw "TODO: reconstruct 0x2808080";
}
// XP2 pending 0x2808070
GameCore::Cache::Unit::Instance * GameCore::Cache::Unit::RockBand::GetUnit() const {
    /* XP2 assembly
    0x2808070: mov    rax,QWORD PTR [rdi]
    0x2808073: ret
    */
    throw "TODO: reconstruct 0x2808070";
}
// XP2 pending 0x2807f80
void GameCore::Cache::Unit::RockBand::Fill(const GameCore::Unit::RockBand * pkUnitRockBand, GameCore::UnitRockBand::Reflection::Variants1 * pkBuffer) {
    /* XP2 assembly
    0x2807f80: push   r14
    0x2807f82: push   rbx
    0x2807f83: push   rax
    0x2807f84: mov    r14,rsi
    0x2807f87: mov    rbx,rdi
    0x2807f8a: call   1fb8a20 <GameCore::Unit::RockBand::GetLevel() const@plt>
    0x2807f8f: mov    DWORD PTR [r14],eax
    0x2807f92: mov    rdi,rbx
    0x2807f95: call   1fb89f8 <GameCore::Unit::RockBand::GetAlbumSales() const@plt>
    0x2807f9a: mov    DWORD PTR [r14+0x4],eax
    0x2807f9e: mov    rdi,rbx
    0x2807fa1: call   1fb9438 <GameCore::Unit::RockBand::IsMaxLevel() const@plt>
    0x2807fa6: mov    BYTE PTR [r14+0x8],al
    0x2807faa: mov    rdi,rbx
    0x2807fad: call   1fb8af8 <GameCore::Unit::RockBand::IsMaxPromotions() const@plt>
    0x2807fb2: mov    BYTE PTR [r14+0x9],al
    0x2807fb6: add    rsp,0x8
    0x2807fba: pop    rbx
    0x2807fbb: pop    r14
    0x2807fbd: ret
    */
    throw "TODO: reconstruct 0x2807f80";
}
#endif // XP2 scaffold
