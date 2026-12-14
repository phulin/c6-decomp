
#if 0 // XP2 scaffold
// GameCore::Cache::City::Culture
// XP2 pending 0x27153c0
GameCore::Cache::City::Culture::Culture(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x27153c0: mov    QWORD PTR [rdi],rsi
    0x27153c3: add    rdi,0x8
    0x27153c7: jmp    1f35380 <GameCore::Cache::City::Culture::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27153c0";
}
// XP2 pending 0x27153d0
void GameCore::Cache::City::Culture::Initialize(const GameCore::City::Culture * pkCityCulture, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27153d0: lea    rax,[rdi+0x8]
    0x27153d4: mov    rdi,rsi
    0x27153d7: mov    rsi,rax
    0x27153da: jmp    1ef5370 <GameCore::Cache::City::Culture::Fill(GameCore::City::Culture const*, GameCore::Cache::City::Culture::Values&)@plt>
    */
    throw "TODO: reconstruct 0x27153d0";
}
// XP2 pending 0x2715460
void GameCore::Cache::City::Culture::Update(const GameCore::City::Culture * pkCityCulture, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2715460: push   r14
    0x2715462: push   rbx
    0x2715463: push   rax
    0x2715464: mov    r14,rsi
    0x2715467: mov    rbx,rdi
    0x271546a: test   ecx,ecx
    0x271546c: je     2715476
    0x271546e: mov    rdi,r14
    0x2715471: call   1f02560 <GameCore::Cache::City::Culture::Check(GameCore::City::Culture const*, GameCore::Cache::City::Culture::Values const&)@plt>
    0x2715476: add    rbx,0x8
    0x271547a: mov    rdi,r14
    0x271547d: mov    rsi,rbx
    0x2715480: add    rsp,0x8
    0x2715484: pop    rbx
    0x2715485: pop    r14
    0x2715487: jmp    1ef5370 <GameCore::Cache::City::Culture::Fill(GameCore::City::Culture const*, GameCore::Cache::City::Culture::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2715460";
}
// XP2 pending 0x27154c0
void GameCore::Cache::City::Culture::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x27154c0: push   rax
    0x27154c1: cmp    DWORD PTR [rsi+0x140],0x3
    0x27154c8: jne    27154da
    0x27154ca: add    rsi,0x144
    0x27154d1: add    rdi,0x8
    0x27154d5: call   1f64f60 <GameCore::Cache::City::Culture::Values::operator=(GameCore::Cache::City::Culture::Values const&)@plt>
    0x27154da: pop    rax
    0x27154db: ret
    */
    throw "TODO: reconstruct 0x27154c0";
}
// XP2 pending 0x27154e0
GameCore::Cache::City::Instance * GameCore::Cache::City::Culture::GetCity() const {
    /* XP2 assembly
    0x27154e0: mov    rax,QWORD PTR [rdi]
    0x27154e3: ret
    */
    throw "TODO: reconstruct 0x27154e0";
}
// XP2 pending 0x27154f0
int GameCore::Cache::City::Culture::GetTurnsUntilExpansion() const {
    /* XP2 assembly
    0x27154f0: mov    eax,DWORD PTR [rdi+0x8]
    0x27154f3: ret
    */
    throw "TODO: reconstruct 0x27154f0";
}
// XP2 pending 0x2715500
int GameCore::Cache::City::Culture::GetNextPlotCultureCost() const {
    /* XP2 assembly
    0x2715500: mov    eax,DWORD PTR [rdi+0x10]
    0x2715503: ret
    */
    throw "TODO: reconstruct 0x2715500";
}
// XP2 pending 0x2715510
int GameCore::Cache::City::Culture::GetNextPlot() const {
    /* XP2 assembly
    0x2715510: mov    eax,DWORD PTR [rdi+0xc]
    0x2715513: ret
    */
    throw "TODO: reconstruct 0x2715510";
}
// XP2 pending 0x2715520
GameCore::FixedPoint GameCore::Cache::City::Culture::GetCurrentCulture() const {
    /* XP2 assembly
    0x2715520: push   rbx
    0x2715521: mov    rbx,rdi
    0x2715524: add    rsi,0x14
    0x2715528: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271552d: mov    rax,rbx
    0x2715530: pop    rbx
    0x2715531: ret
    */
    throw "TODO: reconstruct 0x2715520";
}
// XP2 pending 0x2715540
GameCore::FixedPoint GameCore::Cache::City::Culture::GetCultureYield() const {
    /* XP2 assembly
    0x2715540: push   rbx
    0x2715541: mov    rbx,rdi
    0x2715544: add    rsi,0x18
    0x2715548: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x271554d: mov    rax,rbx
    0x2715550: pop    rbx
    0x2715551: ret
    */
    throw "TODO: reconstruct 0x2715540";
}
// XP2 pending 0x2715560
int GameCore::Cache::City::Culture::GetTourism() const {
    /* XP2 assembly
    0x2715560: mov    eax,DWORD PTR [rdi+0x1c]
    0x2715563: ret
    */
    throw "TODO: reconstruct 0x2715560";
}
// XP2 pending 0x27153e0
void GameCore::Cache::City::Culture::Fill(const GameCore::City::Culture * pkCityCulture, GameCore::Cache::City::Culture::Values & kValues) {
    /* XP2 assembly
    0x27153e0: push   r15
    0x27153e2: push   r14
    0x27153e4: push   rbx
    0x27153e5: sub    rsp,0x10
    0x27153e9: mov    r14,rsi
    0x27153ec: mov    rbx,rdi
    0x27153ef: call   1f874a0 <GameCore::City::Culture::GetTurnsLeft() const@plt>
    0x27153f4: mov    DWORD PTR [r14],eax
    0x27153f7: lea    r15,[rsp+0x8]
    0x27153fc: mov    rdi,r15
    0x27153ff: mov    rsi,rbx
    0x2715402: call   1f771e0 <GameCore::City::Culture::GetCultureYield() const@plt>
    0x2715407: lea    rdi,[r14+0x10]
    0x271540b: mov    rsi,r15
    0x271540e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2715413: mov    r15,rsp
    0x2715416: mov    rdi,r15
    0x2715419: mov    rsi,rbx
    0x271541c: call   1e76060 <GameCore::City::Culture::GetCurrentCityCulture() const@plt>
    0x2715421: lea    rdi,[r14+0xc]
    0x2715425: mov    rsi,r15
    0x2715428: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x271542d: mov    rdi,rbx
    0x2715430: call   1f7bc50 <GameCore::City::Culture::GetCultureCostNextPlot() const@plt>
    0x2715435: mov    DWORD PTR [r14+0x8],eax
    0x2715439: mov    rdi,rbx
    0x271543c: call   1eaaef0 <GameCore::City::Culture::GetTourism() const@plt>
    0x2715441: mov    DWORD PTR [r14+0x14],eax
    0x2715445: mov    rdi,rbx
    0x2715448: call   1f5f300 <GameCore::City::Culture::GetNextPlot() const@plt>
    0x271544d: mov    DWORD PTR [r14+0x4],eax
    0x2715451: add    rsp,0x10
    0x2715455: pop    rbx
    0x2715456: pop    r14
    0x2715458: pop    r15
    0x271545a: ret
    */
    throw "TODO: reconstruct 0x27153e0";
}
// XP2 pending 0x2715490
void GameCore::Cache::City::Culture::Check(const GameCore::City::Culture * pkCityCulture, const GameCore::Cache::City::Culture::Values & kValues) {
    /* XP2 assembly
    0x2715490: push   r14
    0x2715492: push   rbx
    0x2715493: sub    rsp,0x18
    0x2715497: mov    rbx,rdi
    0x271549a: mov    r14,rsp
    0x271549d: mov    rdi,r14
    0x27154a0: call   1f35380 <GameCore::Cache::City::Culture::Values::Values()@plt>
    0x27154a5: mov    rdi,rbx
    0x27154a8: mov    rsi,r14
    0x27154ab: call   1ef5370 <GameCore::Cache::City::Culture::Fill(GameCore::City::Culture const*, GameCore::Cache::City::Culture::Values&)@plt>
    0x27154b0: add    rsp,0x18
    0x27154b4: pop    rbx
    0x27154b5: pop    r14
    0x27154b7: ret
    */
    throw "TODO: reconstruct 0x2715490";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::Culture::Values
// XP2 pending 0x2715570
GameCore::Cache::City::Culture::Values::Values() {
    /* XP2 assembly
    0x2715570: jmp    1f5d6c0 <GameCore::CityCulture::Reflection::Variants1::Variants1()@plt>
    */
    throw "TODO: reconstruct 0x2715570";
}
// XP2 pending 0x2715580
GameCore::Cache::City::Culture::Values & GameCore::Cache::City::Culture::Values::operator=(const GameCore::Cache::City::Culture::Values &) {
    /* XP2 assembly
    0x2715580: push   rbx
    0x2715581: mov    rbx,rdi
    0x2715584: call   1e02d10 <GameCore::CityCulture::Reflection::Variants1::operator=(GameCore::CityCulture::Reflection::Variants1 const&)@plt>
    0x2715589: mov    rax,rbx
    0x271558c: pop    rbx
    0x271558d: ret
    */
    throw "TODO: reconstruct 0x2715580";
}
#endif // XP2 scaffold
