
#if 0 // XP2 scaffold
// GameCore::Cache::City::Gold
// XP2 pending 0x2719870
GameCore::Cache::City::Gold::Gold(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x2719870: mov    QWORD PTR [rdi],rsi
    0x2719873: ret
    */
    throw "TODO: reconstruct 0x2719870";
}
// XP2 pending 0x2719880
void GameCore::Cache::City::Gold::Initialize(const GameCore::City::Gold * pkCityGold, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x2719880: ret
    */
    throw "TODO: reconstruct 0x2719880";
}
// XP2 pending 0x27198a0
void GameCore::Cache::City::Gold::Update(const GameCore::City::Gold * pkCityGold, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27198a0: ret
    */
    throw "TODO: reconstruct 0x27198a0";
}
// XP2 pending 0x27198c0
void GameCore::Cache::City::Gold::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    /* XP2 assembly
    0x27198c0: cmp    DWORD PTR [rsi+0x15c],0x3
    0x27198c7: jne    27198d2
    0x27198c9: mov    al,BYTE PTR [rsi+0x160]
    0x27198cf: mov    BYTE PTR [rdi+0x8],al
    0x27198d2: ret
    */
    throw "TODO: reconstruct 0x27198c0";
}
// XP2 pending 0x27198f0
int GameCore::Cache::City::Gold::GetPurchaseCost(GameCore::YieldTypes ePurchaseYield, uint eItemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    /* XP2 assembly
    0x27198f0: push   rbp
    0x27198f1: push   r15
    0x27198f3: push   r14
    0x27198f5: push   rbx
    0x27198f6: sub    rsp,0x18
    0x27198fa: mov    r14d,ecx
    0x27198fd: mov    ebx,edx
    0x27198ff: mov    r15d,esi
    0x2719902: mov    rsi,QWORD PTR [rdi]
    0x2719905: lea    rbp,[rsp+0x10]
    0x271990a: mov    rdi,rbp
    0x271990d: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2719912: mov    rdi,rbp
    0x2719915: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x271991a: test   rax,rax
    0x271991d: je     271994a
    0x271991f: mov    rdi,rax
    0x2719922: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x2719927: mov    rbp,rax
    0x271992a: lea    rdi,[rsp+0x8]
    0x271992f: mov    esi,ebx
    0x2719931: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2719936: mov    edx,DWORD PTR [rsp+0x8]
    0x271993a: mov    rdi,rbp
    0x271993d: mov    esi,r15d
    0x2719940: mov    ecx,r14d
    0x2719943: call   1f23900 <GameCore::City::Gold::GetPurchaseCostByHash(GameCore::YieldTypes, GameCore::HashID, GameCore::MilitaryFormationTypes) const@plt>
    0x2719948: jmp    271994f
    0x271994a: mov    eax,0xffffffff
    0x271994f: add    rsp,0x18
    0x2719953: pop    rbx
    0x2719954: pop    r14
    0x2719956: pop    r15
    0x2719958: pop    rbp
    0x2719959: ret
    */
    throw "TODO: reconstruct 0x27198f0";
}
// XP2 pending 0x2719960
int GameCore::Cache::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord kCoord) const {
    /* XP2 assembly
    0x2719960: push   r15
    0x2719962: push   r14
    0x2719964: push   rbx
    0x2719965: sub    rsp,0x10
    0x2719969: mov    r14,rsi
    0x271996c: mov    rsi,QWORD PTR [rdi]
    0x271996f: lea    rbx,[rsp+0x8]
    0x2719974: mov    rdi,rbx
    0x2719977: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x271997c: mov    rdi,rbx
    0x271997f: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2719984: test   rax,rax
    0x2719987: je     27199b1
    0x2719989: mov    rdi,rax
    0x271998c: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x2719991: mov    rbx,rax
    0x2719994: mov    r15,rsp
    0x2719997: mov    rdi,r15
    0x271999a: mov    rsi,r14
    0x271999d: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x27199a2: xor    edx,edx
    0x27199a4: mov    rdi,rbx
    0x27199a7: mov    rsi,r15
    0x27199aa: call   1fb1780 <GameCore::City::Gold::GetPlotPurchaseCost(GameCore::PlotCoord, bool) const@plt>
    0x27199af: jmp    27199b6
    0x27199b1: mov    eax,0xffffffff
    0x27199b6: add    rsp,0x10
    0x27199ba: pop    rbx
    0x27199bb: pop    r14
    0x27199bd: pop    r15
    0x27199bf: ret
    */
    throw "TODO: reconstruct 0x2719960";
}
// XP2 pending 0x27199c0
bool GameCore::Cache::City::Gold::CanPlaceUnit(uint iUnitHash) const {
    /* XP2 assembly
    0x27199c0: push   rbp
    0x27199c1: push   rbx
    0x27199c2: sub    rsp,0x18
    0x27199c6: mov    ebp,esi
    0x27199c8: mov    rsi,QWORD PTR [rdi]
    0x27199cb: lea    rbx,[rsp+0x10]
    0x27199d0: mov    rdi,rbx
    0x27199d3: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x27199d8: mov    rdi,rbx
    0x27199db: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x27199e0: test   rax,rax
    0x27199e3: je     2719a0a
    0x27199e5: mov    rdi,rax
    0x27199e8: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x27199ed: mov    rbx,rax
    0x27199f0: lea    rdi,[rsp+0x8]
    0x27199f5: mov    esi,ebp
    0x27199f7: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x27199fc: mov    esi,DWORD PTR [rsp+0x8]
    0x2719a00: mov    rdi,rbx
    0x2719a03: call   1dfe7d0 <GameCore::City::Gold::CanPlaceUnitByHash(GameCore::HashID) const@plt>
    0x2719a08: jmp    2719a0c
    0x2719a0a: xor    eax,eax
    0x2719a0c: add    rsp,0x18
    0x2719a10: pop    rbx
    0x2719a11: pop    rbp
    0x2719a12: ret
    */
    throw "TODO: reconstruct 0x27199c0";
}
// XP2 pending 0x2719a20
bool GameCore::Cache::City::Gold::IsBuildingFaithPurchaseEnabled(uint iBuildingHash) const {
    /* XP2 assembly
    0x2719a20: push   rbp
    0x2719a21: push   rbx
    0x2719a22: sub    rsp,0x18
    0x2719a26: mov    ebp,esi
    0x2719a28: mov    rsi,QWORD PTR [rdi]
    0x2719a2b: lea    rbx,[rsp+0x10]
    0x2719a30: mov    rdi,rbx
    0x2719a33: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2719a38: mov    rdi,rbx
    0x2719a3b: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2719a40: test   rax,rax
    0x2719a43: je     2719a6a
    0x2719a45: mov    rdi,rax
    0x2719a48: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x2719a4d: mov    rbx,rax
    0x2719a50: lea    rdi,[rsp+0x8]
    0x2719a55: mov    esi,ebp
    0x2719a57: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2719a5c: mov    esi,DWORD PTR [rsp+0x8]
    0x2719a60: mov    rdi,rbx
    0x2719a63: call   1f4c770 <GameCore::City::Gold::IsBuildingFaithPurchaseEnabled(GameCore::HashID) const@plt>
    0x2719a68: jmp    2719a6c
    0x2719a6a: xor    eax,eax
    0x2719a6c: add    rsp,0x18
    0x2719a70: pop    rbx
    0x2719a71: pop    rbp
    0x2719a72: ret
    */
    throw "TODO: reconstruct 0x2719a20";
}
// XP2 pending 0x2719a80
bool GameCore::Cache::City::Gold::IsUnitFaithPurchaseEnabled(uint iUnitHash) const {
    /* XP2 assembly
    0x2719a80: push   rbp
    0x2719a81: push   rbx
    0x2719a82: sub    rsp,0x18
    0x2719a86: mov    ebp,esi
    0x2719a88: mov    rsi,QWORD PTR [rdi]
    0x2719a8b: lea    rbx,[rsp+0x10]
    0x2719a90: mov    rdi,rbx
    0x2719a93: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2719a98: mov    rdi,rbx
    0x2719a9b: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2719aa0: test   rax,rax
    0x2719aa3: je     2719aca
    0x2719aa5: mov    rdi,rax
    0x2719aa8: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x2719aad: mov    rbx,rax
    0x2719ab0: lea    rdi,[rsp+0x8]
    0x2719ab5: mov    esi,ebp
    0x2719ab7: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2719abc: mov    esi,DWORD PTR [rsp+0x8]
    0x2719ac0: mov    rdi,rbx
    0x2719ac3: call   1efd810 <GameCore::City::Gold::IsUnitFaithPurchaseEnabled(GameCore::HashID) const@plt>
    0x2719ac8: jmp    2719acc
    0x2719aca: xor    eax,eax
    0x2719acc: add    rsp,0x18
    0x2719ad0: pop    rbx
    0x2719ad1: pop    rbp
    0x2719ad2: ret
    */
    throw "TODO: reconstruct 0x2719a80";
}
// XP2 pending 0x27198e0
GameCore::Cache::City::Instance * GameCore::Cache::City::Gold::GetCity() const {
    /* XP2 assembly
    0x27198e0: mov    rax,QWORD PTR [rdi]
    0x27198e3: ret
    */
    throw "TODO: reconstruct 0x27198e0";
}
// XP2 pending 0x2719890
void GameCore::Cache::City::Gold::Fill(const GameCore::City::Gold * pkCityGold, GameCore::Cache::City::Gold::Values & kValues) {
    /* XP2 assembly
    0x2719890: ret
    */
    throw "TODO: reconstruct 0x2719890";
}
// XP2 pending 0x27198b0
void GameCore::Cache::City::Gold::Check(const GameCore::City::Gold * pkCityGold, const GameCore::Cache::City::Gold::Values & kValues) {
    /* XP2 assembly
    0x27198b0: ret
    */
    throw "TODO: reconstruct 0x27198b0";
}
#endif // XP2 scaffold
