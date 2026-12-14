
#if 0 // XP2 scaffold
// GameCore::Cache::City::BuildQueue
// XP2 pending 0x271b280
GameCore::Cache::City::BuildQueue::~BuildQueue() {
    /* XP2 assembly
    0x271b280: add    rdi,0x8
    0x271b284: jmp    1e7fb20 <GameCore::Cache::City::BuildQueue::Values::~Values()@plt>
    */
    throw "TODO: reconstruct 0x271b280";
}
// XP2 pending 0x27096e0
GameCore::Cache::City::BuildQueue::BuildQueue(GameCore::Cache::City::Instance * pkParent) {
    /* XP2 assembly
    0x27096e0: mov    QWORD PTR [rdi],rsi
    0x27096e3: add    rdi,0x8
    0x27096e7: jmp    1e44520 <GameCore::Cache::City::BuildQueue::Values::Values()@plt>
    */
    throw "TODO: reconstruct 0x27096e0";
}
// XP2 pending 0x27096f0
void GameCore::Cache::City::BuildQueue::Initialize(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27096f0: xor    edx,edx
    0x27096f2: xor    ecx,ecx
    0x27096f4: jmp    1f3b780 <GameCore::Cache::City::BuildQueue::Update(GameCore::City::BuildQueue const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27096f0";
}
// XP2 pending 0x2709700
void GameCore::Cache::City::BuildQueue::Update(const GameCore::City::BuildQueue * pkCityBuildQueue, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x2709700: push   r14
    0x2709702: push   rbx
    0x2709703: push   rax
    0x2709704: mov    r14,rsi
    0x2709707: mov    rbx,rdi
    0x270970a: test   ecx,ecx
    0x270970c: je     2709716
    0x270970e: mov    rdi,r14
    0x2709711: call   1f07280 <GameCore::Cache::City::BuildQueue::Check(GameCore::City::BuildQueue const*, GameCore::Cache::City::BuildQueue::Values const&)@plt>
    0x2709716: add    rbx,0x8
    0x270971a: mov    rdi,r14
    0x270971d: mov    rsi,rbx
    0x2709720: add    rsp,0x8
    0x2709724: pop    rbx
    0x2709725: pop    r14
    0x2709727: jmp    1fa90b0 <GameCore::Cache::City::BuildQueue::Fill(GameCore::City::BuildQueue const*, GameCore::Cache::City::BuildQueue::Values&)@plt>
    */
    throw "TODO: reconstruct 0x2709700";
}
// XP2 pending 0x2709de0
void GameCore::Cache::City::BuildQueue::Update(const GameCore::Cache::CityBuildQueue::EventStream::Entry & kEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x2709de0: add    rsi,0x8
    0x2709de4: add    rdi,0x8
    0x2709de8: jmp    1eb6f70 <GameCore::Cache::City::BuildQueue::Values::operator=(GameCore::Cache::City::BuildQueue::Values const&)@plt>
    */
    throw "TODO: reconstruct 0x2709de0";
}
// XP2 pending 0x2709e40
GameCore::Cache::City::Instance * GameCore::Cache::City::BuildQueue::GetCity() const {
    /* XP2 assembly
    0x2709e40: mov    rax,QWORD PTR [rdi]
    0x2709e43: ret
    */
    throw "TODO: reconstruct 0x2709e40";
}
// XP2 pending 0x2709df0
const GameCore::Cache::City::BuildQueueNode * GameCore::Cache::City::BuildQueue::GetAt(uint uiIndex) const {
    /* XP2 assembly
    0x2709df0: push   rbp
    0x2709df1: push   rbx
    0x2709df2: push   rax
    0x2709df3: mov    ebp,esi
    0x2709df5: mov    rbx,rdi
    0x2709df8: add    rbx,0x188
    0x2709dff: mov    rdi,rbx
    0x2709e02: call   1e9c2c0 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::GetSize() const@plt>
    0x2709e07: cmp    eax,ebp
    0x2709e09: jbe    2709e1b
    0x2709e0b: mov    rdi,rbx
    0x2709e0e: mov    esi,ebp
    0x2709e10: add    rsp,0x8
    0x2709e14: pop    rbx
    0x2709e15: pop    rbp
    0x2709e16: jmp    1f1bae0 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::GetAt(unsigned int) const@plt>
    0x2709e1b: xor    eax,eax
    0x2709e1d: add    rsp,0x8
    0x2709e21: pop    rbx
    0x2709e22: pop    rbp
    0x2709e23: ret
    */
    throw "TODO: reconstruct 0x2709df0";
}
// XP2 pending 0x2709e30
uint GameCore::Cache::City::BuildQueue::GetSize() const {
    /* XP2 assembly
    0x2709e30: add    rdi,0x188
    0x2709e37: jmp    1e9c2c0 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::GetSize() const@plt>
    */
    throw "TODO: reconstruct 0x2709e30";
}
// XP2 pending 0x2709e50
int GameCore::Cache::City::BuildQueue::GetProductionYield() const {
    /* XP2 assembly
    0x2709e50: mov    eax,DWORD PTR [rdi+0x8]
    0x2709e53: ret
    */
    throw "TODO: reconstruct 0x2709e50";
}
// XP2 pending 0x270a110
uint32 GameCore::Cache::City::BuildQueue::GetPreviousProductionTypeHash() const {
    /* XP2 assembly
    0x270a110: mov    eax,DWORD PTR [rdi+0x10]
    0x270a113: ret
    */
    throw "TODO: reconstruct 0x270a110";
}
// XP2 pending 0x270a120
uint32 GameCore::Cache::City::BuildQueue::GetCurrentProductionTypeHash() const {
    /* XP2 assembly
    0x270a120: push   rbx
    0x270a121: sub    rsp,0x10
    0x270a125: mov    rbx,rdi
    0x270a128: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a12d: mov    rcx,QWORD PTR [rax]
    0x270a130: mov    rdi,rax
    0x270a133: call   QWORD PTR [rcx+0x48]
    0x270a136: test   al,al
    0x270a138: je     270a16b
    0x270a13a: mov    rsi,QWORD PTR [rbx]
    0x270a13d: lea    rbx,[rsp+0x8]
    0x270a142: mov    rdi,rbx
    0x270a145: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a14a: mov    rdi,rbx
    0x270a14d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a152: test   rax,rax
    0x270a155: je     270a170
    0x270a157: mov    rdi,rax
    0x270a15a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a15f: mov    rdi,rax
    0x270a162: call   1fae700 <GameCore::City::BuildQueue::GetCurrentProductionTypeHash() const@plt>
    0x270a167: mov    ebx,eax
    0x270a169: jmp    270a172
    0x270a16b: mov    ebx,DWORD PTR [rbx+0xc]
    0x270a16e: jmp    270a180
    0x270a170: xor    ebx,ebx
    0x270a172: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a177: mov    rcx,QWORD PTR [rax]
    0x270a17a: mov    rdi,rax
    0x270a17d: call   QWORD PTR [rcx+0x38]
    0x270a180: mov    eax,ebx
    0x270a182: add    rsp,0x10
    0x270a186: pop    rbx
    0x270a187: ret
    */
    throw "TODO: reconstruct 0x270a120";
}
// XP2 pending 0x270a190
GameCore::BuildingTypes GameCore::Cache::City::BuildQueue::GetCurrentProductionBuilding() const {
    /* XP2 assembly
    0x270a190: push   rbx
    0x270a191: sub    rsp,0x10
    0x270a195: mov    rbx,rdi
    0x270a198: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a19d: mov    rcx,QWORD PTR [rax]
    0x270a1a0: mov    rdi,rax
    0x270a1a3: call   QWORD PTR [rcx+0x48]
    0x270a1a6: test   al,al
    0x270a1a8: je     270a1db
    0x270a1aa: mov    rsi,QWORD PTR [rbx]
    0x270a1ad: lea    rbx,[rsp+0x8]
    0x270a1b2: mov    rdi,rbx
    0x270a1b5: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a1ba: mov    rdi,rbx
    0x270a1bd: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a1c2: test   rax,rax
    0x270a1c5: je     270a1e0
    0x270a1c7: mov    rdi,rax
    0x270a1ca: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a1cf: mov    rdi,rax
    0x270a1d2: call   1ee1de0 <GameCore::City::BuildQueue::GetCurrentProductionBuilding() const@plt>
    0x270a1d7: mov    ebx,eax
    0x270a1d9: jmp    270a1e5
    0x270a1db: mov    ebx,DWORD PTR [rbx+0x18]
    0x270a1de: jmp    270a1f3
    0x270a1e0: mov    ebx,0xffffffff
    0x270a1e5: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a1ea: mov    rcx,QWORD PTR [rax]
    0x270a1ed: mov    rdi,rax
    0x270a1f0: call   QWORD PTR [rcx+0x38]
    0x270a1f3: mov    eax,ebx
    0x270a1f5: add    rsp,0x10
    0x270a1f9: pop    rbx
    0x270a1fa: ret
    */
    throw "TODO: reconstruct 0x270a190";
}
// XP2 pending 0x270a200
GameCore::DistrictTypes GameCore::Cache::City::BuildQueue::GetCurrentProductionDistrict() const {
    /* XP2 assembly
    0x270a200: push   rbx
    0x270a201: sub    rsp,0x10
    0x270a205: mov    rbx,rdi
    0x270a208: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a20d: mov    rcx,QWORD PTR [rax]
    0x270a210: mov    rdi,rax
    0x270a213: call   QWORD PTR [rcx+0x48]
    0x270a216: test   al,al
    0x270a218: je     270a24b
    0x270a21a: mov    rsi,QWORD PTR [rbx]
    0x270a21d: lea    rbx,[rsp+0x8]
    0x270a222: mov    rdi,rbx
    0x270a225: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a22a: mov    rdi,rbx
    0x270a22d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a232: test   rax,rax
    0x270a235: je     270a250
    0x270a237: mov    rdi,rax
    0x270a23a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a23f: mov    rdi,rax
    0x270a242: call   1f9f840 <GameCore::City::BuildQueue::GetCurrentProductionDistrict() const@plt>
    0x270a247: mov    ebx,eax
    0x270a249: jmp    270a255
    0x270a24b: mov    ebx,DWORD PTR [rbx+0x1c]
    0x270a24e: jmp    270a263
    0x270a250: mov    ebx,0xffffffff
    0x270a255: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a25a: mov    rcx,QWORD PTR [rax]
    0x270a25d: mov    rdi,rax
    0x270a260: call   QWORD PTR [rcx+0x38]
    0x270a263: mov    eax,ebx
    0x270a265: add    rsp,0x10
    0x270a269: pop    rbx
    0x270a26a: ret
    */
    throw "TODO: reconstruct 0x270a200";
}
// XP2 pending 0x270a270
GameCore::UnitTypes GameCore::Cache::City::BuildQueue::GetCurrentProductionUnit() const {
    /* XP2 assembly
    0x270a270: push   rbx
    0x270a271: sub    rsp,0x10
    0x270a275: mov    rbx,rdi
    0x270a278: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a27d: mov    rcx,QWORD PTR [rax]
    0x270a280: mov    rdi,rax
    0x270a283: call   QWORD PTR [rcx+0x48]
    0x270a286: test   al,al
    0x270a288: je     270a2bb
    0x270a28a: mov    rsi,QWORD PTR [rbx]
    0x270a28d: lea    rbx,[rsp+0x8]
    0x270a292: mov    rdi,rbx
    0x270a295: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a29a: mov    rdi,rbx
    0x270a29d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a2a2: test   rax,rax
    0x270a2a5: je     270a2c0
    0x270a2a7: mov    rdi,rax
    0x270a2aa: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a2af: mov    rdi,rax
    0x270a2b2: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x270a2b7: mov    ebx,eax
    0x270a2b9: jmp    270a2c5
    0x270a2bb: mov    ebx,DWORD PTR [rbx+0x20]
    0x270a2be: jmp    270a2d3
    0x270a2c0: mov    ebx,0xffffffff
    0x270a2c5: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a2ca: mov    rcx,QWORD PTR [rax]
    0x270a2cd: mov    rdi,rax
    0x270a2d0: call   QWORD PTR [rcx+0x38]
    0x270a2d3: mov    eax,ebx
    0x270a2d5: add    rsp,0x10
    0x270a2d9: pop    rbx
    0x270a2da: ret
    */
    throw "TODO: reconstruct 0x270a270";
}
// XP2 pending 0x270a2e0
GameCore::ProjectTypes GameCore::Cache::City::BuildQueue::GetCurrentProductionProject() const {
    /* XP2 assembly
    0x270a2e0: push   rbx
    0x270a2e1: sub    rsp,0x10
    0x270a2e5: mov    rbx,rdi
    0x270a2e8: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a2ed: mov    rcx,QWORD PTR [rax]
    0x270a2f0: mov    rdi,rax
    0x270a2f3: call   QWORD PTR [rcx+0x48]
    0x270a2f6: test   al,al
    0x270a2f8: je     270a32b
    0x270a2fa: mov    rsi,QWORD PTR [rbx]
    0x270a2fd: lea    rbx,[rsp+0x8]
    0x270a302: mov    rdi,rbx
    0x270a305: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a30a: mov    rdi,rbx
    0x270a30d: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a312: test   rax,rax
    0x270a315: je     270a330
    0x270a317: mov    rdi,rax
    0x270a31a: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a31f: mov    rdi,rax
    0x270a322: call   1edc7c0 <GameCore::City::BuildQueue::GetCurrentProductionProject() const@plt>
    0x270a327: mov    ebx,eax
    0x270a329: jmp    270a335
    0x270a32b: mov    ebx,DWORD PTR [rbx+0x24]
    0x270a32e: jmp    270a343
    0x270a330: mov    ebx,0xffffffff
    0x270a335: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a33a: mov    rcx,QWORD PTR [rax]
    0x270a33d: mov    rdi,rax
    0x270a340: call   QWORD PTR [rcx+0x38]
    0x270a343: mov    eax,ebx
    0x270a345: add    rsp,0x10
    0x270a349: pop    rbx
    0x270a34a: ret
    */
    throw "TODO: reconstruct 0x270a2e0";
}
// XP2 pending 0x270a350
uint32 GameCore::Cache::City::BuildQueue::GetCurrentProductionTypeModifier() const {
    /* XP2 assembly
    0x270a350: mov    eax,DWORD PTR [rdi+0x14]
    0x270a353: ret
    */
    throw "TODO: reconstruct 0x270a350";
}
// XP2 pending 0x270a360
bool GameCore::Cache::City::BuildQueue::CanProduce(uint eProductionHash, bool bIsExclusionTest, const GameCore::PlotCoord & kLocation, Data::TypedVariantMap * pkResults) const {
    /* XP2 assembly
    0x270a360: push   rbp
    0x270a361: push   r15
    0x270a363: push   r14
    0x270a365: push   r12
    0x270a367: push   rbx
    0x270a368: sub    rsp,0x10
    0x270a36c: mov    r14,r8
    0x270a36f: mov    r15,rcx
    0x270a372: mov    r12d,edx
    0x270a375: mov    ebx,esi
    0x270a377: mov    rbp,rdi
    0x270a37a: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a37f: mov    rcx,QWORD PTR [rax]
    0x270a382: mov    rdi,rax
    0x270a385: call   QWORD PTR [rcx+0x40]
    0x270a388: mov    rsi,QWORD PTR [rbp+0x0]
    0x270a38c: lea    rbp,[rsp+0x8]
    0x270a391: mov    rdi,rbp
    0x270a394: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a399: mov    rdi,rbp
    0x270a39c: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a3a1: test   rax,rax
    0x270a3a4: je     270a3d4
    0x270a3a6: mov    rdi,rax
    0x270a3a9: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a3ae: mov    rbp,rax
    0x270a3b1: mov    rdi,rsp
    0x270a3b4: mov    esi,ebx
    0x270a3b6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x270a3bb: mov    esi,DWORD PTR [rsp]
    0x270a3be: movzx  edx,r12b
    0x270a3c2: mov    rdi,rbp
    0x270a3c5: mov    rcx,r15
    0x270a3c8: mov    r8,r14
    0x270a3cb: call   1ecc9a0 <GameCore::City::BuildQueue::CanProduce(GameCore::HashID, bool, GameCore::PlotCoord const&, Data::TypedVariantMap*) const@plt>
    0x270a3d0: mov    ebx,eax
    0x270a3d2: jmp    270a3d6
    0x270a3d4: xor    ebx,ebx
    0x270a3d6: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a3db: mov    rcx,QWORD PTR [rax]
    0x270a3de: mov    rdi,rax
    0x270a3e1: call   QWORD PTR [rcx+0x38]
    0x270a3e4: mov    eax,ebx
    0x270a3e6: add    rsp,0x10
    0x270a3ea: pop    rbx
    0x270a3eb: pop    r12
    0x270a3ed: pop    r14
    0x270a3ef: pop    r15
    0x270a3f1: pop    rbp
    0x270a3f2: ret
    */
    throw "TODO: reconstruct 0x270a360";
}
// XP2 pending 0x270a400
bool GameCore::Cache::City::BuildQueue::CanProduce(const GameCore::City::Operations::Request & kRequest, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x270a400: push   rbp
    0x270a401: push   r15
    0x270a403: push   r14
    0x270a405: push   rbx
    0x270a406: push   rax
    0x270a407: mov    r14,rcx
    0x270a40a: mov    ebp,edx
    0x270a40c: mov    r15,rsi
    0x270a40f: mov    rbx,rdi
    0x270a412: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a417: mov    rcx,QWORD PTR [rax]
    0x270a41a: mov    rdi,rax
    0x270a41d: call   QWORD PTR [rcx+0x40]
    0x270a420: mov    rsi,QWORD PTR [rbx]
    0x270a423: mov    rbx,rsp
    0x270a426: mov    rdi,rbx
    0x270a429: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a42e: mov    rdi,rbx
    0x270a431: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a436: test   rax,rax
    0x270a439: je     270a459
    0x270a43b: mov    rdi,rax
    0x270a43e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a443: movzx  edx,bpl
    0x270a447: mov    rdi,rax
    0x270a44a: mov    rsi,r15
    0x270a44d: mov    rcx,r14
    0x270a450: call   1f49de0 <GameCore::City::BuildQueue::CanProduce(GameCore::City::Operations::Request const&, bool, Data::TypedVariantMap*) const@plt>
    0x270a455: mov    ebx,eax
    0x270a457: jmp    270a45b
    0x270a459: xor    ebx,ebx
    0x270a45b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a460: mov    rcx,QWORD PTR [rax]
    0x270a463: mov    rdi,rax
    0x270a466: call   QWORD PTR [rcx+0x38]
    0x270a469: mov    eax,ebx
    0x270a46b: add    rsp,0x8
    0x270a46f: pop    rbx
    0x270a470: pop    r14
    0x270a472: pop    r15
    0x270a474: pop    rbp
    0x270a475: ret
    */
    throw "TODO: reconstruct 0x270a400";
}
// XP2 pending 0x270a480
bool GameCore::Cache::City::BuildQueue::CanProduce(uint eProductionHash, const Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x270a480: push   rbp
    0x270a481: push   r15
    0x270a483: push   r14
    0x270a485: push   r13
    0x270a487: push   r12
    0x270a489: push   rbx
    0x270a48a: sub    rsp,0x68
    0x270a48e: mov    r14,r8
    0x270a491: mov    r15d,ecx
    0x270a494: mov    rbx,rdx
    0x270a497: mov    r13d,esi
    0x270a49a: mov    r12,rdi
    0x270a49d: lea    rbp,[rsp+0x10]
    0x270a4a2: mov    rdi,rbp
    0x270a4a5: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x270a4aa: mov    rdi,rbp
    0x270a4ad: mov    rsi,rbx
    0x270a4b0: call   1e494c0 <Data::TypedVariantMap::operator=(Data::TypedVariantMap const&)@plt>
    0x270a4b5: lea    rdi,[rsp+0x10]
    0x270a4ba: mov    esi,0x53af4ae
    0x270a4bf: mov    edx,r13d
    0x270a4c2: call   1f86e50 <Data::TypedVariantMap::SetVariant(unsigned int, unsigned int)@plt>
    0x270a4c7: mov    rdi,r12
    0x270a4ca: call   1e1a7d0 <GameCore::Cache::City::BuildQueue::GetCity() const@plt>
    0x270a4cf: lea    rdi,[rsp+0x8]
    0x270a4d4: mov    rsi,rax
    0x270a4d7: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a4dc: movzx  ecx,r15b
    0x270a4e0: lea    rdi,[rsp+0x8]
    0x270a4e5: lea    rdx,[rsp+0x10]
    0x270a4ea: mov    esi,0x2c0f4a46
    0x270a4ef: mov    r8,r14
    0x270a4f2: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x270a4f7: mov    ebx,eax
    0x270a4f9: lea    rdi,[rsp+0x10]
    0x270a4fe: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x270a503: mov    eax,ebx
    0x270a505: add    rsp,0x68
    0x270a509: pop    rbx
    0x270a50a: pop    r12
    0x270a50c: pop    r13
    0x270a50e: pop    r14
    0x270a510: pop    r15
    0x270a512: pop    rbp
    0x270a513: ret
    0x270a514: jmp    270a516
    0x270a516: mov    rbx,rax
    0x270a519: lea    rdi,[rsp+0x10]
    0x270a51e: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x270a523: mov    rdi,rbx
    0x270a526: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x270a480";
}
// XP2 pending 0x270a530
bool GameCore::Cache::City::BuildQueue::CanProduce(uint eProductionHash, const Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x270a530: push   rbp
    0x270a531: push   r15
    0x270a533: push   r14
    0x270a535: push   r13
    0x270a537: push   r12
    0x270a539: push   rbx
    0x270a53a: sub    rsp,0x68
    0x270a53e: mov    r14,rcx
    0x270a541: mov    rbp,rdx
    0x270a544: mov    r13d,esi
    0x270a547: mov    r15,rdi
    0x270a54a: mov    esi,0x9d2d8804
    0x270a54f: mov    rdi,rbp
    0x270a552: call   1fa9ed0 <GameCore::Utilities::FindVariant(Data::TypedVariantKeyedContainer const&, unsigned int)@plt>
    0x270a557: test   rax,rax
    0x270a55a: je     270a569
    0x270a55c: mov    rdi,rax
    0x270a55f: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x270a564: mov    r12d,eax
    0x270a567: jmp    270a56c
    0x270a569: xor    r12d,r12d
    0x270a56c: lea    rbx,[rsp+0x10]
    0x270a571: mov    rdi,rbx
    0x270a574: call   1f9be20 <Data::TypedVariantMap::TypedVariantMap()@plt>
    0x270a579: mov    rdi,rbx
    0x270a57c: mov    rsi,rbp
    0x270a57f: call   1e494c0 <Data::TypedVariantMap::operator=(Data::TypedVariantMap const&)@plt>
    0x270a584: lea    rdi,[rsp+0x10]
    0x270a589: mov    esi,0x53af4ae
    0x270a58e: mov    edx,r13d
    0x270a591: call   1f86e50 <Data::TypedVariantMap::SetVariant(unsigned int, unsigned int)@plt>
    0x270a596: mov    rdi,r15
    0x270a599: call   1e1a7d0 <GameCore::Cache::City::BuildQueue::GetCity() const@plt>
    0x270a59e: lea    rdi,[rsp+0x8]
    0x270a5a3: mov    rsi,rax
    0x270a5a6: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a5ab: movzx  ecx,r12b
    0x270a5af: lea    rdi,[rsp+0x8]
    0x270a5b4: lea    rdx,[rsp+0x10]
    0x270a5b9: mov    esi,0x2c0f4a46
    0x270a5be: mov    r8,r14
    0x270a5c1: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x270a5c6: mov    ebx,eax
    0x270a5c8: lea    rdi,[rsp+0x10]
    0x270a5cd: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x270a5d2: mov    eax,ebx
    0x270a5d4: add    rsp,0x68
    0x270a5d8: pop    rbx
    0x270a5d9: pop    r12
    0x270a5db: pop    r13
    0x270a5dd: pop    r14
    0x270a5df: pop    r15
    0x270a5e1: pop    rbp
    0x270a5e2: ret
    0x270a5e3: jmp    270a5e5
    0x270a5e5: mov    rbx,rax
    0x270a5e8: lea    rdi,[rsp+0x10]
    0x270a5ed: call   1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    0x270a5f2: mov    rdi,rbx
    0x270a5f5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x270a530";
}
// XP2 pending 0x270a600
bool GameCore::Cache::City::BuildQueue::CanProduce(const Data::TypedVariantMap & kParameters, bool bIsExclusionTest, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x270a600: push   rbp
    0x270a601: push   r15
    0x270a603: push   r14
    0x270a605: push   rbx
    0x270a606: push   rax
    0x270a607: mov    r14,rcx
    0x270a60a: mov    ebp,edx
    0x270a60c: mov    rbx,rsi
    0x270a60f: call   1e1a7d0 <GameCore::Cache::City::BuildQueue::GetCity() const@plt>
    0x270a614: mov    r15,rsp
    0x270a617: mov    rdi,r15
    0x270a61a: mov    rsi,rax
    0x270a61d: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a622: mov    esi,0x2c0f4a46
    0x270a627: mov    rdi,r15
    0x270a62a: mov    rdx,rbx
    0x270a62d: mov    ecx,ebp
    0x270a62f: mov    r8,r14
    0x270a632: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x270a637: add    rsp,0x8
    0x270a63b: pop    rbx
    0x270a63c: pop    r14
    0x270a63e: pop    r15
    0x270a640: pop    rbp
    0x270a641: ret
    */
    throw "TODO: reconstruct 0x270a600";
}
// XP2 pending 0x270a650
bool GameCore::Cache::City::BuildQueue::CanProduce(const Data::TypedVariantMap & kParameters, GameCore::City::Operations::ResultsType * pkResults) const {
    /* XP2 assembly
    0x270a650: push   rbp
    0x270a651: push   r15
    0x270a653: push   r14
    0x270a655: push   rbx
    0x270a656: push   rax
    0x270a657: mov    r14,rdx
    0x270a65a: mov    rbx,rsi
    0x270a65d: mov    r15,rdi
    0x270a660: mov    esi,0x9d2d8804
    0x270a665: mov    rdi,rbx
    0x270a668: call   1fa9ed0 <GameCore::Utilities::FindVariant(Data::TypedVariantKeyedContainer const&, unsigned int)@plt>
    0x270a66d: test   rax,rax
    0x270a670: je     270a67e
    0x270a672: mov    rdi,rax
    0x270a675: call   1ed1610 <Data::TypedVariant::operator bool() const@plt>
    0x270a67a: mov    ebp,eax
    0x270a67c: jmp    270a680
    0x270a67e: xor    ebp,ebp
    0x270a680: mov    rdi,r15
    0x270a683: call   1e1a7d0 <GameCore::Cache::City::BuildQueue::GetCity() const@plt>
    0x270a688: mov    r15,rsp
    0x270a68b: mov    rdi,r15
    0x270a68e: mov    rsi,rax
    0x270a691: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a696: movzx  ecx,bpl
    0x270a69a: mov    esi,0x2c0f4a46
    0x270a69f: mov    rdi,r15
    0x270a6a2: mov    rdx,rbx
    0x270a6a5: mov    r8,r14
    0x270a6a8: call   1f93dd0 <GameCore::Cache::City::Manager::CanStartOperation(GameCore::Player::ComponentID const&, GameCore::City::Operations::Types::TypeHash, Data::TypedVariantMap const&, bool, Data::TypedVariantMap*)@plt>
    0x270a6ad: add    rsp,0x8
    0x270a6b1: pop    rbx
    0x270a6b2: pop    r14
    0x270a6b4: pop    r15
    0x270a6b6: pop    rbp
    0x270a6b7: ret
    */
    throw "TODO: reconstruct 0x270a650";
}
// XP2 pending 0x270a6c0
int GameCore::Cache::City::BuildQueue::GetTurnsLeft() const {
    /* XP2 assembly
    0x270a6c0: push   rbx
    0x270a6c1: sub    rsp,0x10
    0x270a6c5: mov    rbx,rdi
    0x270a6c8: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a6cd: mov    rcx,QWORD PTR [rax]
    0x270a6d0: mov    rdi,rax
    0x270a6d3: call   QWORD PTR [rcx+0x48]
    0x270a6d6: test   al,al
    0x270a6d8: je     270a70b
    0x270a6da: mov    rsi,QWORD PTR [rbx]
    0x270a6dd: lea    rbx,[rsp+0x8]
    0x270a6e2: mov    rdi,rbx
    0x270a6e5: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a6ea: mov    rdi,rbx
    0x270a6ed: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a6f2: test   rax,rax
    0x270a6f5: je     270a710
    0x270a6f7: mov    rdi,rax
    0x270a6fa: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a6ff: mov    rdi,rax
    0x270a702: call   1e726c0 <GameCore::City::BuildQueue::GetTurnsLeft() const@plt>
    0x270a707: mov    ebx,eax
    0x270a709: jmp    270a712
    0x270a70b: mov    ebx,DWORD PTR [rbx+0x28]
    0x270a70e: jmp    270a720
    0x270a710: xor    ebx,ebx
    0x270a712: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a717: mov    rcx,QWORD PTR [rax]
    0x270a71a: mov    rdi,rax
    0x270a71d: call   QWORD PTR [rcx+0x38]
    0x270a720: mov    eax,ebx
    0x270a722: add    rsp,0x10
    0x270a726: pop    rbx
    0x270a727: ret
    */
    throw "TODO: reconstruct 0x270a6c0";
}
// XP2 pending 0x270a730
int GameCore::Cache::City::BuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270a730: push   r14
    0x270a732: push   rbx
    0x270a733: sub    rsp,0x18
    0x270a737: mov    ebx,esi
    0x270a739: mov    r14,rdi
    0x270a73c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a741: mov    rcx,QWORD PTR [rax]
    0x270a744: mov    rdi,rax
    0x270a747: call   QWORD PTR [rcx+0x48]
    0x270a74a: test   al,al
    0x270a74c: je     270a783
    0x270a74e: mov    rsi,QWORD PTR [r14]
    0x270a751: lea    r14,[rsp+0x10]
    0x270a756: mov    rdi,r14
    0x270a759: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a75e: mov    rdi,r14
    0x270a761: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a766: test   rax,rax
    0x270a769: je     270a7c0
    0x270a76b: mov    rdi,rax
    0x270a76e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a773: xor    edx,edx
    0x270a775: mov    rdi,rax
    0x270a778: mov    esi,ebx
    0x270a77a: call   1f6aa40 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::HashID, unsigned int) const@plt>
    0x270a77f: mov    ebx,eax
    0x270a781: jmp    270a7c2
    0x270a783: lea    rsi,[rsp+0x10]
    0x270a788: lea    rdx,[rsp+0xc]
    0x270a78d: mov    edi,ebx
    0x270a78f: call   1e29430 <GameCore::City::BuildQueue::ProductionHashToOrderType(GameCore::HashID, GameCore::OrderTypes*, int*)@plt>
    0x270a794: xor    ebx,ebx
    0x270a796: test   al,al
    0x270a798: je     270a7d0
    0x270a79a: mov    eax,DWORD PTR [rsp+0x10]
    0x270a79e: cmp    rax,0x3
    0x270a7a2: ja     270a7d0
    0x270a7a4: lea    rcx,[rip+0x7fd371]        # 2f07b1c <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0xbc>
    0x270a7ab: movsxd rax,DWORD PTR [rcx+rax*4]
    0x270a7af: add    rax,rcx
    0x270a7b2: jmp    rax
    0x270a7b4: mov    eax,DWORD PTR [rsp+0xc]
    0x270a7b8: cmp    eax,DWORD PTR [r14+0x20]
    0x270a7bc: jne    270a7d0
    0x270a7be: jmp    270a7fc
    0x270a7c0: xor    ebx,ebx
    0x270a7c2: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a7c7: mov    rcx,QWORD PTR [rax]
    0x270a7ca: mov    rdi,rax
    0x270a7cd: call   QWORD PTR [rcx+0x38]
    0x270a7d0: mov    eax,ebx
    0x270a7d2: add    rsp,0x18
    0x270a7d6: pop    rbx
    0x270a7d7: pop    r14
    0x270a7d9: ret
    0x270a7da: mov    eax,DWORD PTR [rsp+0xc]
    0x270a7de: cmp    eax,DWORD PTR [r14+0x18]
    0x270a7e2: jne    270a7d0
    0x270a7e4: jmp    270a7fc
    0x270a7e6: mov    eax,DWORD PTR [rsp+0xc]
    0x270a7ea: cmp    eax,DWORD PTR [r14+0x1c]
    0x270a7ee: jne    270a7d0
    0x270a7f0: jmp    270a7fc
    0x270a7f2: mov    eax,DWORD PTR [rsp+0xc]
    0x270a7f6: cmp    eax,DWORD PTR [r14+0x24]
    0x270a7fa: jne    270a7d0
    0x270a7fc: mov    ebx,DWORD PTR [r14+0x28]
    0x270a800: jmp    270a7d0
    */
    throw "TODO: reconstruct 0x270a730";
}
// XP2 pending 0x270a810
int GameCore::Cache::City::BuildQueue::GetTurnsLeft(GameCore::HashID eProductionHash, uint eTypeModifier) const {
    /* XP2 assembly
    0x270a810: push   rbp
    0x270a811: push   r15
    0x270a813: push   r14
    0x270a815: push   rbx
    0x270a816: sub    rsp,0x18
    0x270a81a: mov    r15d,edx
    0x270a81d: mov    ebx,esi
    0x270a81f: mov    r14,rdi
    0x270a822: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a827: mov    rcx,QWORD PTR [rax]
    0x270a82a: mov    rdi,rax
    0x270a82d: call   QWORD PTR [rcx+0x48]
    0x270a830: test   al,al
    0x270a832: je     270a86a
    0x270a834: mov    rsi,QWORD PTR [r14]
    0x270a837: lea    rbp,[rsp+0x10]
    0x270a83c: mov    rdi,rbp
    0x270a83f: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a844: mov    rdi,rbp
    0x270a847: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a84c: test   rax,rax
    0x270a84f: je     270a8ad
    0x270a851: mov    rdi,rax
    0x270a854: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a859: mov    rdi,rax
    0x270a85c: mov    esi,ebx
    0x270a85e: mov    edx,r15d
    0x270a861: call   1f6aa40 <GameCore::City::BuildQueue::GetTurnsLeft(GameCore::HashID, unsigned int) const@plt>
    0x270a866: mov    ebx,eax
    0x270a868: jmp    270a8af
    0x270a86a: lea    rsi,[rsp+0x10]
    0x270a86f: lea    rdx,[rsp+0xc]
    0x270a874: mov    edi,ebx
    0x270a876: call   1e29430 <GameCore::City::BuildQueue::ProductionHashToOrderType(GameCore::HashID, GameCore::OrderTypes*, int*)@plt>
    0x270a87b: xor    ebx,ebx
    0x270a87d: test   al,al
    0x270a87f: je     270a8bd
    0x270a881: mov    eax,DWORD PTR [rsp+0x10]
    0x270a885: cmp    rax,0x3
    0x270a889: ja     270a8bd
    0x270a88b: lea    rcx,[rip+0x7fd29a]        # 2f07b2c <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0xcc>
    0x270a892: movsxd rax,DWORD PTR [rcx+rax*4]
    0x270a896: add    rax,rcx
    0x270a899: jmp    rax
    0x270a89b: mov    eax,DWORD PTR [rsp+0xc]
    0x270a89f: cmp    eax,DWORD PTR [r14+0x20]
    0x270a8a3: jne    270a8bd
    0x270a8a5: cmp    DWORD PTR [r14+0x14],r15d
    0x270a8a9: jne    270a8bd
    0x270a8ab: jmp    270a8ec
    0x270a8ad: xor    ebx,ebx
    0x270a8af: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a8b4: mov    rcx,QWORD PTR [rax]
    0x270a8b7: mov    rdi,rax
    0x270a8ba: call   QWORD PTR [rcx+0x38]
    0x270a8bd: mov    eax,ebx
    0x270a8bf: add    rsp,0x18
    0x270a8c3: pop    rbx
    0x270a8c4: pop    r14
    0x270a8c6: pop    r15
    0x270a8c8: pop    rbp
    0x270a8c9: ret
    0x270a8ca: mov    eax,DWORD PTR [rsp+0xc]
    0x270a8ce: cmp    eax,DWORD PTR [r14+0x18]
    0x270a8d2: jne    270a8bd
    0x270a8d4: jmp    270a8ec
    0x270a8d6: mov    eax,DWORD PTR [rsp+0xc]
    0x270a8da: cmp    eax,DWORD PTR [r14+0x1c]
    0x270a8de: jne    270a8bd
    0x270a8e0: jmp    270a8ec
    0x270a8e2: mov    eax,DWORD PTR [rsp+0xc]
    0x270a8e6: cmp    eax,DWORD PTR [r14+0x24]
    0x270a8ea: jne    270a8bd
    0x270a8ec: mov    ebx,DWORD PTR [r14+0x28]
    0x270a8f0: jmp    270a8bd
    */
    throw "TODO: reconstruct 0x270a810";
}
// XP2 pending 0x270a900
bool GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270a900: push   rbp
    0x270a901: push   rbx
    0x270a902: sub    rsp,0x18
    0x270a906: mov    ebp,esi
    0x270a908: mov    rbx,rdi
    0x270a90b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a910: mov    rcx,QWORD PTR [rax]
    0x270a913: mov    rdi,rax
    0x270a916: call   QWORD PTR [rcx+0x48]
    0x270a919: test   al,al
    0x270a91b: je     270a950
    0x270a91d: mov    rsi,QWORD PTR [rbx]
    0x270a920: lea    rbx,[rsp+0x10]
    0x270a925: mov    rdi,rbx
    0x270a928: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270a92d: mov    rdi,rbx
    0x270a930: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270a935: test   rax,rax
    0x270a938: je     270a991
    0x270a93a: mov    rdi,rax
    0x270a93d: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270a942: mov    rdi,rax
    0x270a945: mov    esi,ebp
    0x270a947: call   1e2d0e0 <GameCore::City::BuildQueue::HasProductionProgress(GameCore::HashID) const@plt>
    0x270a94c: mov    ebx,eax
    0x270a94e: jmp    270a993
    0x270a950: lea    rsi,[rsp+0x10]
    0x270a955: lea    rdx,[rsp+0xc]
    0x270a95a: mov    edi,ebp
    0x270a95c: call   1e29430 <GameCore::City::BuildQueue::ProductionHashToOrderType(GameCore::HashID, GameCore::OrderTypes*, int*)@plt>
    0x270a961: test   al,al
    0x270a963: je     270a98d
    0x270a965: mov    eax,DWORD PTR [rsp+0x10]
    0x270a969: cmp    rax,0x3
    0x270a96d: ja     270a98d
    0x270a96f: lea    rcx,[rip+0x7fd1c6]        # 2f07b3c <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0xdc>
    0x270a976: movsxd rax,DWORD PTR [rcx+rax*4]
    0x270a97a: add    rax,rcx
    0x270a97d: jmp    rax
    0x270a97f: mov    esi,DWORD PTR [rsp+0xc]
    0x270a983: mov    rdi,rbx
    0x270a986: call   1eba1a0 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes) const@plt>
    0x270a98b: jmp    270a98f
    0x270a98d: xor    eax,eax
    0x270a98f: jmp    270a9a3
    0x270a991: xor    ebx,ebx
    0x270a993: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270a998: mov    rcx,QWORD PTR [rax]
    0x270a99b: mov    rdi,rax
    0x270a99e: call   QWORD PTR [rcx+0x38]
    0x270a9a1: mov    eax,ebx
    0x270a9a3: add    rsp,0x18
    0x270a9a7: pop    rbx
    0x270a9a8: pop    rbp
    0x270a9a9: ret
    0x270a9aa: mov    esi,DWORD PTR [rsp+0xc]
    0x270a9ae: mov    rdi,rbx
    0x270a9b1: call   1e31800 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes) const@plt>
    0x270a9b6: jmp    270a98f
    0x270a9b8: mov    esi,DWORD PTR [rsp+0xc]
    0x270a9bc: mov    rdi,rbx
    0x270a9bf: call   1ea0590 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::DistrictTypes) const@plt>
    0x270a9c4: jmp    270a98f
    0x270a9c6: mov    esi,DWORD PTR [rsp+0xc]
    0x270a9ca: mov    rdi,rbx
    0x270a9cd: call   1e3c6d0 <GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::ProjectTypes) const@plt>
    0x270a9d2: jmp    270a98f
    */
    throw "TODO: reconstruct 0x270a900";
}
// XP2 pending 0x270a9e0
bool GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x270a9e0: push   rax
    0x270a9e1: add    rdi,0x50
    0x270a9e5: movsxd rsi,esi
    0x270a9e8: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270a9ed: cmp    DWORD PTR [rax],0x0
    0x270a9f0: setg   al
    0x270a9f3: pop    rcx
    0x270a9f4: ret
    */
    throw "TODO: reconstruct 0x270a9e0";
}
// XP2 pending 0x270aa20
bool GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270aa20: push   rax
    0x270aa21: add    rdi,0x68
    0x270aa25: movsxd rsi,esi
    0x270aa28: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270aa2d: cmp    DWORD PTR [rax],0x0
    0x270aa30: setg   al
    0x270aa33: pop    rcx
    0x270aa34: ret
    */
    throw "TODO: reconstruct 0x270aa20";
}
// XP2 pending 0x270aa00
bool GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x270aa00: push   rax
    0x270aa01: sub    rdi,0xffffffffffffff80
    0x270aa05: movsxd rsi,esi
    0x270aa08: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270aa0d: cmp    DWORD PTR [rax],0x0
    0x270aa10: setg   al
    0x270aa13: pop    rcx
    0x270aa14: ret
    */
    throw "TODO: reconstruct 0x270aa00";
}
// XP2 pending 0x270aa40
bool GameCore::Cache::City::BuildQueue::HasProductionProgress(GameCore::ProjectTypes eProject) const {
    /* XP2 assembly
    0x270aa40: push   rax
    0x270aa41: add    rdi,0x98
    0x270aa48: movsxd rsi,esi
    0x270aa4b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270aa50: cmp    DWORD PTR [rax],0x0
    0x270aa53: setg   al
    0x270aa56: pop    rcx
    0x270aa57: ret
    */
    throw "TODO: reconstruct 0x270aa40";
}
// XP2 pending 0x270ab80
bool GameCore::Cache::City::BuildQueue::HasBeenPlaced(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270ab80: push   rax
    0x270ab81: call   1ef29f0 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    0x270ab86: test   eax,eax
    0x270ab88: setns  al
    0x270ab8b: pop    rcx
    0x270ab8c: ret
    */
    throw "TODO: reconstruct 0x270ab80";
}
// XP2 pending 0x270aa60
bool GameCore::Cache::City::BuildQueue::HasBeenPlaced(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270aa60: push   rbp
    0x270aa61: push   rbx
    0x270aa62: push   rax
    0x270aa63: mov    rbx,rdi
    0x270aa66: mov    edi,esi
    0x270aa68: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270aa6d: mov    ebp,eax
    0x270aa6f: add    rbx,0x38
    0x270aa73: mov    rdi,rbx
    0x270aa76: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270aa7b: cmp    ebp,eax
    0x270aa7d: jae    270aa93
    0x270aa7f: movsxd rsi,ebp
    0x270aa82: mov    rdi,rbx
    0x270aa85: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270aa8a: cmp    WORD PTR [rax],0x0
    0x270aa8e: setns  al
    0x270aa91: jmp    270aa95
    0x270aa93: xor    eax,eax
    0x270aa95: add    rsp,0x8
    0x270aa99: pop    rbx
    0x270aa9a: pop    rbp
    0x270aa9b: ret
    */
    throw "TODO: reconstruct 0x270aa60";
}
// XP2 pending 0x270aaa0
bool GameCore::Cache::City::BuildQueue::HasBeenPlaced(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x270aaa0: push   rbx
    0x270aaa1: sub    rsp,0x10
    0x270aaa5: mov    rbx,rdi
    0x270aaa8: mov    edi,esi
    0x270aaaa: call   1ed7660 <GameCore::Types::GetHash(GameCore::DistrictTypes)@plt>
    0x270aaaf: lea    rdi,[rsp+0x8]
    0x270aab4: mov    esi,eax
    0x270aab6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x270aabb: mov    esi,DWORD PTR [rsp+0x8]
    0x270aabf: mov    rdi,rbx
    0x270aac2: call   1ef29f0 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    0x270aac7: test   eax,eax
    0x270aac9: setns  al
    0x270aacc: add    rsp,0x10
    0x270aad0: pop    rbx
    0x270aad1: ret
    */
    throw "TODO: reconstruct 0x270aaa0";
}
// XP2 pending 0x270af70
int GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270af70: push   rbp
    0x270af71: push   rbx
    0x270af72: push   rax
    0x270af73: mov    ebp,esi
    0x270af75: mov    rbx,rdi
    0x270af78: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270af7d: mov    rcx,QWORD PTR [rax]
    0x270af80: mov    rdi,rax
    0x270af83: call   QWORD PTR [rcx+0x40]
    0x270af86: mov    rsi,QWORD PTR [rbx]
    0x270af89: mov    rbx,rsp
    0x270af8c: mov    rdi,rbx
    0x270af8f: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270af94: mov    rdi,rbx
    0x270af97: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270af9c: test   rax,rax
    0x270af9f: je     270afb7
    0x270afa1: mov    rdi,rax
    0x270afa4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270afa9: mov    rdi,rax
    0x270afac: mov    esi,ebp
    0x270afae: call   1edfb30 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::HashID) const@plt>
    0x270afb3: mov    ebx,eax
    0x270afb5: jmp    270afbc
    0x270afb7: mov    ebx,0xffffffff
    0x270afbc: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270afc1: mov    rcx,QWORD PTR [rax]
    0x270afc4: mov    rdi,rax
    0x270afc7: call   QWORD PTR [rcx+0x38]
    0x270afca: mov    eax,ebx
    0x270afcc: add    rsp,0x8
    0x270afd0: pop    rbx
    0x270afd1: pop    rbp
    0x270afd2: ret
    */
    throw "TODO: reconstruct 0x270af70";
}
// XP2 pending 0x270afe0
int GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x270afe0: push   rbp
    0x270afe1: push   rbx
    0x270afe2: push   rax
    0x270afe3: mov    ebp,esi
    0x270afe5: mov    rbx,rdi
    0x270afe8: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270afed: mov    rcx,QWORD PTR [rax]
    0x270aff0: mov    rdi,rax
    0x270aff3: call   QWORD PTR [rcx+0x40]
    0x270aff6: mov    rsi,QWORD PTR [rbx]
    0x270aff9: mov    rbx,rsp
    0x270affc: mov    rdi,rbx
    0x270afff: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270b004: mov    rdi,rbx
    0x270b007: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270b00c: test   rax,rax
    0x270b00f: je     270b027
    0x270b011: mov    rdi,rax
    0x270b014: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270b019: mov    rdi,rax
    0x270b01c: mov    esi,ebp
    0x270b01e: call   1ecc8c0 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::UnitTypes) const@plt>
    0x270b023: mov    ebx,eax
    0x270b025: jmp    270b02c
    0x270b027: mov    ebx,0xffffffff
    0x270b02c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b031: mov    rcx,QWORD PTR [rax]
    0x270b034: mov    rdi,rax
    0x270b037: call   QWORD PTR [rcx+0x38]
    0x270b03a: mov    eax,ebx
    0x270b03c: add    rsp,0x8
    0x270b040: pop    rbx
    0x270b041: pop    rbp
    0x270b042: ret
    */
    throw "TODO: reconstruct 0x270afe0";
}
// XP2 pending 0x270b050
int GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270b050: push   rbp
    0x270b051: push   rbx
    0x270b052: push   rax
    0x270b053: mov    ebp,esi
    0x270b055: mov    rbx,rdi
    0x270b058: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b05d: mov    rcx,QWORD PTR [rax]
    0x270b060: mov    rdi,rax
    0x270b063: call   QWORD PTR [rcx+0x40]
    0x270b066: mov    rsi,QWORD PTR [rbx]
    0x270b069: mov    rbx,rsp
    0x270b06c: mov    rdi,rbx
    0x270b06f: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270b074: mov    rdi,rbx
    0x270b077: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270b07c: test   rax,rax
    0x270b07f: je     270b097
    0x270b081: mov    rdi,rax
    0x270b084: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270b089: mov    rdi,rax
    0x270b08c: mov    esi,ebp
    0x270b08e: call   1f05a70 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::BuildingTypes) const@plt>
    0x270b093: mov    ebx,eax
    0x270b095: jmp    270b09c
    0x270b097: mov    ebx,0xffffffff
    0x270b09c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b0a1: mov    rcx,QWORD PTR [rax]
    0x270b0a4: mov    rdi,rax
    0x270b0a7: call   QWORD PTR [rcx+0x38]
    0x270b0aa: mov    eax,ebx
    0x270b0ac: add    rsp,0x8
    0x270b0b0: pop    rbx
    0x270b0b1: pop    rbp
    0x270b0b2: ret
    */
    throw "TODO: reconstruct 0x270b050";
}
// XP2 pending 0x270b0c0
int GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x270b0c0: push   rbp
    0x270b0c1: push   rbx
    0x270b0c2: push   rax
    0x270b0c3: mov    ebp,esi
    0x270b0c5: mov    rbx,rdi
    0x270b0c8: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b0cd: mov    rcx,QWORD PTR [rax]
    0x270b0d0: mov    rdi,rax
    0x270b0d3: call   QWORD PTR [rcx+0x40]
    0x270b0d6: mov    rsi,QWORD PTR [rbx]
    0x270b0d9: mov    rbx,rsp
    0x270b0dc: mov    rdi,rbx
    0x270b0df: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270b0e4: mov    rdi,rbx
    0x270b0e7: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270b0ec: test   rax,rax
    0x270b0ef: je     270b107
    0x270b0f1: mov    rdi,rax
    0x270b0f4: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270b0f9: mov    rdi,rax
    0x270b0fc: mov    esi,ebp
    0x270b0fe: call   1f8a160 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::DistrictTypes) const@plt>
    0x270b103: mov    ebx,eax
    0x270b105: jmp    270b10c
    0x270b107: mov    ebx,0xffffffff
    0x270b10c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b111: mov    rcx,QWORD PTR [rax]
    0x270b114: mov    rdi,rax
    0x270b117: call   QWORD PTR [rcx+0x38]
    0x270b11a: mov    eax,ebx
    0x270b11c: add    rsp,0x8
    0x270b120: pop    rbx
    0x270b121: pop    rbp
    0x270b122: ret
    */
    throw "TODO: reconstruct 0x270b0c0";
}
// XP2 pending 0x270b130
int GameCore::Cache::City::BuildQueue::GetPercentComplete(GameCore::ProjectTypes eProject) const {
    /* XP2 assembly
    0x270b130: push   rbp
    0x270b131: push   rbx
    0x270b132: push   rax
    0x270b133: mov    ebp,esi
    0x270b135: mov    rbx,rdi
    0x270b138: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b13d: mov    rcx,QWORD PTR [rax]
    0x270b140: mov    rdi,rax
    0x270b143: call   QWORD PTR [rcx+0x40]
    0x270b146: mov    rsi,QWORD PTR [rbx]
    0x270b149: mov    rbx,rsp
    0x270b14c: mov    rdi,rbx
    0x270b14f: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270b154: mov    rdi,rbx
    0x270b157: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270b15c: test   rax,rax
    0x270b15f: je     270b177
    0x270b161: mov    rdi,rax
    0x270b164: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270b169: mov    rdi,rax
    0x270b16c: mov    esi,ebp
    0x270b16e: call   1e18240 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::ProjectTypes) const@plt>
    0x270b173: mov    ebx,eax
    0x270b175: jmp    270b17c
    0x270b177: mov    ebx,0xffffffff
    0x270b17c: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270b181: mov    rcx,QWORD PTR [rax]
    0x270b184: mov    rdi,rax
    0x270b187: call   QWORD PTR [rcx+0x38]
    0x270b18a: mov    eax,ebx
    0x270b18c: add    rsp,0x8
    0x270b190: pop    rbx
    0x270b191: pop    rbp
    0x270b192: ret
    */
    throw "TODO: reconstruct 0x270b130";
}
// XP2 pending 0x270aae0
int GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270aae0: push   rbx
    0x270aae1: sub    rsp,0x10
    0x270aae5: mov    rbx,rdi
    0x270aae8: mov    DWORD PTR [rsp],esi
    0x270aaeb: mov    rdi,rsp
    0x270aaee: call   1e0e2a0 <GameCore::HashID::IsIndex() const@plt>
    0x270aaf3: mov    ecx,DWORD PTR [rsp]
    0x270aaf6: test   al,al
    0x270aaf8: je     270ab01
    0x270aafa: mov    rdi,rbx
    0x270aafd: mov    esi,ecx
    0x270aaff: jmp    270ab12
    0x270ab01: mov    edi,ecx
    0x270ab03: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270ab08: cmp    eax,0xffffffff
    0x270ab0b: je     270ab21
    0x270ab0d: mov    rdi,rbx
    0x270ab10: mov    esi,eax
    0x270ab12: call   1e26d50 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes) const@plt>
    0x270ab17: mov    ebx,eax
    0x270ab19: mov    eax,ebx
    0x270ab1b: add    rsp,0x10
    0x270ab1f: pop    rbx
    0x270ab20: ret
    0x270ab21: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270ab26: mov    rcx,QWORD PTR [rax]
    0x270ab29: mov    rdi,rax
    0x270ab2c: call   QWORD PTR [rcx+0x40]
    0x270ab2f: mov    rsi,QWORD PTR [rbx]
    0x270ab32: lea    rbx,[rsp+0x8]
    0x270ab37: mov    rdi,rbx
    0x270ab3a: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x270ab3f: mov    rdi,rbx
    0x270ab42: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x270ab47: test   rax,rax
    0x270ab4a: je     270ab63
    0x270ab4c: mov    rdi,rax
    0x270ab4f: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x270ab54: mov    esi,DWORD PTR [rsp]
    0x270ab57: mov    rdi,rax
    0x270ab5a: call   1e2faa0 <GameCore::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    0x270ab5f: mov    ebx,eax
    0x270ab61: jmp    270ab68
    0x270ab63: mov    ebx,0xffffffff
    0x270ab68: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x270ab6d: mov    rcx,QWORD PTR [rax]
    0x270ab70: mov    rdi,rax
    0x270ab73: call   QWORD PTR [rcx+0x38]
    0x270ab76: jmp    270ab19
    */
    throw "TODO: reconstruct 0x270aae0";
}
// XP2 pending 0x270b1a0
int GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270b1a0: push   rbp
    0x270b1a1: push   rbx
    0x270b1a2: push   rax
    0x270b1a3: mov    rbx,rdi
    0x270b1a6: mov    edi,esi
    0x270b1a8: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270b1ad: mov    ebp,eax
    0x270b1af: add    rbx,0x38
    0x270b1b3: mov    rdi,rbx
    0x270b1b6: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b1bb: mov    ecx,eax
    0x270b1bd: mov    eax,0xffffffff
    0x270b1c2: cmp    ebp,ecx
    0x270b1c4: jae    270b1d4
    0x270b1c6: movsxd rsi,ebp
    0x270b1c9: mov    rdi,rbx
    0x270b1cc: call   1f37ef0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270b1d1: movsx  eax,WORD PTR [rax]
    0x270b1d4: add    rsp,0x8
    0x270b1d8: pop    rbx
    0x270b1d9: pop    rbp
    0x270b1da: ret
    */
    throw "TODO: reconstruct 0x270b1a0";
}
// XP2 pending 0x270b1e0
int GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x270b1e0: push   rbx
    0x270b1e1: sub    rsp,0x10
    0x270b1e5: mov    rbx,rdi
    0x270b1e8: mov    edi,esi
    0x270b1ea: call   1ed7660 <GameCore::Types::GetHash(GameCore::DistrictTypes)@plt>
    0x270b1ef: lea    rdi,[rsp+0x8]
    0x270b1f4: mov    esi,eax
    0x270b1f6: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x270b1fb: mov    esi,DWORD PTR [rsp+0x8]
    0x270b1ff: mov    rdi,rbx
    0x270b202: call   1ef29f0 <GameCore::Cache::City::BuildQueue::GetConstructionPlot(GameCore::HashID) const@plt>
    0x270b207: add    rsp,0x10
    0x270b20b: pop    rbx
    0x270b20c: ret
    */
    throw "TODO: reconstruct 0x270b1e0";
}
// XP2 pending 0x270aea0
int GameCore::Cache::City::BuildQueue::GetNumConstructionsAtLocation(int iPlotIndex) const {
    /* XP2 assembly
    0x270aea0: push   rbp
    0x270aea1: push   r14
    0x270aea3: push   rbx
    0x270aea4: mov    ebp,esi
    0x270aea6: mov    r14,rdi
    0x270aea9: add    r14,0x38
    0x270aead: mov    rdi,r14
    0x270aeb0: call   1e5c080 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x270aeb5: mov    rbx,rax
    0x270aeb8: mov    rdi,r14
    0x270aebb: call   1eca790 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x270aec0: xor    ecx,ecx
    0x270aec2: cmp    rbx,rax
    0x270aec5: je     270aee6
    0x270aec7: nop    WORD PTR [rax+rax*1+0x0]
    0x270aed0: movsx  edx,WORD PTR [rbx]
    0x270aed3: xor    esi,esi
    0x270aed5: cmp    edx,ebp
    0x270aed7: sete   sil
    0x270aedb: add    ecx,esi
    0x270aedd: add    rbx,0x2
    0x270aee1: cmp    rax,rbx
    0x270aee4: jne    270aed0
    0x270aee6: mov    eax,ecx
    0x270aee8: pop    rbx
    0x270aee9: pop    r14
    0x270aeeb: pop    rbp
    0x270aeec: ret
    */
    throw "TODO: reconstruct 0x270aea0";
}
// XP2 pending 0x270aef0
void GameCore::Cache::City::BuildQueue::GetConstructionsAtLocation(int iPlotIndex, GameCore::Cache::City::BuildQueue::BuildingTypeArray & kBuildings) const {
    /* XP2 assembly
    0x270aef0: push   rbp
    0x270aef1: push   r15
    0x270aef3: push   r14
    0x270aef5: push   r13
    0x270aef7: push   r12
    0x270aef9: push   rbx
    0x270aefa: push   rax
    0x270aefb: mov    r14,rdx
    0x270aefe: mov    r15d,esi
    0x270af01: mov    rbp,rdi
    0x270af04: add    rbp,0x38
    0x270af08: mov    rdi,rbp
    0x270af0b: call   1e5c080 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x270af10: mov    r13,rax
    0x270af13: mov    rdi,rbp
    0x270af16: call   1eca790 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x270af1b: mov    rbp,rax
    0x270af1e: cmp    r13,rbp
    0x270af21: je     270af54
    0x270af23: sub    rbp,r13
    0x270af26: xor    ebx,ebx
    0x270af28: lea    r12,[rsp+0x4]
    0x270af2d: nop    DWORD PTR [rax]
    0x270af30: movsx  eax,WORD PTR [r13+rbx*2+0x0]
    0x270af36: cmp    eax,r15d
    0x270af39: jne    270af4a
    0x270af3b: mov    DWORD PTR [rsp+0x4],ebx
    0x270af3f: mov    rdi,r14
    0x270af42: mov    rsi,r12
    0x270af45: call   1e01730 <Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::BuildingTypes&&)@plt>
    0x270af4a: add    rbx,0x1
    0x270af4e: add    rbp,0xfffffffffffffffe
    0x270af52: jne    270af30
    0x270af54: add    rsp,0x8
    0x270af58: pop    rbx
    0x270af59: pop    r12
    0x270af5b: pop    r13
    0x270af5d: pop    r14
    0x270af5f: pop    r15
    0x270af61: pop    rbp
    0x270af62: ret
    */
    throw "TODO: reconstruct 0x270aef0";
}
// XP2 pending 0x2709e60
int GameCore::Cache::City::BuildQueue::GetProductionProgress(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x2709e60: push   rbp
    0x2709e61: push   rbx
    0x2709e62: sub    rsp,0x18
    0x2709e66: mov    ebp,esi
    0x2709e68: mov    rbx,rdi
    0x2709e6b: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2709e70: mov    rcx,QWORD PTR [rax]
    0x2709e73: mov    rdi,rax
    0x2709e76: call   QWORD PTR [rcx+0x48]
    0x2709e79: test   al,al
    0x2709e7b: je     2709eb0
    0x2709e7d: mov    rsi,QWORD PTR [rbx]
    0x2709e80: lea    rbx,[rsp+0x10]
    0x2709e85: mov    rdi,rbx
    0x2709e88: call   1f14b70 <GameCore::Cache::City::Instance::GetComponentID() const@plt>
    0x2709e8d: mov    rdi,rbx
    0x2709e90: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2709e95: test   rax,rax
    0x2709e98: je     2709ef4
    0x2709e9a: mov    rdi,rax
    0x2709e9d: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2709ea2: mov    rdi,rax
    0x2709ea5: mov    esi,ebp
    0x2709ea7: call   1e0f980 <GameCore::City::BuildQueue::GetProgress(GameCore::HashID) const@plt>
    0x2709eac: mov    ebx,eax
    0x2709eae: jmp    2709ef9
    0x2709eb0: lea    rsi,[rsp+0x10]
    0x2709eb5: lea    rdx,[rsp+0xc]
    0x2709eba: mov    edi,ebp
    0x2709ebc: call   1e29430 <GameCore::City::BuildQueue::ProductionHashToOrderType(GameCore::HashID, GameCore::OrderTypes*, int*)@plt>
    0x2709ec1: test   al,al
    0x2709ec3: je     2709eed
    0x2709ec5: mov    eax,DWORD PTR [rsp+0x10]
    0x2709ec9: cmp    rax,0x3
    0x2709ecd: ja     2709eed
    0x2709ecf: lea    rcx,[rip+0x7fdc36]        # 2f07b0c <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0xac>
    0x2709ed6: movsxd rax,DWORD PTR [rcx+rax*4]
    0x2709eda: add    rax,rcx
    0x2709edd: jmp    rax
    0x2709edf: mov    esi,DWORD PTR [rsp+0xc]
    0x2709ee3: mov    rdi,rbx
    0x2709ee6: call   1ec0d00 <GameCore::Cache::City::BuildQueue::GetUnitProgress(GameCore::UnitTypes) const@plt>
    0x2709eeb: jmp    2709f09
    0x2709eed: mov    eax,0xffffffff
    0x2709ef2: jmp    2709f09
    0x2709ef4: mov    ebx,0xffffffff
    0x2709ef9: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x2709efe: mov    rcx,QWORD PTR [rax]
    0x2709f01: mov    rdi,rax
    0x2709f04: call   QWORD PTR [rcx+0x38]
    0x2709f07: mov    eax,ebx
    0x2709f09: add    rsp,0x18
    0x2709f0d: pop    rbx
    0x2709f0e: pop    rbp
    0x2709f0f: ret
    0x2709f10: mov    esi,DWORD PTR [rsp+0xc]
    0x2709f14: mov    rdi,rbx
    0x2709f17: call   1ef0560 <GameCore::Cache::City::BuildQueue::GetBuildingProgress(GameCore::BuildingTypes) const@plt>
    0x2709f1c: jmp    2709f09
    0x2709f1e: mov    esi,DWORD PTR [rsp+0xc]
    0x2709f22: mov    rdi,rbx
    0x2709f25: call   1f62100 <GameCore::Cache::City::BuildQueue::GetDistrictProgress(GameCore::DistrictTypes) const@plt>
    0x2709f2a: jmp    2709f09
    0x2709f2c: mov    esi,DWORD PTR [rsp+0xc]
    0x2709f30: mov    rdi,rbx
    0x2709f33: call   1e6c5a0 <GameCore::Cache::City::BuildQueue::GetProjectProgress(GameCore::ProjectTypes) const@plt>
    0x2709f38: jmp    2709f09
    */
    throw "TODO: reconstruct 0x2709e60";
}
// XP2 pending 0x2709f40
int GameCore::Cache::City::BuildQueue::GetUnitProgress(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x2709f40: push   rax
    0x2709f41: add    rdi,0x50
    0x2709f45: movsxd rsi,esi
    0x2709f48: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2709f4d: mov    eax,DWORD PTR [rax]
    0x2709f4f: pop    rcx
    0x2709f50: ret
    */
    throw "TODO: reconstruct 0x2709f40";
}
// XP2 pending 0x2709f80
int GameCore::Cache::City::BuildQueue::GetBuildingProgress(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x2709f80: push   rax
    0x2709f81: add    rdi,0x68
    0x2709f85: movsxd rsi,esi
    0x2709f88: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2709f8d: mov    eax,DWORD PTR [rax]
    0x2709f8f: pop    rcx
    0x2709f90: ret
    */
    throw "TODO: reconstruct 0x2709f80";
}
// XP2 pending 0x2709f60
int GameCore::Cache::City::BuildQueue::GetDistrictProgress(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x2709f60: push   rax
    0x2709f61: sub    rdi,0xffffffffffffff80
    0x2709f65: movsxd rsi,esi
    0x2709f68: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2709f6d: mov    eax,DWORD PTR [rax]
    0x2709f6f: pop    rcx
    0x2709f70: ret
    */
    throw "TODO: reconstruct 0x2709f60";
}
// XP2 pending 0x2709fa0
int GameCore::Cache::City::BuildQueue::GetProjectProgress(GameCore::ProjectTypes eProject) const {
    /* XP2 assembly
    0x2709fa0: push   rax
    0x2709fa1: add    rdi,0x98
    0x2709fa8: movsxd rsi,esi
    0x2709fab: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2709fb0: mov    eax,DWORD PTR [rax]
    0x2709fb2: pop    rcx
    0x2709fb3: ret
    */
    throw "TODO: reconstruct 0x2709fa0";
}
// XP2 pending 0x2709fc0
int GameCore::Cache::City::BuildQueue::GetUnitCost(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x2709fc0: push   rax
    0x2709fc1: add    rdi,0xb0
    0x2709fc8: movsxd rsi,esi
    0x2709fcb: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2709fd0: mov    eax,DWORD PTR [rax]
    0x2709fd2: pop    rcx
    0x2709fd3: ret
    */
    throw "TODO: reconstruct 0x2709fc0";
}
// XP2 pending 0x2709fe0
int GameCore::Cache::City::BuildQueue::GetUnitCorpsCost(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x2709fe0: push   rax
    0x2709fe1: add    rdi,0xc8
    0x2709fe8: movsxd rsi,esi
    0x2709feb: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2709ff0: mov    eax,DWORD PTR [rax]
    0x2709ff2: pop    rcx
    0x2709ff3: ret
    */
    throw "TODO: reconstruct 0x2709fe0";
}
// XP2 pending 0x270a000
int GameCore::Cache::City::BuildQueue::GetUnitArmyCost(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x270a000: push   rax
    0x270a001: add    rdi,0xe0
    0x270a008: movsxd rsi,esi
    0x270a00b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270a010: mov    eax,DWORD PTR [rax]
    0x270a012: pop    rcx
    0x270a013: ret
    */
    throw "TODO: reconstruct 0x270a000";
}
// XP2 pending 0x270a020
int GameCore::Cache::City::BuildQueue::GetUnitResourceCost(GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    /* XP2 assembly
    0x270a020: push   rbp
    0x270a021: push   r14
    0x270a023: push   rbx
    0x270a024: mov    ebp,edx
    0x270a026: mov    r14d,esi
    0x270a029: mov    rbx,rdi
    0x270a02c: lea    rdi,[rbx+0xf8]
    0x270a033: movsxd rsi,r14d
    0x270a036: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270a03b: cmp    ebp,0x2
    0x270a03e: je     270a054
    0x270a040: cmp    ebp,0x1
    0x270a043: jne    270a063
    0x270a045: mov    rdi,rbx
    0x270a048: mov    esi,r14d
    0x270a04b: pop    rbx
    0x270a04c: pop    r14
    0x270a04e: pop    rbp
    0x270a04f: jmp    1e5ab20 <GameCore::Cache::City::BuildQueue::GetUnitCorpsResourceCost(GameCore::UnitTypes) const@plt>
    0x270a054: mov    rdi,rbx
    0x270a057: mov    esi,r14d
    0x270a05a: pop    rbx
    0x270a05b: pop    r14
    0x270a05d: pop    rbp
    0x270a05e: jmp    1ec1370 <GameCore::Cache::City::BuildQueue::GetUnitArmyResourceCost(GameCore::UnitTypes) const@plt>
    0x270a063: mov    eax,DWORD PTR [rax]
    0x270a065: pop    rbx
    0x270a066: pop    r14
    0x270a068: pop    rbp
    0x270a069: ret
    */
    throw "TODO: reconstruct 0x270a020";
}
// XP2 pending 0x270a070
int GameCore::Cache::City::BuildQueue::GetUnitCorpsResourceCost(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x270a070: push   rax
    0x270a071: add    rdi,0x110
    0x270a078: movsxd rsi,esi
    0x270a07b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270a080: mov    eax,DWORD PTR [rax]
    0x270a082: pop    rcx
    0x270a083: ret
    */
    throw "TODO: reconstruct 0x270a070";
}
// XP2 pending 0x270a090
int GameCore::Cache::City::BuildQueue::GetUnitArmyResourceCost(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x270a090: push   rax
    0x270a091: add    rdi,0x128
    0x270a098: movsxd rsi,esi
    0x270a09b: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270a0a0: mov    eax,DWORD PTR [rax]
    0x270a0a2: pop    rcx
    0x270a0a3: ret
    */
    throw "TODO: reconstruct 0x270a090";
}
// XP2 pending 0x270a0b0
int GameCore::Cache::City::BuildQueue::GetBuildingCost(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270a0b0: push   rax
    0x270a0b1: add    rdi,0x140
    0x270a0b8: movsxd rsi,esi
    0x270a0bb: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270a0c0: mov    eax,DWORD PTR [rax]
    0x270a0c2: pop    rcx
    0x270a0c3: ret
    */
    throw "TODO: reconstruct 0x270a0b0";
}
// XP2 pending 0x270a0d0
int GameCore::Cache::City::BuildQueue::GetDistrictCost(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x270a0d0: push   rax
    0x270a0d1: add    rdi,0x158
    0x270a0d8: movsxd rsi,esi
    0x270a0db: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270a0e0: mov    eax,DWORD PTR [rax]
    0x270a0e2: pop    rcx
    0x270a0e3: ret
    */
    throw "TODO: reconstruct 0x270a0d0";
}
// XP2 pending 0x270a0f0
int GameCore::Cache::City::BuildQueue::GetProjectCost(GameCore::ProjectTypes eProject) const {
    /* XP2 assembly
    0x270a0f0: push   rax
    0x270a0f1: add    rdi,0x170
    0x270a0f8: movsxd rsi,esi
    0x270a0fb: call   1e75420 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x270a100: mov    eax,DWORD PTR [rax]
    0x270a102: pop    rcx
    0x270a103: ret
    */
    throw "TODO: reconstruct 0x270a0f0";
}
// XP2 pending 0x270b210
uint GameCore::Cache::City::BuildQueue::GetConstructionLocationListSize() const {
    /* XP2 assembly
    0x270b210: add    rdi,0x38
    0x270b214: jmp    1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x270b210";
}
// XP2 pending 0x270b220
uint GameCore::Cache::City::BuildQueue::GetConstructionLocationList(short * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b220: push   rbp
    0x270b221: push   r14
    0x270b223: push   rbx
    0x270b224: mov    ebp,edx
    0x270b226: mov    r14,rsi
    0x270b229: mov    rbx,rdi
    0x270b22c: add    rbx,0x38
    0x270b230: mov    rdi,rbx
    0x270b233: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b238: test   r14,r14
    0x270b23b: je     270b269
    0x270b23d: cmp    eax,ebp
    0x270b23f: ja     270b24b
    0x270b241: mov    rdi,rbx
    0x270b244: call   1fad870 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b249: mov    ebp,eax
    0x270b24b: test   ebp,ebp
    0x270b24d: je     270b26d
    0x270b24f: mov    rdi,rbx
    0x270b252: call   1eee6f0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b257: mov    edx,ebp
    0x270b259: add    rdx,rdx
    0x270b25c: mov    rdi,r14
    0x270b25f: mov    rsi,rax
    0x270b262: call   1e25e30 <memcpy@plt>
    0x270b267: jmp    270b26f
    0x270b269: mov    ebp,eax
    0x270b26b: jmp    270b26f
    0x270b26d: xor    ebp,ebp
    0x270b26f: mov    eax,ebp
    0x270b271: pop    rbx
    0x270b272: pop    r14
    0x270b274: pop    rbp
    0x270b275: ret
    */
    throw "TODO: reconstruct 0x270b220";
}
// XP2 pending 0x270b280
uint GameCore::Cache::City::BuildQueue::GetUnitListSize() const {
    /* XP2 assembly
    0x270b280: add    rdi,0x50
    0x270b284: jmp    1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x270b280";
}
// XP2 pending 0x270b290
void GameCore::Cache::City::BuildQueue::GetUnitsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b290: push   rbp
    0x270b291: push   r14
    0x270b293: push   rbx
    0x270b294: mov    ebp,edx
    0x270b296: mov    r14,rsi
    0x270b299: mov    rbx,rdi
    0x270b29c: test   r14,r14
    0x270b29f: je     270b2dc
    0x270b2a1: add    rbx,0x50
    0x270b2a5: mov    rdi,rbx
    0x270b2a8: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b2ad: cmp    eax,ebp
    0x270b2af: ja     270b2bb
    0x270b2b1: mov    rdi,rbx
    0x270b2b4: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b2b9: mov    ebp,eax
    0x270b2bb: test   ebp,ebp
    0x270b2bd: je     270b2dc
    0x270b2bf: mov    rdi,rbx
    0x270b2c2: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b2c7: mov    edx,ebp
    0x270b2c9: shl    rdx,0x2
    0x270b2cd: mov    rdi,r14
    0x270b2d0: mov    rsi,rax
    0x270b2d3: pop    rbx
    0x270b2d4: pop    r14
    0x270b2d6: pop    rbp
    0x270b2d7: jmp    1e25e30 <memcpy@plt>
    0x270b2dc: pop    rbx
    0x270b2dd: pop    r14
    0x270b2df: pop    rbp
    0x270b2e0: ret
    */
    throw "TODO: reconstruct 0x270b290";
}
// XP2 pending 0x270b2f0
void GameCore::Cache::City::BuildQueue::GetUnitsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b2f0: push   rbp
    0x270b2f1: push   r14
    0x270b2f3: push   rbx
    0x270b2f4: mov    ebp,edx
    0x270b2f6: mov    r14,rsi
    0x270b2f9: mov    rbx,rdi
    0x270b2fc: test   r14,r14
    0x270b2ff: je     270b33f
    0x270b301: add    rbx,0xb0
    0x270b308: mov    rdi,rbx
    0x270b30b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b310: cmp    eax,ebp
    0x270b312: ja     270b31e
    0x270b314: mov    rdi,rbx
    0x270b317: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b31c: mov    ebp,eax
    0x270b31e: test   ebp,ebp
    0x270b320: je     270b33f
    0x270b322: mov    rdi,rbx
    0x270b325: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b32a: mov    edx,ebp
    0x270b32c: shl    rdx,0x2
    0x270b330: mov    rdi,r14
    0x270b333: mov    rsi,rax
    0x270b336: pop    rbx
    0x270b337: pop    r14
    0x270b339: pop    rbp
    0x270b33a: jmp    1e25e30 <memcpy@plt>
    0x270b33f: pop    rbx
    0x270b340: pop    r14
    0x270b342: pop    rbp
    0x270b343: ret
    */
    throw "TODO: reconstruct 0x270b2f0";
}
// XP2 pending 0x270b350
void GameCore::Cache::City::BuildQueue::GetUnitsCorpsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b350: push   rbp
    0x270b351: push   r14
    0x270b353: push   rbx
    0x270b354: mov    ebp,edx
    0x270b356: mov    r14,rsi
    0x270b359: mov    rbx,rdi
    0x270b35c: test   r14,r14
    0x270b35f: je     270b39f
    0x270b361: add    rbx,0xc8
    0x270b368: mov    rdi,rbx
    0x270b36b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b370: cmp    eax,ebp
    0x270b372: ja     270b37e
    0x270b374: mov    rdi,rbx
    0x270b377: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b37c: mov    ebp,eax
    0x270b37e: test   ebp,ebp
    0x270b380: je     270b39f
    0x270b382: mov    rdi,rbx
    0x270b385: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b38a: mov    edx,ebp
    0x270b38c: shl    rdx,0x2
    0x270b390: mov    rdi,r14
    0x270b393: mov    rsi,rax
    0x270b396: pop    rbx
    0x270b397: pop    r14
    0x270b399: pop    rbp
    0x270b39a: jmp    1e25e30 <memcpy@plt>
    0x270b39f: pop    rbx
    0x270b3a0: pop    r14
    0x270b3a2: pop    rbp
    0x270b3a3: ret
    */
    throw "TODO: reconstruct 0x270b350";
}
// XP2 pending 0x270b3b0
void GameCore::Cache::City::BuildQueue::GetUnitsArmyCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b3b0: push   rbp
    0x270b3b1: push   r14
    0x270b3b3: push   rbx
    0x270b3b4: mov    ebp,edx
    0x270b3b6: mov    r14,rsi
    0x270b3b9: mov    rbx,rdi
    0x270b3bc: test   r14,r14
    0x270b3bf: je     270b3ff
    0x270b3c1: add    rbx,0xe0
    0x270b3c8: mov    rdi,rbx
    0x270b3cb: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b3d0: cmp    eax,ebp
    0x270b3d2: ja     270b3de
    0x270b3d4: mov    rdi,rbx
    0x270b3d7: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b3dc: mov    ebp,eax
    0x270b3de: test   ebp,ebp
    0x270b3e0: je     270b3ff
    0x270b3e2: mov    rdi,rbx
    0x270b3e5: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b3ea: mov    edx,ebp
    0x270b3ec: shl    rdx,0x2
    0x270b3f0: mov    rdi,r14
    0x270b3f3: mov    rsi,rax
    0x270b3f6: pop    rbx
    0x270b3f7: pop    r14
    0x270b3f9: pop    rbp
    0x270b3fa: jmp    1e25e30 <memcpy@plt>
    0x270b3ff: pop    rbx
    0x270b400: pop    r14
    0x270b402: pop    rbp
    0x270b403: ret
    */
    throw "TODO: reconstruct 0x270b3b0";
}
// XP2 pending 0x270b410
void GameCore::Cache::City::BuildQueue::GetUnitsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b410: push   rbp
    0x270b411: push   r14
    0x270b413: push   rbx
    0x270b414: mov    ebp,edx
    0x270b416: mov    r14,rsi
    0x270b419: mov    rbx,rdi
    0x270b41c: test   r14,r14
    0x270b41f: je     270b45f
    0x270b421: add    rbx,0xf8
    0x270b428: mov    rdi,rbx
    0x270b42b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b430: cmp    eax,ebp
    0x270b432: ja     270b43e
    0x270b434: mov    rdi,rbx
    0x270b437: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b43c: mov    ebp,eax
    0x270b43e: test   ebp,ebp
    0x270b440: je     270b45f
    0x270b442: mov    rdi,rbx
    0x270b445: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b44a: mov    edx,ebp
    0x270b44c: shl    rdx,0x2
    0x270b450: mov    rdi,r14
    0x270b453: mov    rsi,rax
    0x270b456: pop    rbx
    0x270b457: pop    r14
    0x270b459: pop    rbp
    0x270b45a: jmp    1e25e30 <memcpy@plt>
    0x270b45f: pop    rbx
    0x270b460: pop    r14
    0x270b462: pop    rbp
    0x270b463: ret
    */
    throw "TODO: reconstruct 0x270b410";
}
// XP2 pending 0x270b470
void GameCore::Cache::City::BuildQueue::GetUnitsCorpsResourceCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b470: push   rbp
    0x270b471: push   r14
    0x270b473: push   rbx
    0x270b474: mov    ebp,edx
    0x270b476: mov    r14,rsi
    0x270b479: mov    rbx,rdi
    0x270b47c: test   r14,r14
    0x270b47f: je     270b4bf
    0x270b481: add    rbx,0x110
    0x270b488: mov    rdi,rbx
    0x270b48b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b490: cmp    eax,ebp
    0x270b492: ja     270b49e
    0x270b494: mov    rdi,rbx
    0x270b497: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b49c: mov    ebp,eax
    0x270b49e: test   ebp,ebp
    0x270b4a0: je     270b4bf
    0x270b4a2: mov    rdi,rbx
    0x270b4a5: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b4aa: mov    edx,ebp
    0x270b4ac: shl    rdx,0x2
    0x270b4b0: mov    rdi,r14
    0x270b4b3: mov    rsi,rax
    0x270b4b6: pop    rbx
    0x270b4b7: pop    r14
    0x270b4b9: pop    rbp
    0x270b4ba: jmp    1e25e30 <memcpy@plt>
    0x270b4bf: pop    rbx
    0x270b4c0: pop    r14
    0x270b4c2: pop    rbp
    0x270b4c3: ret
    */
    throw "TODO: reconstruct 0x270b470";
}
// XP2 pending 0x270b4d0
void GameCore::Cache::City::BuildQueue::GetUnitsArmyResourceCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b4d0: push   rbp
    0x270b4d1: push   r14
    0x270b4d3: push   rbx
    0x270b4d4: mov    ebp,edx
    0x270b4d6: mov    r14,rsi
    0x270b4d9: mov    rbx,rdi
    0x270b4dc: test   r14,r14
    0x270b4df: je     270b51f
    0x270b4e1: add    rbx,0x128
    0x270b4e8: mov    rdi,rbx
    0x270b4eb: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b4f0: cmp    eax,ebp
    0x270b4f2: ja     270b4fe
    0x270b4f4: mov    rdi,rbx
    0x270b4f7: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b4fc: mov    ebp,eax
    0x270b4fe: test   ebp,ebp
    0x270b500: je     270b51f
    0x270b502: mov    rdi,rbx
    0x270b505: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b50a: mov    edx,ebp
    0x270b50c: shl    rdx,0x2
    0x270b510: mov    rdi,r14
    0x270b513: mov    rsi,rax
    0x270b516: pop    rbx
    0x270b517: pop    r14
    0x270b519: pop    rbp
    0x270b51a: jmp    1e25e30 <memcpy@plt>
    0x270b51f: pop    rbx
    0x270b520: pop    r14
    0x270b522: pop    rbp
    0x270b523: ret
    */
    throw "TODO: reconstruct 0x270b4d0";
}
// XP2 pending 0x270b530
uint GameCore::Cache::City::BuildQueue::GetBuildingListSize() const {
    /* XP2 assembly
    0x270b530: add    rdi,0x68
    0x270b534: jmp    1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x270b530";
}
// XP2 pending 0x270b540
void GameCore::Cache::City::BuildQueue::GetBuildingsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b540: push   rbp
    0x270b541: push   r14
    0x270b543: push   rbx
    0x270b544: mov    ebp,edx
    0x270b546: mov    r14,rsi
    0x270b549: mov    rbx,rdi
    0x270b54c: test   r14,r14
    0x270b54f: je     270b58c
    0x270b551: add    rbx,0x68
    0x270b555: mov    rdi,rbx
    0x270b558: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b55d: cmp    eax,ebp
    0x270b55f: ja     270b56b
    0x270b561: mov    rdi,rbx
    0x270b564: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b569: mov    ebp,eax
    0x270b56b: test   ebp,ebp
    0x270b56d: je     270b58c
    0x270b56f: mov    rdi,rbx
    0x270b572: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b577: mov    edx,ebp
    0x270b579: shl    rdx,0x2
    0x270b57d: mov    rdi,r14
    0x270b580: mov    rsi,rax
    0x270b583: pop    rbx
    0x270b584: pop    r14
    0x270b586: pop    rbp
    0x270b587: jmp    1e25e30 <memcpy@plt>
    0x270b58c: pop    rbx
    0x270b58d: pop    r14
    0x270b58f: pop    rbp
    0x270b590: ret
    */
    throw "TODO: reconstruct 0x270b540";
}
// XP2 pending 0x270b5a0
void GameCore::Cache::City::BuildQueue::GetBuildingsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b5a0: push   rbp
    0x270b5a1: push   r14
    0x270b5a3: push   rbx
    0x270b5a4: mov    ebp,edx
    0x270b5a6: mov    r14,rsi
    0x270b5a9: mov    rbx,rdi
    0x270b5ac: test   r14,r14
    0x270b5af: je     270b5ef
    0x270b5b1: add    rbx,0x140
    0x270b5b8: mov    rdi,rbx
    0x270b5bb: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b5c0: cmp    eax,ebp
    0x270b5c2: ja     270b5ce
    0x270b5c4: mov    rdi,rbx
    0x270b5c7: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b5cc: mov    ebp,eax
    0x270b5ce: test   ebp,ebp
    0x270b5d0: je     270b5ef
    0x270b5d2: mov    rdi,rbx
    0x270b5d5: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b5da: mov    edx,ebp
    0x270b5dc: shl    rdx,0x2
    0x270b5e0: mov    rdi,r14
    0x270b5e3: mov    rsi,rax
    0x270b5e6: pop    rbx
    0x270b5e7: pop    r14
    0x270b5e9: pop    rbp
    0x270b5ea: jmp    1e25e30 <memcpy@plt>
    0x270b5ef: pop    rbx
    0x270b5f0: pop    r14
    0x270b5f2: pop    rbp
    0x270b5f3: ret
    */
    throw "TODO: reconstruct 0x270b5a0";
}
// XP2 pending 0x270b600
uint GameCore::Cache::City::BuildQueue::GetDistrictListSize() const {
    /* XP2 assembly
    0x270b600: sub    rdi,0xffffffffffffff80
    0x270b604: jmp    1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x270b600";
}
// XP2 pending 0x270b610
void GameCore::Cache::City::BuildQueue::GetDistrictsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b610: push   rbp
    0x270b611: push   r14
    0x270b613: push   rbx
    0x270b614: mov    ebp,edx
    0x270b616: mov    r14,rsi
    0x270b619: mov    rbx,rdi
    0x270b61c: test   r14,r14
    0x270b61f: je     270b65c
    0x270b621: sub    rbx,0xffffffffffffff80
    0x270b625: mov    rdi,rbx
    0x270b628: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b62d: cmp    eax,ebp
    0x270b62f: ja     270b63b
    0x270b631: mov    rdi,rbx
    0x270b634: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b639: mov    ebp,eax
    0x270b63b: test   ebp,ebp
    0x270b63d: je     270b65c
    0x270b63f: mov    rdi,rbx
    0x270b642: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b647: mov    edx,ebp
    0x270b649: shl    rdx,0x2
    0x270b64d: mov    rdi,r14
    0x270b650: mov    rsi,rax
    0x270b653: pop    rbx
    0x270b654: pop    r14
    0x270b656: pop    rbp
    0x270b657: jmp    1e25e30 <memcpy@plt>
    0x270b65c: pop    rbx
    0x270b65d: pop    r14
    0x270b65f: pop    rbp
    0x270b660: ret
    */
    throw "TODO: reconstruct 0x270b610";
}
// XP2 pending 0x270b670
void GameCore::Cache::City::BuildQueue::GetDistrictsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b670: push   rbp
    0x270b671: push   r14
    0x270b673: push   rbx
    0x270b674: mov    ebp,edx
    0x270b676: mov    r14,rsi
    0x270b679: mov    rbx,rdi
    0x270b67c: test   r14,r14
    0x270b67f: je     270b6bf
    0x270b681: add    rbx,0x158
    0x270b688: mov    rdi,rbx
    0x270b68b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b690: cmp    eax,ebp
    0x270b692: ja     270b69e
    0x270b694: mov    rdi,rbx
    0x270b697: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b69c: mov    ebp,eax
    0x270b69e: test   ebp,ebp
    0x270b6a0: je     270b6bf
    0x270b6a2: mov    rdi,rbx
    0x270b6a5: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b6aa: mov    edx,ebp
    0x270b6ac: shl    rdx,0x2
    0x270b6b0: mov    rdi,r14
    0x270b6b3: mov    rsi,rax
    0x270b6b6: pop    rbx
    0x270b6b7: pop    r14
    0x270b6b9: pop    rbp
    0x270b6ba: jmp    1e25e30 <memcpy@plt>
    0x270b6bf: pop    rbx
    0x270b6c0: pop    r14
    0x270b6c2: pop    rbp
    0x270b6c3: ret
    */
    throw "TODO: reconstruct 0x270b670";
}
// XP2 pending 0x270b6d0
uint GameCore::Cache::City::BuildQueue::GetProjectListSize() const {
    /* XP2 assembly
    0x270b6d0: add    rdi,0x98
    0x270b6d7: jmp    1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    */
    throw "TODO: reconstruct 0x270b6d0";
}
// XP2 pending 0x270b6e0
void GameCore::Cache::City::BuildQueue::GetProjectsProgress(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b6e0: push   rbp
    0x270b6e1: push   r14
    0x270b6e3: push   rbx
    0x270b6e4: mov    ebp,edx
    0x270b6e6: mov    r14,rsi
    0x270b6e9: mov    rbx,rdi
    0x270b6ec: test   r14,r14
    0x270b6ef: je     270b72f
    0x270b6f1: add    rbx,0x98
    0x270b6f8: mov    rdi,rbx
    0x270b6fb: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b700: cmp    eax,ebp
    0x270b702: ja     270b70e
    0x270b704: mov    rdi,rbx
    0x270b707: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b70c: mov    ebp,eax
    0x270b70e: test   ebp,ebp
    0x270b710: je     270b72f
    0x270b712: mov    rdi,rbx
    0x270b715: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b71a: mov    edx,ebp
    0x270b71c: shl    rdx,0x2
    0x270b720: mov    rdi,r14
    0x270b723: mov    rsi,rax
    0x270b726: pop    rbx
    0x270b727: pop    r14
    0x270b729: pop    rbp
    0x270b72a: jmp    1e25e30 <memcpy@plt>
    0x270b72f: pop    rbx
    0x270b730: pop    r14
    0x270b732: pop    rbp
    0x270b733: ret
    */
    throw "TODO: reconstruct 0x270b6e0";
}
// XP2 pending 0x270b740
void GameCore::Cache::City::BuildQueue::GetProjectsCost(int * pkBuffer, uint uiBufferSize) const {
    /* XP2 assembly
    0x270b740: push   rbp
    0x270b741: push   r14
    0x270b743: push   rbx
    0x270b744: mov    ebp,edx
    0x270b746: mov    r14,rsi
    0x270b749: mov    rbx,rdi
    0x270b74c: test   r14,r14
    0x270b74f: je     270b78f
    0x270b751: add    rbx,0x170
    0x270b758: mov    rdi,rbx
    0x270b75b: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b760: cmp    eax,ebp
    0x270b762: ja     270b76e
    0x270b764: mov    rdi,rbx
    0x270b767: call   1e25c70 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x270b76c: mov    ebp,eax
    0x270b76e: test   ebp,ebp
    0x270b770: je     270b78f
    0x270b772: mov    rdi,rbx
    0x270b775: call   1e6f860 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data() const@plt>
    0x270b77a: mov    edx,ebp
    0x270b77c: shl    rdx,0x2
    0x270b780: mov    rdi,r14
    0x270b783: mov    rsi,rax
    0x270b786: pop    rbx
    0x270b787: pop    r14
    0x270b789: pop    rbp
    0x270b78a: jmp    1e25e30 <memcpy@plt>
    0x270b78f: pop    rbx
    0x270b790: pop    r14
    0x270b792: pop    rbp
    0x270b793: ret
    */
    throw "TODO: reconstruct 0x270b740";
}
// XP2 pending 0x270ab90
int GameCore::Cache::City::BuildQueue::NumEntries(GameCore::UnitTypes eUnit) const {
    /* XP2 assembly
    0x270ab90: push   rbp
    0x270ab91: push   r15
    0x270ab93: push   r14
    0x270ab95: push   rbx
    0x270ab96: push   rax
    0x270ab97: mov    rbx,rdi
    0x270ab9a: mov    edi,esi
    0x270ab9c: call   1ee7a10 <GameCore::Types::GetIndex(GameCore::UnitTypes)@plt>
    0x270aba1: mov    r14d,eax
    0x270aba4: mov    rdi,rbx
    0x270aba7: call   1ea3a10 <GameCore::Cache::City::BuildQueue::GetSize() const@plt>
    0x270abac: test   eax,eax
    0x270abae: je     270abf4
    0x270abb0: xor    ebp,ebp
    0x270abb2: xor    r15d,r15d
    0x270abb5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x270abc0: mov    rdi,rbx
    0x270abc3: mov    esi,ebp
    0x270abc5: call   1f1a280 <GameCore::Cache::City::BuildQueue::GetAt(unsigned int) const@plt>
    0x270abca: cmp    DWORD PTR [rax+0x2c],0x0
    0x270abce: jne    270abe3
    0x270abd0: mov    rdi,rax
    0x270abd3: call   1eaca10 <GameCore::City::Operations::Build::ClassParameters::GetUnitType() const@plt>
    0x270abd8: xor    ecx,ecx
    0x270abda: cmp    eax,r14d
    0x270abdd: sete   cl
    0x270abe0: add    r15d,ecx
    0x270abe3: add    ebp,0x1
    0x270abe6: mov    rdi,rbx
    0x270abe9: call   1ea3a10 <GameCore::Cache::City::BuildQueue::GetSize() const@plt>
    0x270abee: cmp    ebp,eax
    0x270abf0: jb     270abc0
    0x270abf2: jmp    270abf7
    0x270abf4: xor    r15d,r15d
    0x270abf7: mov    eax,r15d
    0x270abfa: add    rsp,0x8
    0x270abfe: pop    rbx
    0x270abff: pop    r14
    0x270ac01: pop    r15
    0x270ac03: pop    rbp
    0x270ac04: ret
    */
    throw "TODO: reconstruct 0x270ab90";
}
// XP2 pending 0x270ac10
int GameCore::Cache::City::BuildQueue::NumEntries(GameCore::BuildingTypes eBuilding) const {
    /* XP2 assembly
    0x270ac10: push   rbp
    0x270ac11: push   r15
    0x270ac13: push   r14
    0x270ac15: push   rbx
    0x270ac16: push   rax
    0x270ac17: mov    rbx,rdi
    0x270ac1a: mov    edi,esi
    0x270ac1c: call   1fb6db0 <GameCore::Types::GetIndex(GameCore::BuildingTypes)@plt>
    0x270ac21: mov    r14d,eax
    0x270ac24: mov    rdi,rbx
    0x270ac27: call   1ea3a10 <GameCore::Cache::City::BuildQueue::GetSize() const@plt>
    0x270ac2c: test   eax,eax
    0x270ac2e: je     270ac74
    0x270ac30: xor    ebp,ebp
    0x270ac32: xor    r15d,r15d
    0x270ac35: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x270ac40: mov    rdi,rbx
    0x270ac43: mov    esi,ebp
    0x270ac45: call   1f1a280 <GameCore::Cache::City::BuildQueue::GetAt(unsigned int) const@plt>
    0x270ac4a: cmp    DWORD PTR [rax+0x2c],0x1
    0x270ac4e: jne    270ac63
    0x270ac50: mov    rdi,rax
    0x270ac53: call   1e4a420 <GameCore::City::Operations::Build::ClassParameters::GetBuildingType() const@plt>
    0x270ac58: xor    ecx,ecx
    0x270ac5a: cmp    eax,r14d
    0x270ac5d: sete   cl
    0x270ac60: add    r15d,ecx
    0x270ac63: add    ebp,0x1
    0x270ac66: mov    rdi,rbx
    0x270ac69: call   1ea3a10 <GameCore::Cache::City::BuildQueue::GetSize() const@plt>
    0x270ac6e: cmp    ebp,eax
    0x270ac70: jb     270ac40
    0x270ac72: jmp    270ac77
    0x270ac74: xor    r15d,r15d
    0x270ac77: mov    eax,r15d
    0x270ac7a: add    rsp,0x8
    0x270ac7e: pop    rbx
    0x270ac7f: pop    r14
    0x270ac81: pop    r15
    0x270ac83: pop    rbp
    0x270ac84: ret
    */
    throw "TODO: reconstruct 0x270ac10";
}
// XP2 pending 0x270ac90
int GameCore::Cache::City::BuildQueue::NumEntries(GameCore::DistrictTypes eDistrict) const {
    /* XP2 assembly
    0x270ac90: push   rbp
    0x270ac91: push   r15
    0x270ac93: push   r14
    0x270ac95: push   rbx
    0x270ac96: push   rax
    0x270ac97: mov    rbx,rdi
    0x270ac9a: mov    edi,esi
    0x270ac9c: call   1e28220 <GameCore::Types::GetIndex(GameCore::DistrictTypes)@plt>
    0x270aca1: mov    r14d,eax
    0x270aca4: mov    rdi,rbx
    0x270aca7: call   1ea3a10 <GameCore::Cache::City::BuildQueue::GetSize() const@plt>
    0x270acac: test   eax,eax
    0x270acae: je     270acf4
    0x270acb0: xor    ebp,ebp
    0x270acb2: xor    r15d,r15d
    0x270acb5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x270acc0: mov    rdi,rbx
    0x270acc3: mov    esi,ebp
    0x270acc5: call   1f1a280 <GameCore::Cache::City::BuildQueue::GetAt(unsigned int) const@plt>
    0x270acca: cmp    DWORD PTR [rax+0x2c],0x2
    0x270acce: jne    270ace3
    0x270acd0: mov    rdi,rax
    0x270acd3: call   1e4b800 <GameCore::City::Operations::Build::ClassParameters::GetDistrictType() const@plt>
    0x270acd8: xor    ecx,ecx
    0x270acda: cmp    eax,r14d
    0x270acdd: sete   cl
    0x270ace0: add    r15d,ecx
    0x270ace3: add    ebp,0x1
    0x270ace6: mov    rdi,rbx
    0x270ace9: call   1ea3a10 <GameCore::Cache::City::BuildQueue::GetSize() const@plt>
    0x270acee: cmp    ebp,eax
    0x270acf0: jb     270acc0
    0x270acf2: jmp    270acf7
    0x270acf4: xor    r15d,r15d
    0x270acf7: mov    eax,r15d
    0x270acfa: add    rsp,0x8
    0x270acfe: pop    rbx
    0x270acff: pop    r14
    0x270ad01: pop    r15
    0x270ad03: pop    rbp
    0x270ad04: ret
    */
    throw "TODO: reconstruct 0x270ac90";
}
// XP2 pending 0x270ad10
int GameCore::Cache::City::BuildQueue::NumEntries(GameCore::ProjectTypes eProject) const {
    /* XP2 assembly
    0x270ad10: push   rbp
    0x270ad11: push   r15
    0x270ad13: push   r14
    0x270ad15: push   rbx
    0x270ad16: push   rax
    0x270ad17: mov    rbx,rdi
    0x270ad1a: mov    edi,esi
    0x270ad1c: call   1e9d6c0 <GameCore::Types::GetIndex(GameCore::ProjectTypes)@plt>
    0x270ad21: mov    r14d,eax
    0x270ad24: mov    rdi,rbx
    0x270ad27: call   1ea3a10 <GameCore::Cache::City::BuildQueue::GetSize() const@plt>
    0x270ad2c: test   eax,eax
    0x270ad2e: je     270ad74
    0x270ad30: xor    ebp,ebp
    0x270ad32: xor    r15d,r15d
    0x270ad35: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x270ad40: mov    rdi,rbx
    0x270ad43: mov    esi,ebp
    0x270ad45: call   1f1a280 <GameCore::Cache::City::BuildQueue::GetAt(unsigned int) const@plt>
    0x270ad4a: cmp    DWORD PTR [rax+0x2c],0x3
    0x270ad4e: jne    270ad63
    0x270ad50: mov    rdi,rax
    0x270ad53: call   1e77460 <GameCore::City::Operations::Build::ClassParameters::GetProjectType() const@plt>
    0x270ad58: xor    ecx,ecx
    0x270ad5a: cmp    eax,r14d
    0x270ad5d: sete   cl
    0x270ad60: add    r15d,ecx
    0x270ad63: add    ebp,0x1
    0x270ad66: mov    rdi,rbx
    0x270ad69: call   1ea3a10 <GameCore::Cache::City::BuildQueue::GetSize() const@plt>
    0x270ad6e: cmp    ebp,eax
    0x270ad70: jb     270ad40
    0x270ad72: jmp    270ad77
    0x270ad74: xor    r15d,r15d
    0x270ad77: mov    eax,r15d
    0x270ad7a: add    rsp,0x8
    0x270ad7e: pop    rbx
    0x270ad7f: pop    r14
    0x270ad81: pop    r15
    0x270ad83: pop    rbp
    0x270ad84: ret
    */
    throw "TODO: reconstruct 0x270ad10";
}
// XP2 pending 0x270ad90
int GameCore::Cache::City::BuildQueue::NumEntries(GameCore::HashID eProductionHash) const {
    /* XP2 assembly
    0x270ad90: push   rbp
    0x270ad91: push   r14
    0x270ad93: push   rbx
    0x270ad94: sub    rsp,0x10
    0x270ad98: mov    r14,rdi
    0x270ad9b: mov    DWORD PTR [rsp+0x8],esi
    0x270ad9f: lea    rdi,[rsp+0x8]
    0x270ada4: call   1f543a0 <GameCore::HashID::IsHash() const@plt>
    0x270ada9: xor    ebp,ebp
    0x270adab: test   al,al
    0x270adad: je     270ae8a
    0x270adb3: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x270adb8: mov    rbx,rax
    0x270adbb: lea    rdi,[rsp+0x8]
    0x270adc0: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x270adc5: mov    rdi,rbx
    0x270adc8: mov    esi,eax
    0x270adca: call   1e728a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::Find(unsigned int) const@plt>
    0x270adcf: test   rax,rax
    0x270add2: je     270adeb
    0x270add4: mov    rdi,rax
    0x270add7: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x270addc: mov    rdi,r14
    0x270addf: mov    esi,eax
    0x270ade1: call   1e35a10 <GameCore::Cache::City::BuildQueue::NumEntries(GameCore::BuildingTypes) const@plt>
    0x270ade6: jmp    270ae88
    0x270adeb: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x270adf0: mov    rbx,rax
    0x270adf3: lea    rdi,[rsp+0x8]
    0x270adf8: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x270adfd: mov    rdi,rbx
    0x270ae00: mov    esi,eax
    0x270ae02: call   1eb18e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::Find(unsigned int) const@plt>
    0x270ae07: test   rax,rax
    0x270ae0a: je     270ae20
    0x270ae0c: mov    rdi,rax
    0x270ae0f: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x270ae14: mov    rdi,r14
    0x270ae17: mov    esi,eax
    0x270ae19: call   1e54b10 <GameCore::Cache::City::BuildQueue::NumEntries(GameCore::UnitTypes) const@plt>
    0x270ae1e: jmp    270ae88
    0x270ae20: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x270ae25: mov    rbx,rax
    0x270ae28: lea    rdi,[rsp+0x8]
    0x270ae2d: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x270ae32: mov    rdi,rbx
    0x270ae35: mov    esi,eax
    0x270ae37: call   1e008d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::Find(unsigned int) const@plt>
    0x270ae3c: test   rax,rax
    0x270ae3f: je     270ae55
    0x270ae41: mov    rdi,rax
    0x270ae44: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x270ae49: mov    rdi,r14
    0x270ae4c: mov    esi,eax
    0x270ae4e: call   1e5c020 <GameCore::Cache::City::BuildQueue::NumEntries(GameCore::DistrictTypes) const@plt>
    0x270ae53: jmp    270ae88
    0x270ae55: call   1fa6760 <GameCore::Definitions::GetProjectDefinitions()@plt>
    0x270ae5a: mov    rbx,rax
    0x270ae5d: lea    rdi,[rsp+0x8]
    0x270ae62: call   1fb0730 <GameCore::HashID::operator unsigned int() const@plt>
    0x270ae67: mov    rdi,rbx
    0x270ae6a: mov    esi,eax
    0x270ae6c: call   1e7cb60 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Project>::Find(unsigned int) const@plt>
    0x270ae71: test   rax,rax
    0x270ae74: je     270ae8a
    0x270ae76: mov    rdi,rax
    0x270ae79: call   1e54a70 <GameCore::Definition::Project::GetCollectionIndex() const@plt>
    0x270ae7e: mov    rdi,r14
    0x270ae81: mov    esi,eax
    0x270ae83: call   1f7b570 <GameCore::Cache::City::BuildQueue::NumEntries(GameCore::ProjectTypes) const@plt>
    0x270ae88: mov    ebp,eax
    0x270ae8a: mov    eax,ebp
    0x270ae8c: add    rsp,0x10
    0x270ae90: pop    rbx
    0x270ae91: pop    r14
    0x270ae93: pop    rbp
    0x270ae94: ret
    */
    throw "TODO: reconstruct 0x270ad90";
}
// XP2 pending 0x2709730
void GameCore::Cache::City::BuildQueue::Check(const GameCore::City::BuildQueue * pkCityBuildQueue, const GameCore::Cache::City::BuildQueue::Values & kValues) {
    /* XP2 assembly
    0x2709730: push   rbp
    0x2709731: push   r14
    0x2709733: push   rbx
    0x2709734: sub    rsp,0xc0
    0x270973b: mov    r14,rdi
    0x270973e: call   1e2a8a0 <GameCore::City::BuildQueue::GetConstructionLocationListSize() const@plt>
    0x2709743: mov    ebx,eax
    0x2709745: lea    rbp,[rsp+0xa8]
    0x270974d: mov    rdi,rbp
    0x2709750: call   1ed74e0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2709755: mov    esi,ebx
    0x2709757: mov    rdi,rbp
    0x270975a: call   1e3d9d0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x270975f: lea    rdi,[rsp+0xa8]
    0x2709767: call   1e37920 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x270976c: mov    rdi,r14
    0x270976f: mov    rsi,rax
    0x2709772: mov    edx,ebx
    0x2709774: call   1ec6d20 <GameCore::City::BuildQueue::GetConstructionLocationList(short*, unsigned int) const@plt>
    0x2709779: lea    rdi,[rsp+0x18]
    0x270977e: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2709783: mov    rdi,rsp
    0x2709786: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270978b: lea    rdi,[rsp+0x90]
    0x2709793: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2709798: lea    rdi,[rsp+0x78]
    0x270979d: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27097a2: lea    rdi,[rsp+0x60]
    0x27097a7: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27097ac: lea    rdi,[rsp+0x48]
    0x27097b1: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27097b6: lea    rdi,[rsp+0x30]
    0x27097bb: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x27097c0: mov    rdi,r14
    0x27097c3: call   1f9d580 <GameCore::City::BuildQueue::GetUnitListSize() const@plt>
    0x27097c8: mov    ebp,eax
    0x27097ca: mov    ebx,ebp
    0x27097cc: lea    rdi,[rsp+0x18]
    0x27097d1: mov    rsi,rbx
    0x27097d4: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27097d9: mov    rdi,rsp
    0x27097dc: mov    rsi,rbx
    0x27097df: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27097e4: lea    rdi,[rsp+0x18]
    0x27097e9: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27097ee: mov    rdi,r14
    0x27097f1: mov    rsi,rax
    0x27097f4: mov    edx,ebp
    0x27097f6: call   1e97e30 <GameCore::City::BuildQueue::GetUnitsProgress(int*, unsigned int) const@plt>
    0x27097fb: mov    rdi,rsp
    0x27097fe: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709803: mov    rdi,r14
    0x2709806: mov    rsi,rax
    0x2709809: mov    edx,ebp
    0x270980b: call   1ef5290 <GameCore::City::BuildQueue::GetUnitsCost(int*, unsigned int) const@plt>
    0x2709810: lea    rdi,[rsp+0x90]
    0x2709818: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x270981d: mov    rdi,r14
    0x2709820: mov    rsi,rax
    0x2709823: mov    edx,ebp
    0x2709825: call   1f7c960 <GameCore::City::BuildQueue::GetUnitsCorpsCost(int*, unsigned int) const@plt>
    0x270982a: lea    rdi,[rsp+0x78]
    0x270982f: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709834: mov    rdi,r14
    0x2709837: mov    rsi,rax
    0x270983a: mov    edx,ebp
    0x270983c: call   1e38ef0 <GameCore::City::BuildQueue::GetUnitsArmyCost(int*, unsigned int) const@plt>
    0x2709841: lea    rdi,[rsp+0x60]
    0x2709846: mov    rsi,rbx
    0x2709849: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x270984e: lea    rdi,[rsp+0x48]
    0x2709853: mov    rsi,rbx
    0x2709856: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x270985b: lea    rdi,[rsp+0x30]
    0x2709860: mov    rsi,rbx
    0x2709863: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709868: lea    rdi,[rsp+0x60]
    0x270986d: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709872: mov    rdi,r14
    0x2709875: mov    rsi,rax
    0x2709878: mov    edx,ebp
    0x270987a: call   1f014c0 <GameCore::City::BuildQueue::GetUnitsResourceCost(int*, unsigned int) const@plt>
    0x270987f: lea    rdi,[rsp+0x48]
    0x2709884: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709889: mov    rdi,r14
    0x270988c: mov    rsi,rax
    0x270988f: mov    edx,ebp
    0x2709891: call   1e17850 <GameCore::City::BuildQueue::GetUnitsCorpsResourceCost(int*, unsigned int) const@plt>
    0x2709896: lea    rdi,[rsp+0x30]
    0x270989b: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27098a0: mov    rdi,r14
    0x27098a3: mov    rsi,rax
    0x27098a6: mov    edx,ebp
    0x27098a8: call   1ef5170 <GameCore::City::BuildQueue::GetUnitsArmyResourceCost(int*, unsigned int) const@plt>
    0x27098ad: mov    rdi,r14
    0x27098b0: call   1e67d70 <GameCore::City::BuildQueue::GetBuildingListSize() const@plt>
    0x27098b5: mov    ebx,eax
    0x27098b7: mov    ebp,ebx
    0x27098b9: lea    rdi,[rsp+0x18]
    0x27098be: mov    rsi,rbp
    0x27098c1: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27098c6: mov    rdi,rsp
    0x27098c9: mov    rsi,rbp
    0x27098cc: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x27098d1: lea    rdi,[rsp+0x18]
    0x27098d6: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27098db: mov    rdi,r14
    0x27098de: mov    rsi,rax
    0x27098e1: mov    edx,ebx
    0x27098e3: call   1f9bf10 <GameCore::City::BuildQueue::GetBuildingsProgress(int*, unsigned int) const@plt>
    0x27098e8: mov    rdi,rsp
    0x27098eb: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x27098f0: mov    rdi,r14
    0x27098f3: mov    rsi,rax
    0x27098f6: mov    edx,ebx
    0x27098f8: call   1efd890 <GameCore::City::BuildQueue::GetBuildingsCost(int*, unsigned int) const@plt>
    0x27098fd: mov    rdi,r14
    0x2709900: call   1f6c6b0 <GameCore::City::BuildQueue::GetDistrictListSize() const@plt>
    0x2709905: mov    ebx,eax
    0x2709907: mov    ebp,ebx
    0x2709909: lea    rdi,[rsp+0x18]
    0x270990e: mov    rsi,rbp
    0x2709911: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709916: mov    rdi,rsp
    0x2709919: mov    rsi,rbp
    0x270991c: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709921: lea    rdi,[rsp+0x18]
    0x2709926: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x270992b: mov    rdi,r14
    0x270992e: mov    rsi,rax
    0x2709931: mov    edx,ebx
    0x2709933: call   1e1d1c0 <GameCore::City::BuildQueue::GetDistrictsProgress(int*, unsigned int) const@plt>
    0x2709938: mov    rdi,rsp
    0x270993b: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709940: mov    rdi,r14
    0x2709943: mov    rsi,rax
    0x2709946: mov    edx,ebx
    0x2709948: call   1f38870 <GameCore::City::BuildQueue::GetDistrictsCost(int*, unsigned int) const@plt>
    0x270994d: mov    rdi,r14
    0x2709950: call   1e673a0 <GameCore::City::BuildQueue::GetProjectListSize() const@plt>
    0x2709955: mov    ebx,eax
    0x2709957: mov    ebp,ebx
    0x2709959: lea    rdi,[rsp+0x18]
    0x270995e: mov    rsi,rbp
    0x2709961: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709966: mov    rdi,rsp
    0x2709969: mov    rsi,rbp
    0x270996c: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709971: lea    rdi,[rsp+0x18]
    0x2709976: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x270997b: mov    rdi,r14
    0x270997e: mov    rsi,rax
    0x2709981: mov    edx,ebx
    0x2709983: call   1e2c120 <GameCore::City::BuildQueue::GetProjectsProgress(int*, unsigned int) const@plt>
    0x2709988: mov    rdi,rsp
    0x270998b: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709990: mov    rdi,r14
    0x2709993: mov    rsi,rax
    0x2709996: mov    edx,ebx
    0x2709998: call   1eccb30 <GameCore::City::BuildQueue::GetProjectsCost(int*, unsigned int) const@plt>
    0x270999d: lea    rdi,[rsp+0x30]
    0x27099a2: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27099a7: lea    rdi,[rsp+0x48]
    0x27099ac: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27099b1: lea    rdi,[rsp+0x60]
    0x27099b6: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27099bb: lea    rdi,[rsp+0x78]
    0x27099c0: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27099c5: lea    rdi,[rsp+0x90]
    0x27099cd: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27099d2: mov    rdi,rsp
    0x27099d5: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27099da: lea    rdi,[rsp+0x18]
    0x27099df: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27099e4: lea    rdi,[rsp+0xa8]
    0x27099ec: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27099f1: add    rsp,0xc0
    0x27099f8: pop    rbx
    0x27099f9: pop    r14
    0x27099fb: pop    rbp
    0x27099fc: ret
    0x27099fd: mov    rbx,rax
    0x2709a00: jmp    2709a32
    0x2709a02: mov    rbx,rax
    0x2709a05: jmp    2709a3c
    0x2709a07: mov    rbx,rax
    0x2709a0a: jmp    2709a46
    0x2709a0c: mov    rbx,rax
    0x2709a0f: jmp    2709a50
    0x2709a11: mov    rbx,rax
    0x2709a14: jmp    2709a5d
    0x2709a16: mov    rbx,rax
    0x2709a19: jmp    2709a65
    0x2709a1b: mov    rbx,rax
    0x2709a1e: jmp    2709a6f
    0x2709a20: mov    rbx,rax
    0x2709a23: jmp    2709a6f
    0x2709a25: mov    rbx,rax
    0x2709a28: lea    rdi,[rsp+0x30]
    0x2709a2d: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2709a32: lea    rdi,[rsp+0x48]
    0x2709a37: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2709a3c: lea    rdi,[rsp+0x60]
    0x2709a41: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2709a46: lea    rdi,[rsp+0x78]
    0x2709a4b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2709a50: lea    rdi,[rsp+0x90]
    0x2709a58: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2709a5d: mov    rdi,rsp
    0x2709a60: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2709a65: lea    rdi,[rsp+0x18]
    0x2709a6a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2709a6f: lea    rdi,[rsp+0xa8]
    0x2709a77: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2709a7c: mov    rdi,rbx
    0x2709a7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2709730";
}
// XP2 pending 0x2709a90
void GameCore::Cache::City::BuildQueue::Fill(const GameCore::City::BuildQueue * pkCityBuildQueue, GameCore::Cache::City::BuildQueue::Values & kValues) {
    /* XP2 assembly
    0x2709a90: push   rbp
    0x2709a91: push   r15
    0x2709a93: push   r14
    0x2709a95: push   r12
    0x2709a97: push   rbx
    0x2709a98: sub    rsp,0x10
    0x2709a9c: mov    r14,rsi
    0x2709a9f: mov    rbx,rdi
    0x2709aa2: lea    rbp,[rsp+0x8]
    0x2709aa7: mov    rdi,rbp
    0x2709aaa: mov    rsi,rbx
    0x2709aad: call   1e2b360 <GameCore::City::BuildQueue::GetProductionYield() const@plt>
    0x2709ab2: mov    rdi,rbp
    0x2709ab5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2709aba: mov    DWORD PTR [r14],eax
    0x2709abd: mov    rdi,rbx
    0x2709ac0: call   1fae700 <GameCore::City::BuildQueue::GetCurrentProductionTypeHash() const@plt>
    0x2709ac5: mov    DWORD PTR [r14+0x4],eax
    0x2709ac9: mov    rdi,rbx
    0x2709acc: call   1f79de0 <GameCore::City::BuildQueue::GetPreviousProductionTypeHash() const@plt>
    0x2709ad1: mov    DWORD PTR [r14+0x8],eax
    0x2709ad5: mov    rdi,rbx
    0x2709ad8: call   1ecd980 <GameCore::City::BuildQueue::GetCurrentProductionTypeModifier() const@plt>
    0x2709add: mov    DWORD PTR [r14+0xc],eax
    0x2709ae1: mov    rdi,rbx
    0x2709ae4: call   1ee1de0 <GameCore::City::BuildQueue::GetCurrentProductionBuilding() const@plt>
    0x2709ae9: mov    DWORD PTR [r14+0x10],eax
    0x2709aed: mov    rdi,rbx
    0x2709af0: call   1f9f840 <GameCore::City::BuildQueue::GetCurrentProductionDistrict() const@plt>
    0x2709af5: mov    DWORD PTR [r14+0x14],eax
    0x2709af9: mov    rdi,rbx
    0x2709afc: call   1e12bc0 <GameCore::City::BuildQueue::GetCurrentProductionUnit() const@plt>
    0x2709b01: mov    DWORD PTR [r14+0x18],eax
    0x2709b05: mov    rdi,rbx
    0x2709b08: call   1edc7c0 <GameCore::City::BuildQueue::GetCurrentProductionProject() const@plt>
    0x2709b0d: mov    DWORD PTR [r14+0x1c],eax
    0x2709b11: mov    rdi,rbx
    0x2709b14: call   1e726c0 <GameCore::City::BuildQueue::GetTurnsLeft() const@plt>
    0x2709b19: mov    DWORD PTR [r14+0x20],eax
    0x2709b1d: test   eax,eax
    0x2709b1f: js     2709b40
    0x2709b21: mov    rdi,rbx
    0x2709b24: call   1fae700 <GameCore::City::BuildQueue::GetCurrentProductionTypeHash() const@plt>
    0x2709b29: mov    rdi,rsp
    0x2709b2c: mov    esi,eax
    0x2709b2e: call   1f69e70 <GameCore::HashID::HashID(unsigned int)@plt>
    0x2709b33: mov    esi,DWORD PTR [rsp]
    0x2709b36: mov    rdi,rbx
    0x2709b39: call   1edfb30 <GameCore::City::BuildQueue::GetPercentComplete(GameCore::HashID) const@plt>
    0x2709b3e: jmp    2709b45
    0x2709b40: mov    eax,0x64
    0x2709b45: mov    DWORD PTR [r14+0x24],eax
    0x2709b49: mov    rdi,rbx
    0x2709b4c: call   1e2a8a0 <GameCore::City::BuildQueue::GetConstructionLocationListSize() const@plt>
    0x2709b51: mov    r15d,eax
    0x2709b54: lea    rbp,[r14+0x30]
    0x2709b58: mov    esi,r15d
    0x2709b5b: mov    rdi,rbp
    0x2709b5e: call   1e3d9d0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709b63: mov    rdi,rbp
    0x2709b66: call   1e37920 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709b6b: mov    rdi,rbx
    0x2709b6e: mov    rsi,rax
    0x2709b71: mov    edx,r15d
    0x2709b74: call   1ec6d20 <GameCore::City::BuildQueue::GetConstructionLocationList(short*, unsigned int) const@plt>
    0x2709b79: mov    rdi,rbx
    0x2709b7c: call   1f9d580 <GameCore::City::BuildQueue::GetUnitListSize() const@plt>
    0x2709b81: mov    r12d,eax
    0x2709b84: lea    rbp,[r14+0x48]
    0x2709b88: mov    r15d,r12d
    0x2709b8b: mov    rdi,rbp
    0x2709b8e: mov    rsi,r15
    0x2709b91: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709b96: mov    rdi,rbp
    0x2709b99: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709b9e: mov    rdi,rbx
    0x2709ba1: mov    rsi,rax
    0x2709ba4: mov    edx,r12d
    0x2709ba7: call   1e97e30 <GameCore::City::BuildQueue::GetUnitsProgress(int*, unsigned int) const@plt>
    0x2709bac: lea    rbp,[r14+0xa8]
    0x2709bb3: mov    rdi,rbp
    0x2709bb6: mov    rsi,r15
    0x2709bb9: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709bbe: mov    rdi,rbp
    0x2709bc1: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709bc6: mov    rdi,rbx
    0x2709bc9: mov    rsi,rax
    0x2709bcc: mov    edx,r12d
    0x2709bcf: call   1ef5290 <GameCore::City::BuildQueue::GetUnitsCost(int*, unsigned int) const@plt>
    0x2709bd4: lea    rbp,[r14+0xc0]
    0x2709bdb: mov    rdi,rbp
    0x2709bde: mov    rsi,r15
    0x2709be1: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709be6: mov    rdi,rbp
    0x2709be9: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709bee: mov    rdi,rbx
    0x2709bf1: mov    rsi,rax
    0x2709bf4: mov    edx,r12d
    0x2709bf7: call   1f7c960 <GameCore::City::BuildQueue::GetUnitsCorpsCost(int*, unsigned int) const@plt>
    0x2709bfc: lea    rbp,[r14+0xd8]
    0x2709c03: mov    rdi,rbp
    0x2709c06: mov    rsi,r15
    0x2709c09: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709c0e: mov    rdi,rbp
    0x2709c11: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709c16: mov    rdi,rbx
    0x2709c19: mov    rsi,rax
    0x2709c1c: mov    edx,r12d
    0x2709c1f: call   1e38ef0 <GameCore::City::BuildQueue::GetUnitsArmyCost(int*, unsigned int) const@plt>
    0x2709c24: lea    rbp,[r14+0xf0]
    0x2709c2b: mov    rdi,rbp
    0x2709c2e: mov    rsi,r15
    0x2709c31: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709c36: mov    rdi,rbp
    0x2709c39: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709c3e: mov    rdi,rbx
    0x2709c41: mov    rsi,rax
    0x2709c44: mov    edx,r12d
    0x2709c47: call   1f014c0 <GameCore::City::BuildQueue::GetUnitsResourceCost(int*, unsigned int) const@plt>
    0x2709c4c: lea    rbp,[r14+0x108]
    0x2709c53: mov    rdi,rbp
    0x2709c56: mov    rsi,r15
    0x2709c59: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709c5e: mov    rdi,rbp
    0x2709c61: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709c66: mov    rdi,rbx
    0x2709c69: mov    rsi,rax
    0x2709c6c: mov    edx,r12d
    0x2709c6f: call   1e17850 <GameCore::City::BuildQueue::GetUnitsCorpsResourceCost(int*, unsigned int) const@plt>
    0x2709c74: lea    rbp,[r14+0x120]
    0x2709c7b: mov    rdi,rbp
    0x2709c7e: mov    rsi,r15
    0x2709c81: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709c86: mov    rdi,rbp
    0x2709c89: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709c8e: mov    rdi,rbx
    0x2709c91: mov    rsi,rax
    0x2709c94: mov    edx,r12d
    0x2709c97: call   1ef5170 <GameCore::City::BuildQueue::GetUnitsArmyResourceCost(int*, unsigned int) const@plt>
    0x2709c9c: mov    rdi,rbx
    0x2709c9f: call   1e67d70 <GameCore::City::BuildQueue::GetBuildingListSize() const@plt>
    0x2709ca4: mov    r15d,eax
    0x2709ca7: lea    rbp,[r14+0x60]
    0x2709cab: mov    r12d,r15d
    0x2709cae: mov    rdi,rbp
    0x2709cb1: mov    rsi,r12
    0x2709cb4: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709cb9: mov    rdi,rbp
    0x2709cbc: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709cc1: mov    rdi,rbx
    0x2709cc4: mov    rsi,rax
    0x2709cc7: mov    edx,r15d
    0x2709cca: call   1f9bf10 <GameCore::City::BuildQueue::GetBuildingsProgress(int*, unsigned int) const@plt>
    0x2709ccf: lea    rbp,[r14+0x138]
    0x2709cd6: mov    rdi,rbp
    0x2709cd9: mov    rsi,r12
    0x2709cdc: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709ce1: mov    rdi,rbp
    0x2709ce4: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709ce9: mov    rdi,rbx
    0x2709cec: mov    rsi,rax
    0x2709cef: mov    edx,r15d
    0x2709cf2: call   1efd890 <GameCore::City::BuildQueue::GetBuildingsCost(int*, unsigned int) const@plt>
    0x2709cf7: mov    rdi,rbx
    0x2709cfa: call   1f6c6b0 <GameCore::City::BuildQueue::GetDistrictListSize() const@plt>
    0x2709cff: mov    r15d,eax
    0x2709d02: lea    rbp,[r14+0x78]
    0x2709d06: mov    r12d,r15d
    0x2709d09: mov    rdi,rbp
    0x2709d0c: mov    rsi,r12
    0x2709d0f: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709d14: mov    rdi,rbp
    0x2709d17: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709d1c: mov    rdi,rbx
    0x2709d1f: mov    rsi,rax
    0x2709d22: mov    edx,r15d
    0x2709d25: call   1e1d1c0 <GameCore::City::BuildQueue::GetDistrictsProgress(int*, unsigned int) const@plt>
    0x2709d2a: lea    rbp,[r14+0x150]
    0x2709d31: mov    rdi,rbp
    0x2709d34: mov    rsi,r12
    0x2709d37: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709d3c: mov    rdi,rbp
    0x2709d3f: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709d44: mov    rdi,rbx
    0x2709d47: mov    rsi,rax
    0x2709d4a: mov    edx,r15d
    0x2709d4d: call   1f38870 <GameCore::City::BuildQueue::GetDistrictsCost(int*, unsigned int) const@plt>
    0x2709d52: mov    rdi,rbx
    0x2709d55: call   1e673a0 <GameCore::City::BuildQueue::GetProjectListSize() const@plt>
    0x2709d5a: mov    r15d,eax
    0x2709d5d: lea    rbp,[r14+0x90]
    0x2709d64: mov    r12d,r15d
    0x2709d67: mov    rdi,rbp
    0x2709d6a: mov    rsi,r12
    0x2709d6d: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709d72: mov    rdi,rbp
    0x2709d75: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709d7a: mov    rdi,rbx
    0x2709d7d: mov    rsi,rax
    0x2709d80: mov    edx,r15d
    0x2709d83: call   1e2c120 <GameCore::City::BuildQueue::GetProjectsProgress(int*, unsigned int) const@plt>
    0x2709d88: lea    rbp,[r14+0x168]
    0x2709d8f: mov    rdi,rbp
    0x2709d92: mov    rsi,r12
    0x2709d95: call   1ed1a20 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2709d9a: mov    rdi,rbp
    0x2709d9d: call   1eebea0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::data()@plt>
    0x2709da2: mov    rdi,rbx
    0x2709da5: mov    rsi,rax
    0x2709da8: mov    edx,r15d
    0x2709dab: call   1eccb30 <GameCore::City::BuildQueue::GetProjectsCost(int*, unsigned int) const@plt>
    0x2709db0: mov    rdi,rbx
    0x2709db3: call   1e34ee0 <GameCore::City::BuildQueue::GetQueue() const@plt>
    0x2709db8: add    r14,0x180
    0x2709dbf: mov    rdi,r14
    0x2709dc2: mov    rsi,rax
    0x2709dc5: call   1e21270 <GameCore::City::BuildQueueType::operator=(GameCore::City::BuildQueueType const&)@plt>
    0x2709dca: add    rsp,0x10
    0x2709dce: pop    rbx
    0x2709dcf: pop    r12
    0x2709dd1: pop    r14
    0x2709dd3: pop    r15
    0x2709dd5: pop    rbp
    0x2709dd6: ret
    */
    throw "TODO: reconstruct 0x2709a90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::City::BuildQueue::Values
// XP2 pending 0x270b7a0
GameCore::Cache::City::BuildQueue::Values::Values() {
    /* XP2 assembly
    0x270b7a0: push   rbp
    0x270b7a1: push   r15
    0x270b7a3: push   r14
    0x270b7a5: push   r13
    0x270b7a7: push   r12
    0x270b7a9: push   rbx
    0x270b7aa: sub    rsp,0x58
    0x270b7ae: mov    r13,rdi
    0x270b7b1: lea    rdi,[r13+0x30]
    0x270b7b5: mov    QWORD PTR [rsp+0x50],rdi
    0x270b7ba: call   1ed74e0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b7bf: lea    r14,[r13+0x48]
    0x270b7c3: mov    rdi,r14
    0x270b7c6: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b7cb: lea    r12,[r13+0x60]
    0x270b7cf: mov    rdi,r12
    0x270b7d2: mov    QWORD PTR [rsp+0x48],r14
    0x270b7d7: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b7dc: lea    r15,[r13+0x78]
    0x270b7e0: mov    rdi,r15
    0x270b7e3: mov    QWORD PTR [rsp+0x40],r12
    0x270b7e8: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b7ed: lea    rbx,[r13+0x90]
    0x270b7f4: mov    rdi,rbx
    0x270b7f7: mov    QWORD PTR [rsp+0x38],r15
    0x270b7fc: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b801: lea    rbp,[r13+0xa8]
    0x270b808: mov    rdi,rbp
    0x270b80b: mov    QWORD PTR [rsp+0x30],rbx
    0x270b810: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b815: lea    rdi,[r13+0xc0]
    0x270b81c: mov    QWORD PTR [rsp+0x20],rdi
    0x270b821: mov    QWORD PTR [rsp+0x28],rbp
    0x270b826: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b82b: lea    rdi,[r13+0xd8]
    0x270b832: mov    QWORD PTR [rsp+0x18],rdi
    0x270b837: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b83c: lea    r14,[r13+0xf0]
    0x270b843: mov    rdi,r14
    0x270b846: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b84b: lea    rbp,[r13+0x108]
    0x270b852: mov    rdi,rbp
    0x270b855: mov    QWORD PTR [rsp+0x10],r14
    0x270b85a: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b85f: lea    rbx,[r13+0x120]
    0x270b866: mov    rdi,rbx
    0x270b869: mov    QWORD PTR [rsp+0x8],rbp
    0x270b86e: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b873: mov    QWORD PTR [rsp],rbx
    0x270b877: lea    r14,[r13+0x138]
    0x270b87e: mov    rdi,r14
    0x270b881: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b886: lea    r15,[r13+0x150]
    0x270b88d: mov    rdi,r15
    0x270b890: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b895: lea    r12,[r13+0x168]
    0x270b89c: mov    rdi,r12
    0x270b89f: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x270b8a4: add    r13,0x180
    0x270b8ab: mov    rdi,r13
    0x270b8ae: call   1e43600 <GameCore::City::BuildQueueType::BuildQueueType()@plt>
    0x270b8b3: add    rsp,0x58
    0x270b8b7: pop    rbx
    0x270b8b8: pop    r12
    0x270b8ba: pop    r13
    0x270b8bc: pop    r14
    0x270b8be: pop    r15
    0x270b8c0: pop    rbp
    0x270b8c1: ret
    0x270b8c2: mov    rbx,rax
    0x270b8c5: mov    rdi,r12
    0x270b8c8: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b8cd: jmp    270b8d2
    0x270b8cf: mov    rbx,rax
    0x270b8d2: mov    rdi,r15
    0x270b8d5: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b8da: jmp    270b8df
    0x270b8dc: mov    rbx,rax
    0x270b8df: mov    rdi,r14
    0x270b8e2: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b8e7: jmp    270b8ec
    0x270b8e9: mov    rbx,rax
    0x270b8ec: mov    rdi,QWORD PTR [rsp]
    0x270b8f0: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b8f5: jmp    270b8fa
    0x270b8f7: mov    rbx,rax
    0x270b8fa: mov    rdi,QWORD PTR [rsp+0x8]
    0x270b8ff: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b904: mov    rdi,QWORD PTR [rsp+0x10]
    0x270b909: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b90e: mov    rdi,QWORD PTR [rsp+0x18]
    0x270b913: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b918: mov    rdi,QWORD PTR [rsp+0x20]
    0x270b91d: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b922: mov    rdi,QWORD PTR [rsp+0x28]
    0x270b927: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b92c: mov    rdi,QWORD PTR [rsp+0x30]
    0x270b931: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b936: mov    rdi,QWORD PTR [rsp+0x38]
    0x270b93b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b940: mov    rdi,QWORD PTR [rsp+0x40]
    0x270b945: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b94a: mov    rdi,QWORD PTR [rsp+0x48]
    0x270b94f: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b954: mov    rdi,QWORD PTR [rsp+0x50]
    0x270b959: call   1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270b95e: mov    rdi,rbx
    0x270b961: call   1f76d40 <_Unwind_Resume@plt>
    0x270b966: mov    rbx,rax
    0x270b969: jmp    270b904
    0x270b96b: mov    rbx,rax
    0x270b96e: jmp    270b90e
    0x270b970: mov    rbx,rax
    0x270b973: jmp    270b918
    0x270b975: mov    rbx,rax
    0x270b978: jmp    270b922
    0x270b97a: mov    rbx,rax
    0x270b97d: jmp    270b92c
    0x270b97f: mov    rbx,rax
    0x270b982: jmp    270b936
    0x270b984: mov    rbx,rax
    0x270b987: jmp    270b940
    0x270b989: mov    rbx,rax
    0x270b98c: jmp    270b94a
    0x270b98e: mov    rbx,rax
    0x270b991: jmp    270b954
    */
    throw "TODO: reconstruct 0x270b7a0";
}
// XP2 pending 0x270b9a0
GameCore::Cache::City::BuildQueue::Values & GameCore::Cache::City::BuildQueue::Values::operator=(const GameCore::Cache::City::BuildQueue::Values &) {
    /* XP2 assembly
    0x270b9a0: push   r14
    0x270b9a2: push   rbx
    0x270b9a3: push   rax
    0x270b9a4: mov    rbx,rsi
    0x270b9a7: mov    r14,rdi
    0x270b9aa: movups xmm0,XMMWORD PTR [rbx]
    0x270b9ad: movups xmm1,XMMWORD PTR [rbx+0x10]
    0x270b9b1: movups xmm2,XMMWORD PTR [rbx+0x19]
    0x270b9b5: movups XMMWORD PTR [r14+0x19],xmm2
    0x270b9ba: movups XMMWORD PTR [r14+0x10],xmm1
    0x270b9bf: movups XMMWORD PTR [r14],xmm0
    0x270b9c3: lea    rdi,[r14+0x30]
    0x270b9c7: lea    rsi,[rbx+0x30]
    0x270b9cb: call   1e699a0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270b9d0: lea    rdi,[r14+0x48]
    0x270b9d4: lea    rsi,[rbx+0x48]
    0x270b9d8: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270b9dd: lea    rdi,[r14+0x60]
    0x270b9e1: lea    rsi,[rbx+0x60]
    0x270b9e5: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270b9ea: lea    rdi,[r14+0x78]
    0x270b9ee: lea    rsi,[rbx+0x78]
    0x270b9f2: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270b9f7: lea    rdi,[r14+0x90]
    0x270b9fe: lea    rsi,[rbx+0x90]
    0x270ba05: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270ba0a: lea    rdi,[r14+0xa8]
    0x270ba11: lea    rsi,[rbx+0xa8]
    0x270ba18: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270ba1d: lea    rdi,[r14+0xc0]
    0x270ba24: lea    rsi,[rbx+0xc0]
    0x270ba2b: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270ba30: lea    rdi,[r14+0xd8]
    0x270ba37: lea    rsi,[rbx+0xd8]
    0x270ba3e: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270ba43: lea    rdi,[r14+0xf0]
    0x270ba4a: lea    rsi,[rbx+0xf0]
    0x270ba51: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270ba56: lea    rdi,[r14+0x108]
    0x270ba5d: lea    rsi,[rbx+0x108]
    0x270ba64: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270ba69: lea    rdi,[r14+0x120]
    0x270ba70: lea    rsi,[rbx+0x120]
    0x270ba77: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270ba7c: lea    rdi,[r14+0x138]
    0x270ba83: lea    rsi,[rbx+0x138]
    0x270ba8a: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270ba8f: lea    rdi,[r14+0x150]
    0x270ba96: lea    rsi,[rbx+0x150]
    0x270ba9d: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270baa2: lea    rdi,[r14+0x168]
    0x270baa9: lea    rsi,[rbx+0x168]
    0x270bab0: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x270bab5: lea    rdi,[r14+0x180]
    0x270babc: add    rbx,0x180
    0x270bac3: mov    rsi,rbx
    0x270bac6: call   1e21270 <GameCore::City::BuildQueueType::operator=(GameCore::City::BuildQueueType const&)@plt>
    0x270bacb: mov    rax,r14
    0x270bace: add    rsp,0x8
    0x270bad2: pop    rbx
    0x270bad3: pop    r14
    0x270bad5: ret
    */
    throw "TODO: reconstruct 0x270b9a0";
}
// XP2 pending 0x270d4e0
GameCore::Cache::City::BuildQueue::Values::~Values() {
    /* XP2 assembly
    0x270d4e0: push   rbx
    0x270d4e1: mov    rbx,rdi
    0x270d4e4: lea    rdi,[rbx+0x180]
    0x270d4eb: call   1ec6680 <GameCore::Utilities::Queue<GameCore::City::BuildQueueNode, 8>::~Queue()@plt>
    0x270d4f0: lea    rdi,[rbx+0x168]
    0x270d4f7: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d4fc: lea    rdi,[rbx+0x150]
    0x270d503: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d508: lea    rdi,[rbx+0x138]
    0x270d50f: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d514: lea    rdi,[rbx+0x120]
    0x270d51b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d520: lea    rdi,[rbx+0x108]
    0x270d527: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d52c: lea    rdi,[rbx+0xf0]
    0x270d533: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d538: lea    rdi,[rbx+0xd8]
    0x270d53f: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d544: lea    rdi,[rbx+0xc0]
    0x270d54b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d550: lea    rdi,[rbx+0xa8]
    0x270d557: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d55c: lea    rdi,[rbx+0x90]
    0x270d563: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d568: lea    rdi,[rbx+0x78]
    0x270d56c: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d571: lea    rdi,[rbx+0x60]
    0x270d575: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d57a: lea    rdi,[rbx+0x48]
    0x270d57e: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x270d583: add    rbx,0x30
    0x270d587: mov    rdi,rbx
    0x270d58a: pop    rbx
    0x270d58b: jmp    1ec2be0 <Types::Vector<short, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x270d4e0";
}
#endif // XP2 scaffold
