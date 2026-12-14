
#if 0 // XP2 scaffold
// GameCore::Exports::GameClimateManager
// XP2 pending 0x2c86f00
GameCore::Exports::GameClimateManager::GameClimateManager(const GameCore::Game::Climate::Manager * pkInstance) {
    /* XP2 assembly
    0x2c86f00: push   r14
    0x2c86f02: push   rbx
    0x2c86f03: push   rax
    0x2c86f04: mov    r14,rsi
    0x2c86f07: mov    rbx,rdi
    0x2c86f0a: call   1eecc20 <GameCore::Interfaces::IGameClimateManager1::IGameClimateManager1()@plt>
    0x2c86f0f: mov    rax,QWORD PTR [rip+0xe951ca]        # 3b1c0e0 <vtable for GameCore::Exports::GameClimateManager+0x2ed40>
    0x2c86f16: add    rax,0x10
    0x2c86f1a: mov    QWORD PTR [rbx],rax
    0x2c86f1d: mov    QWORD PTR [rbx+0x8],r14
    0x2c86f21: mov    QWORD PTR [rbx+0x10],0x0
    0x2c86f29: add    rsp,0x8
    0x2c86f2d: pop    rbx
    0x2c86f2e: pop    r14
    0x2c86f30: ret
    */
    throw "TODO: reconstruct 0x2c86f00";
}
// XP2 pending 0x2c86f40
GameCore::Exports::GameClimateManager::GameClimateManager(const GameCore::Cache::Game::Climate::Manager * pkCacheInstance) {
    /* XP2 assembly
    0x2c86f40: push   r14
    0x2c86f42: push   rbx
    0x2c86f43: push   rax
    0x2c86f44: mov    r14,rsi
    0x2c86f47: mov    rbx,rdi
    0x2c86f4a: call   1eecc20 <GameCore::Interfaces::IGameClimateManager1::IGameClimateManager1()@plt>
    0x2c86f4f: mov    rax,QWORD PTR [rip+0xe9518a]        # 3b1c0e0 <vtable for GameCore::Exports::GameClimateManager+0x2ed40>
    0x2c86f56: add    rax,0x10
    0x2c86f5a: mov    QWORD PTR [rbx],rax
    0x2c86f5d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c86f65: mov    QWORD PTR [rbx+0x10],r14
    0x2c86f69: add    rsp,0x8
    0x2c86f6d: pop    rbx
    0x2c86f6e: pop    r14
    0x2c86f70: ret
    */
    throw "TODO: reconstruct 0x2c86f40";
}
// XP2 pending 0x2c86f80
GameCore::Exports::GameClimateManager::~GameClimateManager() {
    /* XP2 assembly
    0x2c86f80: ret
    */
    throw "TODO: reconstruct 0x2c86f80";
}
// XP2 pending 0x2c86f90
void * GameCore::Exports::GameClimateManager::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c86f90: push   r15
    0x2c86f92: push   r14
    0x2c86f94: push   rbx
    0x2c86f95: mov    r15,rdx
    0x2c86f98: mov    rbx,rsi
    0x2c86f9b: mov    r14,rdi
    0x2c86f9e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c86fa3: mov    rcx,rdx
    0x2c86fa6: mov    rdi,rbx
    0x2c86fa9: mov    rsi,r15
    0x2c86fac: mov    rdx,rax
    0x2c86faf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c86fb4: test   al,al
    0x2c86fb6: jne    2c86fd2
    0x2c86fb8: call   1e03680 <GameCore::Interfaces::IGameClimateManager1::GetInterfaceId()@plt>
    0x2c86fbd: mov    rcx,rdx
    0x2c86fc0: mov    rdi,rbx
    0x2c86fc3: mov    rsi,r15
    0x2c86fc6: mov    rdx,rax
    0x2c86fc9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c86fce: test   al,al
    0x2c86fd0: je     2c86fdc
    0x2c86fd2: mov    rdi,r14
    0x2c86fd5: call   1e1e890 <GameCore::Exports::GameClimateManager::IncrementReference()@plt>
    0x2c86fda: jmp    2c86fdf
    0x2c86fdc: xor    r14d,r14d
    0x2c86fdf: mov    rax,r14
    0x2c86fe2: pop    rbx
    0x2c86fe3: pop    r14
    0x2c86fe5: pop    r15
    0x2c86fe7: ret
    */
    throw "TODO: reconstruct 0x2c86f90";
}
// XP2 pending 0x2c87000
int GameCore::Exports::GameClimateManager::GetClimateChangeForLastSeaLevelEvent() const {
    /* XP2 assembly
    0x2c87000: push   rax
    0x2c87001: mov    rax,rdi
    0x2c87004: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87008: test   rdi,rdi
    0x2c8700b: je     2c87014
    0x2c8700d: call   1fb7d40 <GameCore::Game::Climate::Manager::GetSeaLevelModel() const@plt>
    0x2c87012: jmp    2c87022
    0x2c87014: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87018: test   rdi,rdi
    0x2c8701b: je     2c8702b
    0x2c8701d: call   1e32190 <GameCore::Cache::Game::Climate::Manager::GetSeaLevelModel() const@plt>
    0x2c87022: mov    rdi,rax
    0x2c87025: pop    rax
    0x2c87026: jmp    1f6bcd0 <GameCore::Game::Climate::SeaLevelModel::GetClimateChangeForLastSeaLevelEvent() const@plt>
    0x2c8702b: xor    eax,eax
    0x2c8702d: pop    rcx
    0x2c8702e: ret
    */
    throw "TODO: reconstruct 0x2c87000";
}
// XP2 pending 0x2c87030
int GameCore::Exports::GameClimateManager::GetSeverityForLastSeaLevelEvent() const {
    /* XP2 assembly
    0x2c87030: push   rax
    0x2c87031: mov    rax,rdi
    0x2c87034: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87038: test   rdi,rdi
    0x2c8703b: je     2c87044
    0x2c8703d: call   1fb7d40 <GameCore::Game::Climate::Manager::GetSeaLevelModel() const@plt>
    0x2c87042: jmp    2c87052
    0x2c87044: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87048: test   rdi,rdi
    0x2c8704b: je     2c8705b
    0x2c8704d: call   1e32190 <GameCore::Cache::Game::Climate::Manager::GetSeaLevelModel() const@plt>
    0x2c87052: mov    rdi,rax
    0x2c87055: pop    rax
    0x2c87056: jmp    1f25e50 <GameCore::Game::Climate::SeaLevelModel::GetSeverityForLastSeaLevelEvent() const@plt>
    0x2c8705b: xor    eax,eax
    0x2c8705d: pop    rcx
    0x2c8705e: ret
    */
    throw "TODO: reconstruct 0x2c87030";
}
// XP2 pending 0x2c87060
int GameCore::Exports::GameClimateManager::GetTilesFlooded() const {
    /* XP2 assembly
    0x2c87060: push   rax
    0x2c87061: mov    rax,rdi
    0x2c87064: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87068: test   rdi,rdi
    0x2c8706b: je     2c87074
    0x2c8706d: call   1fb7d40 <GameCore::Game::Climate::Manager::GetSeaLevelModel() const@plt>
    0x2c87072: jmp    2c87082
    0x2c87074: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87078: test   rdi,rdi
    0x2c8707b: je     2c8708b
    0x2c8707d: call   1e32190 <GameCore::Cache::Game::Climate::Manager::GetSeaLevelModel() const@plt>
    0x2c87082: mov    rdi,rax
    0x2c87085: pop    rax
    0x2c87086: jmp    1f9f4f0 <GameCore::Game::Climate::SeaLevelModel::GetTilesFlooded() const@plt>
    0x2c8708b: xor    eax,eax
    0x2c8708d: pop    rcx
    0x2c8708e: ret
    */
    throw "TODO: reconstruct 0x2c87060";
}
// XP2 pending 0x2c87090
int GameCore::Exports::GameClimateManager::GetTilesSubmerged() const {
    /* XP2 assembly
    0x2c87090: push   rax
    0x2c87091: mov    rax,rdi
    0x2c87094: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87098: test   rdi,rdi
    0x2c8709b: je     2c870a4
    0x2c8709d: call   1fb7d40 <GameCore::Game::Climate::Manager::GetSeaLevelModel() const@plt>
    0x2c870a2: jmp    2c870b2
    0x2c870a4: mov    rdi,QWORD PTR [rax+0x10]
    0x2c870a8: test   rdi,rdi
    0x2c870ab: je     2c870bb
    0x2c870ad: call   1e32190 <GameCore::Cache::Game::Climate::Manager::GetSeaLevelModel() const@plt>
    0x2c870b2: mov    rdi,rax
    0x2c870b5: pop    rax
    0x2c870b6: jmp    1f72730 <GameCore::Game::Climate::SeaLevelModel::GetTilesSubmerged() const@plt>
    0x2c870bb: xor    eax,eax
    0x2c870bd: pop    rcx
    0x2c870be: ret
    */
    throw "TODO: reconstruct 0x2c87090";
}
// XP2 pending 0x2c870c0
float GameCore::Exports::GameClimateManager::GetTemperatureChange() const {
    /* XP2 assembly
    0x2c870c0: push   rax
    0x2c870c1: mov    rax,rdi
    0x2c870c4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c870c8: test   rdi,rdi
    0x2c870cb: je     2c870d4
    0x2c870cd: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c870d2: jmp    2c870e2
    0x2c870d4: mov    rdi,QWORD PTR [rax+0x10]
    0x2c870d8: test   rdi,rdi
    0x2c870db: je     2c870eb
    0x2c870dd: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c870e2: mov    rdi,rax
    0x2c870e5: pop    rax
    0x2c870e6: jmp    1e24c80 <GameCore::Game::Climate::AtmosphereModel::GetTemperatureChange() const@plt>
    0x2c870eb: xorps  xmm0,xmm0
    0x2c870ee: pop    rax
    0x2c870ef: ret
    */
    throw "TODO: reconstruct 0x2c870c0";
}
// XP2 pending 0x2c870f0
GameCore::FixedPoint GameCore::Exports::GameClimateManager::GetCurrentAverageTemperature() const {
    /* XP2 assembly
    0x2c870f0: push   rbx
    0x2c870f1: mov    rbx,rdi
    0x2c870f4: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c870f8: test   rdi,rdi
    0x2c870fb: je     2c87104
    0x2c870fd: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87102: jmp    2c87112
    0x2c87104: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c87108: test   rdi,rdi
    0x2c8710b: je     2c87122
    0x2c8710d: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87112: mov    rdi,rbx
    0x2c87115: mov    rsi,rax
    0x2c87118: call   1e594c0 <GameCore::Game::Climate::AtmosphereModel::GetCurrentAverageTemperature() const@plt>
    0x2c8711d: mov    rax,rbx
    0x2c87120: pop    rbx
    0x2c87121: ret
    0x2c87122: xor    esi,esi
    0x2c87124: mov    rdi,rbx
    0x2c87127: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2c8712c: jmp    2c8711d
    */
    throw "TODO: reconstruct 0x2c870f0";
}
// XP2 pending 0x2c87130
int GameCore::Exports::GameClimateManager::GetTotalCO2Footprint() const {
    /* XP2 assembly
    0x2c87130: push   rax
    0x2c87131: mov    rax,rdi
    0x2c87134: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87138: test   rdi,rdi
    0x2c8713b: je     2c87144
    0x2c8713d: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87142: jmp    2c87152
    0x2c87144: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87148: test   rdi,rdi
    0x2c8714b: je     2c8715b
    0x2c8714d: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87152: mov    rdi,rax
    0x2c87155: pop    rax
    0x2c87156: jmp    1ead3d0 <GameCore::Game::Climate::AtmosphereModel::GetTotalCO2Footprint() const@plt>
    0x2c8715b: xor    eax,eax
    0x2c8715d: pop    rcx
    0x2c8715e: ret
    */
    throw "TODO: reconstruct 0x2c87130";
}
// XP2 pending 0x2c87160
int GameCore::Exports::GameClimateManager::GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const {
    /* XP2 assembly
    0x2c87160: push   rbp
    0x2c87161: push   rbx
    0x2c87162: push   rax
    0x2c87163: mov    ebp,edx
    0x2c87165: mov    ebx,esi
    0x2c87167: mov    rax,rdi
    0x2c8716a: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8716e: test   rdi,rdi
    0x2c87171: je     2c8717a
    0x2c87173: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87178: jmp    2c87188
    0x2c8717a: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8717e: test   rdi,rdi
    0x2c87181: je     2c8719c
    0x2c87183: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87188: mov    rdi,rax
    0x2c8718b: movzx  edx,bpl
    0x2c8718f: mov    esi,ebx
    0x2c87191: add    rsp,0x8
    0x2c87195: pop    rbx
    0x2c87196: pop    rbp
    0x2c87197: jmp    1e734f0 <GameCore::Game::Climate::AtmosphereModel::GetPlayerCO2Footprint(GameCore::PlayerTypes, bool) const@plt>
    0x2c8719c: xor    eax,eax
    0x2c8719e: add    rsp,0x8
    0x2c871a2: pop    rbx
    0x2c871a3: pop    rbp
    0x2c871a4: ret
    */
    throw "TODO: reconstruct 0x2c87160";
}
// XP2 pending 0x2c871b0
int GameCore::Exports::GameClimateManager::GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c871b0: push   rbx
    0x2c871b1: mov    ebx,esi
    0x2c871b3: mov    rax,rdi
    0x2c871b6: mov    rdi,QWORD PTR [rax+0x8]
    0x2c871ba: test   rdi,rdi
    0x2c871bd: je     2c871c6
    0x2c871bf: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c871c4: jmp    2c871d4
    0x2c871c6: mov    rdi,QWORD PTR [rax+0x10]
    0x2c871ca: test   rdi,rdi
    0x2c871cd: je     2c871df
    0x2c871cf: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c871d4: mov    rdi,rax
    0x2c871d7: mov    esi,ebx
    0x2c871d9: pop    rbx
    0x2c871da: jmp    1f1e8e0 <GameCore::Game::Climate::AtmosphereModel::GetPlayerThisTurnCO2(GameCore::PlayerTypes) const@plt>
    0x2c871df: xor    eax,eax
    0x2c871e1: pop    rbx
    0x2c871e2: ret
    */
    throw "TODO: reconstruct 0x2c871b0";
}
// XP2 pending 0x2c871f0
int GameCore::Exports::GameClimateManager::GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c871f0: push   rbx
    0x2c871f1: mov    ebx,esi
    0x2c871f3: mov    rax,rdi
    0x2c871f6: mov    rdi,QWORD PTR [rax+0x8]
    0x2c871fa: test   rdi,rdi
    0x2c871fd: je     2c87206
    0x2c871ff: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87204: jmp    2c87214
    0x2c87206: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8720a: test   rdi,rdi
    0x2c8720d: je     2c8721f
    0x2c8720f: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87214: mov    rdi,rax
    0x2c87217: mov    esi,ebx
    0x2c87219: pop    rbx
    0x2c8721a: jmp    1f53cf0 <GameCore::Game::Climate::AtmosphereModel::GetPlayerLastTurnCO2(GameCore::PlayerTypes) const@plt>
    0x2c8721f: xor    eax,eax
    0x2c87221: pop    rbx
    0x2c87222: ret
    */
    throw "TODO: reconstruct 0x2c871f0";
}
// XP2 pending 0x2c87230
int GameCore::Exports::GameClimateManager::GetTotalForestedTiles() const {
    /* XP2 assembly
    0x2c87230: push   rax
    0x2c87231: mov    rax,rdi
    0x2c87234: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87238: test   rdi,rdi
    0x2c8723b: je     2c87244
    0x2c8723d: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87242: jmp    2c87252
    0x2c87244: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87248: test   rdi,rdi
    0x2c8724b: je     2c8725b
    0x2c8724d: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87252: mov    rdi,rax
    0x2c87255: pop    rax
    0x2c87256: jmp    1f57eb0 <GameCore::Game::Climate::AtmosphereModel::GetTotalForestedTiles() const@plt>
    0x2c8725b: xor    eax,eax
    0x2c8725d: pop    rcx
    0x2c8725e: ret
    */
    throw "TODO: reconstruct 0x2c87230";
}
// XP2 pending 0x2c87260
int GameCore::Exports::GameClimateManager::GetTurnFirstResourceConsumed() const {
    /* XP2 assembly
    0x2c87260: push   rax
    0x2c87261: mov    rax,rdi
    0x2c87264: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87268: test   rdi,rdi
    0x2c8726b: je     2c87274
    0x2c8726d: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87272: jmp    2c87282
    0x2c87274: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87278: test   rdi,rdi
    0x2c8727b: je     2c8728b
    0x2c8727d: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87282: mov    rdi,rax
    0x2c87285: pop    rax
    0x2c87286: jmp    1eb2160 <GameCore::Game::Climate::AtmosphereModel::GetTurnFirstResourceConsumed() const@plt>
    0x2c8728b: xor    eax,eax
    0x2c8728d: pop    rcx
    0x2c8728e: ret
    */
    throw "TODO: reconstruct 0x2c87260";
}
// XP2 pending 0x2c87290
int GameCore::Exports::GameClimateManager::GetCumulativeDeforestationPoints() const {
    /* XP2 assembly
    0x2c87290: push   rax
    0x2c87291: mov    rax,rdi
    0x2c87294: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87298: test   rdi,rdi
    0x2c8729b: je     2c872a4
    0x2c8729d: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c872a2: jmp    2c872b2
    0x2c872a4: mov    rdi,QWORD PTR [rax+0x10]
    0x2c872a8: test   rdi,rdi
    0x2c872ab: je     2c872bb
    0x2c872ad: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c872b2: mov    rdi,rax
    0x2c872b5: pop    rax
    0x2c872b6: jmp    1e30b40 <GameCore::Game::Climate::AtmosphereModel::GetCumulativeDeforestationPoints() const@plt>
    0x2c872bb: xor    eax,eax
    0x2c872bd: pop    rcx
    0x2c872be: ret
    */
    throw "TODO: reconstruct 0x2c87290";
}
// XP2 pending 0x2c872c0
int GameCore::Exports::GameClimateManager::GetCO2FootprintModifier() const {
    /* XP2 assembly
    0x2c872c0: push   rax
    0x2c872c1: mov    rax,rdi
    0x2c872c4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c872c8: test   rdi,rdi
    0x2c872cb: je     2c872d4
    0x2c872cd: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c872d2: jmp    2c872e2
    0x2c872d4: mov    rdi,QWORD PTR [rax+0x10]
    0x2c872d8: test   rdi,rdi
    0x2c872db: je     2c872eb
    0x2c872dd: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c872e2: mov    rdi,rax
    0x2c872e5: pop    rax
    0x2c872e6: jmp    1f1dc00 <GameCore::Game::Climate::AtmosphereModel::GetCO2FootprintModifier() const@plt>
    0x2c872eb: xor    eax,eax
    0x2c872ed: pop    rcx
    0x2c872ee: ret
    */
    throw "TODO: reconstruct 0x2c872c0";
}
// XP2 pending 0x2c872f0
GameCore::DeforestationTypes GameCore::Exports::GameClimateManager::GetDeforestationType() const {
    /* XP2 assembly
    0x2c872f0: push   rax
    0x2c872f1: mov    rax,rdi
    0x2c872f4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c872f8: test   rdi,rdi
    0x2c872fb: je     2c87304
    0x2c872fd: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87302: jmp    2c87312
    0x2c87304: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87308: test   rdi,rdi
    0x2c8730b: je     2c8731b
    0x2c8730d: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87312: mov    rdi,rax
    0x2c87315: pop    rax
    0x2c87316: jmp    1e60900 <GameCore::Game::Climate::AtmosphereModel::GetDeforestationType() const@plt>
    0x2c8731b: mov    eax,0xffffffff
    0x2c87320: pop    rcx
    0x2c87321: ret
    */
    throw "TODO: reconstruct 0x2c872f0";
}
// XP2 pending 0x2c87330
int GameCore::Exports::GameClimateManager::GetNextIceLossTurns() const {
    /* XP2 assembly
    0x2c87330: push   rax
    0x2c87331: mov    rax,rdi
    0x2c87334: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87338: test   rdi,rdi
    0x2c8733b: je     2c87344
    0x2c8733d: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87342: jmp    2c87352
    0x2c87344: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87348: test   rdi,rdi
    0x2c8734b: je     2c8735b
    0x2c8734d: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87352: mov    rdi,rax
    0x2c87355: pop    rax
    0x2c87356: jmp    1f4a9e0 <GameCore::Game::Climate::AtmosphereModel::GetNextIceLossTurns() const@plt>
    0x2c8735b: mov    eax,0xffffffff
    0x2c87360: pop    rcx
    0x2c87361: ret
    */
    throw "TODO: reconstruct 0x2c87330";
}
// XP2 pending 0x2c87370
int GameCore::Exports::GameClimateManager::GetNextSeaLevelRiseTurns() const {
    /* XP2 assembly
    0x2c87370: push   rax
    0x2c87371: mov    rax,rdi
    0x2c87374: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87378: test   rdi,rdi
    0x2c8737b: je     2c87384
    0x2c8737d: call   1e72bf0 <GameCore::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87382: jmp    2c87392
    0x2c87384: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87388: test   rdi,rdi
    0x2c8738b: je     2c8739b
    0x2c8738d: call   1f9caa0 <GameCore::Cache::Game::Climate::Manager::GetAtmosphereModel() const@plt>
    0x2c87392: mov    rdi,rax
    0x2c87395: pop    rax
    0x2c87396: jmp    1f6e3f0 <GameCore::Game::Climate::AtmosphereModel::GetNextSeaLevelRiseTurns() const@plt>
    0x2c8739b: mov    eax,0xffffffff
    0x2c873a0: pop    rcx
    0x2c873a1: ret
    */
    throw "TODO: reconstruct 0x2c87370";
}
// XP2 pending 0x2c873b0
int GameCore::Exports::GameClimateManager::GetPlayerResourceConsumption(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    /* XP2 assembly
    0x2c873b0: push   rbp
    0x2c873b1: push   r14
    0x2c873b3: push   rbx
    0x2c873b4: mov    ebx,ecx
    0x2c873b6: mov    r14d,edx
    0x2c873b9: mov    ebp,esi
    0x2c873bb: mov    rax,rdi
    0x2c873be: mov    rdi,QWORD PTR [rax+0x8]
    0x2c873c2: test   rdi,rdi
    0x2c873c5: je     2c873ce
    0x2c873c7: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2c873cc: jmp    2c873dc
    0x2c873ce: mov    rdi,QWORD PTR [rax+0x10]
    0x2c873d2: test   rdi,rdi
    0x2c873d5: je     2c873f0
    0x2c873d7: call   1faf0c0 <GameCore::Cache::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2c873dc: mov    rdi,rax
    0x2c873df: movzx  ecx,bl
    0x2c873e2: mov    esi,ebp
    0x2c873e4: mov    edx,r14d
    0x2c873e7: pop    rbx
    0x2c873e8: pop    r14
    0x2c873ea: pop    rbp
    0x2c873eb: jmp    1ecc190 <GameCore::Game::Climate::ResourceModel::GetPlayerResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    0x2c873f0: xor    eax,eax
    0x2c873f2: pop    rbx
    0x2c873f3: pop    r14
    0x2c873f5: pop    rbp
    0x2c873f6: ret
    */
    throw "TODO: reconstruct 0x2c873b0";
}
// XP2 pending 0x2c87400
int GameCore::Exports::GameClimateManager::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, bool bLastTurn) const {
    /* XP2 assembly
    0x2c87400: push   rbp
    0x2c87401: push   r14
    0x2c87403: push   rbx
    0x2c87404: mov    ebx,ecx
    0x2c87406: mov    r14d,edx
    0x2c87409: mov    ebp,esi
    0x2c8740b: mov    rax,rdi
    0x2c8740e: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87412: test   rdi,rdi
    0x2c87415: je     2c8741e
    0x2c87417: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2c8741c: jmp    2c8742c
    0x2c8741e: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87422: test   rdi,rdi
    0x2c87425: je     2c87440
    0x2c87427: call   1faf0c0 <GameCore::Cache::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2c8742c: mov    rdi,rax
    0x2c8742f: movzx  ecx,bl
    0x2c87432: mov    esi,ebp
    0x2c87434: mov    edx,r14d
    0x2c87437: pop    rbx
    0x2c87438: pop    r14
    0x2c8743a: pop    rbp
    0x2c8743b: jmp    1f700b0 <GameCore::Game::Climate::ResourceModel::GetPlayerResourceCO2Footprint(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const@plt>
    0x2c87440: xor    eax,eax
    0x2c87442: pop    rbx
    0x2c87443: pop    r14
    0x2c87445: pop    rbp
    0x2c87446: ret
    */
    throw "TODO: reconstruct 0x2c87400";
}
// XP2 pending 0x2c87450
int GameCore::Exports::GameClimateManager::GetPlayerCarbonSequestered(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c87450: push   rbx
    0x2c87451: mov    ebx,esi
    0x2c87453: mov    rax,rdi
    0x2c87456: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8745a: test   rdi,rdi
    0x2c8745d: je     2c87466
    0x2c8745f: call   1e8aba0 <GameCore::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2c87464: jmp    2c87474
    0x2c87466: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8746a: test   rdi,rdi
    0x2c8746d: je     2c8747f
    0x2c8746f: call   1faf0c0 <GameCore::Cache::Game::Climate::Manager::GetResourceModel() const@plt>
    0x2c87474: mov    rdi,rax
    0x2c87477: mov    esi,ebx
    0x2c87479: pop    rbx
    0x2c8747a: jmp    1e8d810 <GameCore::Game::Climate::ResourceModel::GetPlayerCarbonSequestered(GameCore::PlayerTypes) const@plt>
    0x2c8747f: xor    eax,eax
    0x2c87481: pop    rbx
    0x2c87482: ret
    */
    throw "TODO: reconstruct 0x2c87450";
}
// XP2 pending 0x2c87490
int GameCore::Exports::GameClimateManager::GetNumStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87490: push   rbp
    0x2c87491: push   rbx
    0x2c87492: push   rax
    0x2c87493: mov    ebx,edx
    0x2c87495: mov    ebp,esi
    0x2c87497: mov    rax,rdi
    0x2c8749a: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8749e: test   rdi,rdi
    0x2c874a1: je     2c874aa
    0x2c874a3: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c874a8: jmp    2c874b8
    0x2c874aa: mov    rdi,QWORD PTR [rax+0x10]
    0x2c874ae: test   rdi,rdi
    0x2c874b1: je     2c874ca
    0x2c874b3: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c874b8: mov    rdi,rax
    0x2c874bb: mov    esi,ebp
    0x2c874bd: mov    edx,ebx
    0x2c874bf: add    rsp,0x8
    0x2c874c3: pop    rbx
    0x2c874c4: pop    rbp
    0x2c874c5: jmp    1fa8bf0 <GameCore::Game::Climate::StormModel::GetNumStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    0x2c874ca: xor    eax,eax
    0x2c874cc: add    rsp,0x8
    0x2c874d0: pop    rbx
    0x2c874d1: pop    rbp
    0x2c874d2: ret
    */
    throw "TODO: reconstruct 0x2c87490";
}
// XP2 pending 0x2c874e0
int GameCore::Exports::GameClimateManager::GetNumStorms() const {
    /* XP2 assembly
    0x2c874e0: push   rax
    0x2c874e1: mov    rax,rdi
    0x2c874e4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c874e8: test   rdi,rdi
    0x2c874eb: je     2c874f4
    0x2c874ed: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c874f2: jmp    2c87502
    0x2c874f4: mov    rdi,QWORD PTR [rax+0x10]
    0x2c874f8: test   rdi,rdi
    0x2c874fb: je     2c8750b
    0x2c874fd: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87502: mov    rdi,rax
    0x2c87505: pop    rax
    0x2c87506: jmp    1f0f240 <GameCore::Game::Climate::StormModel::GetNumStorms() const@plt>
    0x2c8750b: xor    eax,eax
    0x2c8750d: pop    rcx
    0x2c8750e: ret
    */
    throw "TODO: reconstruct 0x2c874e0";
}
// XP2 pending 0x2c87510
int GameCore::Exports::GameClimateManager::GetNumActiveStorms(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87510: push   rbp
    0x2c87511: push   rbx
    0x2c87512: push   rax
    0x2c87513: mov    ebx,edx
    0x2c87515: mov    ebp,esi
    0x2c87517: mov    rax,rdi
    0x2c8751a: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8751e: test   rdi,rdi
    0x2c87521: je     2c8752a
    0x2c87523: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87528: jmp    2c87538
    0x2c8752a: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8752e: test   rdi,rdi
    0x2c87531: je     2c8754a
    0x2c87533: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87538: mov    rdi,rax
    0x2c8753b: mov    esi,ebp
    0x2c8753d: mov    edx,ebx
    0x2c8753f: add    rsp,0x8
    0x2c87543: pop    rbx
    0x2c87544: pop    rbp
    0x2c87545: jmp    1ecce70 <GameCore::Game::Climate::StormModel::GetNumActiveStorms(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    0x2c8754a: xor    eax,eax
    0x2c8754c: add    rsp,0x8
    0x2c87550: pop    rbx
    0x2c87551: pop    rbp
    0x2c87552: ret
    */
    throw "TODO: reconstruct 0x2c87510";
}
// XP2 pending 0x2c87560
int GameCore::Exports::GameClimateManager::GetNumActiveStorms() const {
    /* XP2 assembly
    0x2c87560: push   rax
    0x2c87561: mov    rax,rdi
    0x2c87564: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87568: test   rdi,rdi
    0x2c8756b: je     2c87574
    0x2c8756d: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87572: jmp    2c87582
    0x2c87574: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87578: test   rdi,rdi
    0x2c8757b: je     2c8758b
    0x2c8757d: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87582: mov    rdi,rax
    0x2c87585: pop    rax
    0x2c87586: jmp    1fb6c60 <GameCore::Game::Climate::StormModel::GetNumActiveStorms() const@plt>
    0x2c8758b: xor    eax,eax
    0x2c8758d: pop    rcx
    0x2c8758e: ret
    */
    throw "TODO: reconstruct 0x2c87560";
}
// XP2 pending 0x2c87590
GameCore::RandomEventTypes GameCore::Exports::GameClimateManager::GetActiveStormTypeAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2c87590: push   rbx
    0x2c87591: mov    ebx,esi
    0x2c87593: mov    rax,rdi
    0x2c87596: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8759a: test   rdi,rdi
    0x2c8759d: je     2c875a6
    0x2c8759f: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c875a4: jmp    2c875b4
    0x2c875a6: mov    rdi,QWORD PTR [rax+0x10]
    0x2c875aa: test   rdi,rdi
    0x2c875ad: je     2c875bf
    0x2c875af: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c875b4: mov    rdi,rax
    0x2c875b7: mov    esi,ebx
    0x2c875b9: pop    rbx
    0x2c875ba: jmp    1ee8e80 <GameCore::Game::Climate::StormModel::GetActiveStormTypeAtPlot(int) const@plt>
    0x2c875bf: mov    eax,0xffffffff
    0x2c875c4: pop    rbx
    0x2c875c5: ret
    */
    throw "TODO: reconstruct 0x2c87590";
}
// XP2 pending 0x2c875d0
GameCore::StormID GameCore::Exports::GameClimateManager::GetActiveStormAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2c875d0: push   rbp
    0x2c875d1: push   rbx
    0x2c875d2: push   rax
    0x2c875d3: mov    ebp,edx
    0x2c875d5: mov    rbx,rdi
    0x2c875d8: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c875dc: test   rdi,rdi
    0x2c875df: je     2c875e8
    0x2c875e1: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c875e6: jmp    2c875f6
    0x2c875e8: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c875ec: test   rdi,rdi
    0x2c875ef: je     2c8760d
    0x2c875f1: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c875f6: mov    rdi,rbx
    0x2c875f9: mov    rsi,rax
    0x2c875fc: mov    edx,ebp
    0x2c875fe: call   1f16fa0 <GameCore::Game::Climate::StormModel::GetActiveStormIDAtPlot(int) const@plt>
    0x2c87603: mov    rax,rbx
    0x2c87606: add    rsp,0x8
    0x2c8760a: pop    rbx
    0x2c8760b: pop    rbp
    0x2c8760c: ret
    0x2c8760d: mov    rdi,rbx
    0x2c87610: call   1f4ee60 <GameCore::StormID::StormID()@plt>
    0x2c87615: jmp    2c87603
    */
    throw "TODO: reconstruct 0x2c875d0";
}
// XP2 pending 0x2c87620
bool GameCore::Exports::GameClimateManager::HaveActiveStorm() const {
    /* XP2 assembly
    0x2c87620: push   rax
    0x2c87621: mov    rax,rdi
    0x2c87624: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87628: test   rdi,rdi
    0x2c8762b: je     2c87634
    0x2c8762d: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87632: jmp    2c87642
    0x2c87634: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87638: test   rdi,rdi
    0x2c8763b: je     2c8764b
    0x2c8763d: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87642: mov    rdi,rax
    0x2c87645: pop    rax
    0x2c87646: jmp    1eef840 <GameCore::Game::Climate::StormModel::HaveActiveStorm() const@plt>
    0x2c8764b: xor    eax,eax
    0x2c8764d: pop    rcx
    0x2c8764e: ret
    */
    throw "TODO: reconstruct 0x2c87620";
}
// XP2 pending 0x2c87650
GameCore::StormID GameCore::Exports::GameClimateManager::GetFirstActiveStorm() const {
    /* XP2 assembly
    0x2c87650: push   rbx
    0x2c87651: mov    rbx,rdi
    0x2c87654: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c87658: test   rdi,rdi
    0x2c8765b: je     2c87664
    0x2c8765d: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87662: jmp    2c87672
    0x2c87664: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c87668: test   rdi,rdi
    0x2c8766b: je     2c87682
    0x2c8766d: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87672: mov    rdi,rbx
    0x2c87675: mov    rsi,rax
    0x2c87678: call   1fa8c10 <GameCore::Game::Climate::StormModel::GetFirstActiveStorm() const@plt>
    0x2c8767d: mov    rax,rbx
    0x2c87680: pop    rbx
    0x2c87681: ret
    0x2c87682: xor    esi,esi
    0x2c87684: mov    rdi,rbx
    0x2c87687: call   1f85790 <GameCore::StormID::StormID(unsigned int)@plt>
    0x2c8768c: jmp    2c8767d
    */
    throw "TODO: reconstruct 0x2c87650";
}
// XP2 pending 0x2c87690
GameCore::StormID GameCore::Exports::GameClimateManager::GetNextActiveStorm(const GameCore::StormID kID) const {
    /* XP2 assembly
    0x2c87690: push   r15
    0x2c87692: push   r14
    0x2c87694: push   r12
    0x2c87696: push   rbx
    0x2c87697: sub    rsp,0x18
    0x2c8769b: mov    r14,rdx
    0x2c8769e: mov    rbx,rdi
    0x2c876a1: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c876a5: test   rdi,rdi
    0x2c876a8: je     2c876b9
    0x2c876aa: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c876af: mov    r15,rax
    0x2c876b2: lea    r12,[rsp+0x10]
    0x2c876b7: jmp    2c876cf
    0x2c876b9: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c876bd: test   rdi,rdi
    0x2c876c0: je     2c876f7
    0x2c876c2: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c876c7: mov    r15,rax
    0x2c876ca: lea    r12,[rsp+0x8]
    0x2c876cf: mov    rdi,r12
    0x2c876d2: mov    rsi,r14
    0x2c876d5: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2c876da: mov    rdi,rbx
    0x2c876dd: mov    rsi,r15
    0x2c876e0: mov    rdx,r12
    0x2c876e3: call   1efe130 <GameCore::Game::Climate::StormModel::GetNextActiveStorm(GameCore::StormID) const@plt>
    0x2c876e8: mov    rax,rbx
    0x2c876eb: add    rsp,0x18
    0x2c876ef: pop    rbx
    0x2c876f0: pop    r12
    0x2c876f2: pop    r14
    0x2c876f4: pop    r15
    0x2c876f6: ret
    0x2c876f7: mov    rdi,rbx
    0x2c876fa: call   1f4ee60 <GameCore::StormID::StormID()@plt>
    0x2c876ff: jmp    2c876e8
    */
    throw "TODO: reconstruct 0x2c87690";
}
// XP2 pending 0x2c87710
uint GameCore::Exports::GameClimateManager::GetStormPlots(const GameCore::StormID kStorm, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector & kPlots) const {
    /* XP2 assembly
    0x2c87710: push   r15
    0x2c87712: push   r14
    0x2c87714: push   r12
    0x2c87716: push   rbx
    0x2c87717: sub    rsp,0x18
    0x2c8771b: mov    r14,rdx
    0x2c8771e: mov    r15,rsi
    0x2c87721: mov    rax,rdi
    0x2c87724: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87728: test   rdi,rdi
    0x2c8772b: je     2c8773c
    0x2c8772d: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87732: mov    rbx,rax
    0x2c87735: lea    r12,[rsp+0x10]
    0x2c8773a: jmp    2c87752
    0x2c8773c: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87740: test   rdi,rdi
    0x2c87743: je     2c87777
    0x2c87745: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c8774a: mov    rbx,rax
    0x2c8774d: lea    r12,[rsp+0x8]
    0x2c87752: mov    rdi,r12
    0x2c87755: mov    rsi,r15
    0x2c87758: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2c8775d: mov    rdi,rbx
    0x2c87760: mov    rsi,r12
    0x2c87763: mov    rdx,r14
    0x2c87766: call   1f8d640 <GameCore::Game::Climate::StormModel::GetStormPlots(GameCore::StormID, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2c8776b: add    rsp,0x18
    0x2c8776f: pop    rbx
    0x2c87770: pop    r12
    0x2c87772: pop    r14
    0x2c87774: pop    r15
    0x2c87776: ret
    0x2c87777: xor    eax,eax
    0x2c87779: jmp    2c8776b
    */
    throw "TODO: reconstruct 0x2c87710";
}
// XP2 pending 0x2c87780
int GameCore::Exports::GameClimateManager::GetPreviousStormDistanceFromPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2c87780: push   rbx
    0x2c87781: mov    ebx,esi
    0x2c87783: mov    rax,rdi
    0x2c87786: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8778a: test   rdi,rdi
    0x2c8778d: je     2c87796
    0x2c8778f: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87794: jmp    2c877a4
    0x2c87796: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8779a: test   rdi,rdi
    0x2c8779d: je     2c877af
    0x2c8779f: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c877a4: mov    rdi,rax
    0x2c877a7: mov    esi,ebx
    0x2c877a9: pop    rbx
    0x2c877aa: jmp    1fb4be0 <GameCore::Game::Climate::StormModel::GetPreviousStormDistanceFromPlot(int) const@plt>
    0x2c877af: xor    eax,eax
    0x2c877b1: pop    rbx
    0x2c877b2: ret
    */
    throw "TODO: reconstruct 0x2c87780";
}
// XP2 pending 0x2c877c0
bool GameCore::Exports::GameClimateManager::IsStormRevealed(const GameCore::StormID kStorm, GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2c877c0: push   rbp
    0x2c877c1: push   r15
    0x2c877c3: push   r14
    0x2c877c5: push   rbx
    0x2c877c6: sub    rsp,0x18
    0x2c877ca: mov    r14d,edx
    0x2c877cd: mov    rbx,rsi
    0x2c877d0: mov    rax,rdi
    0x2c877d3: mov    rdi,QWORD PTR [rax+0x8]
    0x2c877d7: test   rdi,rdi
    0x2c877da: je     2c877eb
    0x2c877dc: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c877e1: mov    rbp,rax
    0x2c877e4: lea    r15,[rsp+0x10]
    0x2c877e9: jmp    2c87801
    0x2c877eb: mov    rdi,QWORD PTR [rax+0x10]
    0x2c877ef: test   rdi,rdi
    0x2c877f2: je     2c87825
    0x2c877f4: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c877f9: mov    rbp,rax
    0x2c877fc: lea    r15,[rsp+0x8]
    0x2c87801: mov    rdi,r15
    0x2c87804: mov    rsi,rbx
    0x2c87807: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2c8780c: mov    rdi,rbp
    0x2c8780f: mov    rsi,r15
    0x2c87812: mov    edx,r14d
    0x2c87815: call   1ea1160 <GameCore::Game::Climate::StormModel::IsStormRevealed(GameCore::StormID, GameCore::PlayerTypes) const@plt>
    0x2c8781a: add    rsp,0x18
    0x2c8781e: pop    rbx
    0x2c8781f: pop    r14
    0x2c87821: pop    r15
    0x2c87823: pop    rbp
    0x2c87824: ret
    0x2c87825: xor    eax,eax
    0x2c87827: jmp    2c8781a
    */
    throw "TODO: reconstruct 0x2c877c0";
}
// XP2 pending 0x2c879e0
bool GameCore::Exports::GameClimateManager::GetStormDataByID(const GameCore::StormID kStorm, GameCore::Interfaces::StormData1 * pStormData) const {
    /* XP2 assembly
    0x2c879e0: push   r15
    0x2c879e2: push   r14
    0x2c879e4: push   r12
    0x2c879e6: push   rbx
    0x2c879e7: sub    rsp,0x18
    0x2c879eb: mov    r14,rdx
    0x2c879ee: mov    r15,rsi
    0x2c879f1: mov    rax,rdi
    0x2c879f4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c879f8: test   rdi,rdi
    0x2c879fb: je     2c87a0c
    0x2c879fd: call   1fb19c0 <GameCore::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87a02: mov    rbx,rax
    0x2c87a05: lea    r12,[rsp+0x10]
    0x2c87a0a: jmp    2c87a22
    0x2c87a0c: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87a10: test   rdi,rdi
    0x2c87a13: je     2c87a4d
    0x2c87a15: call   1e5a120 <GameCore::Cache::Game::Climate::Manager::GetStormModel() const@plt>
    0x2c87a1a: mov    rbx,rax
    0x2c87a1d: lea    r12,[rsp+0x8]
    0x2c87a22: mov    rdi,r12
    0x2c87a25: mov    rsi,r15
    0x2c87a28: call   1f48000 <GameCore::StormID::StormID(GameCore::StormID const&)@plt>
    0x2c87a2d: mov    rdi,rbx
    0x2c87a30: mov    rsi,r12
    0x2c87a33: call   1e26e70 <GameCore::Game::Climate::StormModel::GetStormByID(GameCore::StormID) const@plt>
    0x2c87a38: test   rax,rax
    0x2c87a3b: je     2c87a4d
    0x2c87a3d: mov    ecx,DWORD PTR [rax]
    0x2c87a3f: mov    DWORD PTR [r14],ecx
    0x2c87a42: mov    eax,DWORD PTR [rax+0x10]
    0x2c87a45: mov    DWORD PTR [r14+0x4],eax
    0x2c87a49: mov    al,0x1
    0x2c87a4b: jmp    2c87a4f
    0x2c87a4d: xor    eax,eax
    0x2c87a4f: add    rsp,0x18
    0x2c87a53: pop    rbx
    0x2c87a54: pop    r12
    0x2c87a56: pop    r14
    0x2c87a58: pop    r15
    0x2c87a5a: ret
    */
    throw "TODO: reconstruct 0x2c879e0";
}
// XP2 pending 0x2c87830
int GameCore::Exports::GameClimateManager::GetNumDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c87830: push   rbp
    0x2c87831: push   rbx
    0x2c87832: push   rax
    0x2c87833: mov    ebx,edx
    0x2c87835: mov    ebp,esi
    0x2c87837: mov    rax,rdi
    0x2c8783a: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8783e: test   rdi,rdi
    0x2c87841: je     2c8784a
    0x2c87843: call   1e88c60 <GameCore::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c87848: jmp    2c87858
    0x2c8784a: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8784e: test   rdi,rdi
    0x2c87851: je     2c8786a
    0x2c87853: call   1ef6490 <GameCore::Cache::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c87858: mov    rdi,rax
    0x2c8785b: mov    esi,ebp
    0x2c8785d: mov    edx,ebx
    0x2c8785f: add    rsp,0x8
    0x2c87863: pop    rbx
    0x2c87864: pop    rbp
    0x2c87865: jmp    1f96d20 <GameCore::Game::Climate::DroughtModel::GetNumDroughts(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    0x2c8786a: xor    eax,eax
    0x2c8786c: add    rsp,0x8
    0x2c87870: pop    rbx
    0x2c87871: pop    rbp
    0x2c87872: ret
    */
    throw "TODO: reconstruct 0x2c87830";
}
// XP2 pending 0x2c87880
int GameCore::Exports::GameClimateManager::GetNumDroughts() const {
    /* XP2 assembly
    0x2c87880: push   rax
    0x2c87881: mov    rax,rdi
    0x2c87884: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87888: test   rdi,rdi
    0x2c8788b: je     2c87894
    0x2c8788d: call   1e88c60 <GameCore::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c87892: jmp    2c878a2
    0x2c87894: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87898: test   rdi,rdi
    0x2c8789b: je     2c878ab
    0x2c8789d: call   1ef6490 <GameCore::Cache::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c878a2: mov    rdi,rax
    0x2c878a5: pop    rax
    0x2c878a6: jmp    1e41290 <GameCore::Game::Climate::DroughtModel::GetNumDroughts() const@plt>
    0x2c878ab: xor    eax,eax
    0x2c878ad: pop    rcx
    0x2c878ae: ret
    */
    throw "TODO: reconstruct 0x2c87880";
}
// XP2 pending 0x2c878b0
int GameCore::Exports::GameClimateManager::GetNumActiveDroughts(GameCore::RandomEventTypes eEvent, GameCore::RandomEventSeverityTypes eSeverity) const {
    /* XP2 assembly
    0x2c878b0: push   rbp
    0x2c878b1: push   rbx
    0x2c878b2: push   rax
    0x2c878b3: mov    ebx,edx
    0x2c878b5: mov    ebp,esi
    0x2c878b7: mov    rax,rdi
    0x2c878ba: mov    rdi,QWORD PTR [rax+0x8]
    0x2c878be: test   rdi,rdi
    0x2c878c1: je     2c878ca
    0x2c878c3: call   1e88c60 <GameCore::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c878c8: jmp    2c878d8
    0x2c878ca: mov    rdi,QWORD PTR [rax+0x10]
    0x2c878ce: test   rdi,rdi
    0x2c878d1: je     2c878ea
    0x2c878d3: call   1ef6490 <GameCore::Cache::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c878d8: mov    rdi,rax
    0x2c878db: mov    esi,ebp
    0x2c878dd: mov    edx,ebx
    0x2c878df: add    rsp,0x8
    0x2c878e3: pop    rbx
    0x2c878e4: pop    rbp
    0x2c878e5: jmp    1e31a40 <GameCore::Game::Climate::DroughtModel::GetNumActiveDroughts(GameCore::RandomEventTypes, GameCore::RandomEventSeverityTypes) const@plt>
    0x2c878ea: xor    eax,eax
    0x2c878ec: add    rsp,0x8
    0x2c878f0: pop    rbx
    0x2c878f1: pop    rbp
    0x2c878f2: ret
    */
    throw "TODO: reconstruct 0x2c878b0";
}
// XP2 pending 0x2c87900
int GameCore::Exports::GameClimateManager::GetNumActiveDroughts() const {
    /* XP2 assembly
    0x2c87900: push   rax
    0x2c87901: mov    rax,rdi
    0x2c87904: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87908: test   rdi,rdi
    0x2c8790b: je     2c87914
    0x2c8790d: call   1e88c60 <GameCore::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c87912: jmp    2c87922
    0x2c87914: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87918: test   rdi,rdi
    0x2c8791b: je     2c8792b
    0x2c8791d: call   1ef6490 <GameCore::Cache::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c87922: mov    rdi,rax
    0x2c87925: pop    rax
    0x2c87926: jmp    1eac240 <GameCore::Game::Climate::DroughtModel::GetNumActiveDroughts() const@plt>
    0x2c8792b: xor    eax,eax
    0x2c8792d: pop    rcx
    0x2c8792e: ret
    */
    throw "TODO: reconstruct 0x2c87900";
}
// XP2 pending 0x2c87930
GameCore::RandomEventTypes GameCore::Exports::GameClimateManager::GetActiveDroughtTypeAtPlot(int iPlotIndex) const {
    /* XP2 assembly
    0x2c87930: push   rbx
    0x2c87931: mov    ebx,esi
    0x2c87933: mov    rax,rdi
    0x2c87936: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8793a: test   rdi,rdi
    0x2c8793d: je     2c87946
    0x2c8793f: call   1e88c60 <GameCore::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c87944: jmp    2c87954
    0x2c87946: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8794a: test   rdi,rdi
    0x2c8794d: je     2c8795f
    0x2c8794f: call   1ef6490 <GameCore::Cache::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c87954: mov    rdi,rax
    0x2c87957: mov    esi,ebx
    0x2c87959: pop    rbx
    0x2c8795a: jmp    1f7bcb0 <GameCore::Game::Climate::DroughtModel::GetActiveDroughtTypeAtPlot(int) const@plt>
    0x2c8795f: mov    eax,0xffffffff
    0x2c87964: pop    rbx
    0x2c87965: ret
    */
    throw "TODO: reconstruct 0x2c87930";
}
// XP2 pending 0x2c87970
uint GameCore::Exports::GameClimateManager::GetDroughtPlots(const GameCore::DroughtID kDrought, GameCore::Interfaces::IGameClimateManager1::PlotIndexVector & kPlots) const {
    /* XP2 assembly
    0x2c87970: push   r15
    0x2c87972: push   r14
    0x2c87974: push   r12
    0x2c87976: push   rbx
    0x2c87977: sub    rsp,0x18
    0x2c8797b: mov    r14,rdx
    0x2c8797e: mov    r15,rsi
    0x2c87981: mov    rax,rdi
    0x2c87984: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87988: test   rdi,rdi
    0x2c8798b: je     2c8799c
    0x2c8798d: call   1e88c60 <GameCore::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c87992: mov    rbx,rax
    0x2c87995: lea    r12,[rsp+0x10]
    0x2c8799a: jmp    2c879b2
    0x2c8799c: mov    rdi,QWORD PTR [rax+0x10]
    0x2c879a0: test   rdi,rdi
    0x2c879a3: je     2c879d7
    0x2c879a5: call   1ef6490 <GameCore::Cache::Game::Climate::Manager::GetDroughtModel() const@plt>
    0x2c879aa: mov    rbx,rax
    0x2c879ad: lea    r12,[rsp+0x8]
    0x2c879b2: mov    rdi,r12
    0x2c879b5: mov    rsi,r15
    0x2c879b8: call   1f74e00 <GameCore::DroughtID::DroughtID(GameCore::DroughtID const&)@plt>
    0x2c879bd: mov    rdi,rbx
    0x2c879c0: mov    rsi,r12
    0x2c879c3: mov    rdx,r14
    0x2c879c6: call   1e6c170 <GameCore::Game::Climate::DroughtModel::GetDroughtPlots(GameCore::DroughtID, eastl::vector<int, eastl::allocator>&) const@plt>
    0x2c879cb: add    rsp,0x18
    0x2c879cf: pop    rbx
    0x2c879d0: pop    r12
    0x2c879d2: pop    r14
    0x2c879d4: pop    r15
    0x2c879d6: ret
    0x2c879d7: xor    eax,eax
    0x2c879d9: jmp    2c879cb
    */
    throw "TODO: reconstruct 0x2c87970";
}
// XP2 pending 0x2c87a60
int GameCore::Exports::GameClimateManager::GetClimateChangeLevel() const {
    /* XP2 assembly
    0x2c87a60: push   rax
    0x2c87a61: mov    rax,rdi
    0x2c87a64: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87a68: test   rdi,rdi
    0x2c87a6b: je     2c87a74
    0x2c87a6d: call   1f977c0 <GameCore::Game::Climate::Manager::GetClimateModel() const@plt>
    0x2c87a72: jmp    2c87a82
    0x2c87a74: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87a78: test   rdi,rdi
    0x2c87a7b: je     2c87a8b
    0x2c87a7d: call   1f5f1a0 <GameCore::Cache::Game::Climate::Manager::GetClimateModel() const@plt>
    0x2c87a82: mov    rdi,rax
    0x2c87a85: pop    rax
    0x2c87a86: jmp    1e8b740 <GameCore::Game::Climate::ClimateDataModel::GetClimateChangeLevel() const@plt>
    0x2c87a8b: xor    eax,eax
    0x2c87a8d: pop    rcx
    0x2c87a8e: ret
    */
    throw "TODO: reconstruct 0x2c87a60";
}
// XP2 pending 0x2c87a90
int GameCore::Exports::GameClimateManager::GetClimateChangeFromRealism() const {
    /* XP2 assembly
    0x2c87a90: push   rax
    0x2c87a91: mov    rax,rdi
    0x2c87a94: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87a98: test   rdi,rdi
    0x2c87a9b: je     2c87aa4
    0x2c87a9d: call   1f977c0 <GameCore::Game::Climate::Manager::GetClimateModel() const@plt>
    0x2c87aa2: jmp    2c87ab2
    0x2c87aa4: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87aa8: test   rdi,rdi
    0x2c87aab: je     2c87abb
    0x2c87aad: call   1f5f1a0 <GameCore::Cache::Game::Climate::Manager::GetClimateModel() const@plt>
    0x2c87ab2: mov    rdi,rax
    0x2c87ab5: pop    rax
    0x2c87ab6: jmp    1e5ef30 <GameCore::Game::Climate::ClimateDataModel::GetClimateChangeFromRealism() const@plt>
    0x2c87abb: xor    eax,eax
    0x2c87abd: pop    rcx
    0x2c87abe: ret
    */
    throw "TODO: reconstruct 0x2c87a90";
}
// XP2 pending 0x2c87ac0
int GameCore::Exports::GameClimateManager::GetClimateChangeFromTemperature() const {
    /* XP2 assembly
    0x2c87ac0: push   rax
    0x2c87ac1: mov    rax,rdi
    0x2c87ac4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c87ac8: test   rdi,rdi
    0x2c87acb: je     2c87ad4
    0x2c87acd: call   1f977c0 <GameCore::Game::Climate::Manager::GetClimateModel() const@plt>
    0x2c87ad2: jmp    2c87ae2
    0x2c87ad4: mov    rdi,QWORD PTR [rax+0x10]
    0x2c87ad8: test   rdi,rdi
    0x2c87adb: je     2c87aeb
    0x2c87add: call   1f5f1a0 <GameCore::Cache::Game::Climate::Manager::GetClimateModel() const@plt>
    0x2c87ae2: mov    rdi,rax
    0x2c87ae5: pop    rax
    0x2c87ae6: jmp    1e55070 <GameCore::Game::Climate::ClimateDataModel::GetClimateChangeFromTemperature() const@plt>
    0x2c87aeb: xor    eax,eax
    0x2c87aed: pop    rcx
    0x2c87aee: ret
    */
    throw "TODO: reconstruct 0x2c87ac0";
}
// XP2 pending 0x2c86ff0
void GameCore::Exports::GameClimateManager::Destroy() {
    /* XP2 assembly
    0x2c86ff0: jmp    1facaf0 <GameCore::Exports::GameClimateManager::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c86ff0";
}
// XP2 pending 0x2c87b10
unsigned int GameCore::Exports::GameClimateManager::IncrementReference() {
    /* XP2 assembly
    0x2c87b10: mov    eax,DWORD PTR [rdi+0x18]
    0x2c87b13: add    eax,0x1
    0x2c87b16: mov    DWORD PTR [rdi+0x18],eax
    0x2c87b19: ret
    */
    throw "TODO: reconstruct 0x2c87b10";
}
// XP2 pending 0x2c87b20
unsigned int GameCore::Exports::GameClimateManager::DecrementReference() {
    /* XP2 assembly
    0x2c87b20: mov    eax,DWORD PTR [rdi+0x18]
    0x2c87b23: cmp    eax,0x1
    0x2c87b26: jne    2c87b35
    0x2c87b28: push   rax
    0x2c87b29: call   1fb39a0 <GameCore::Exports::GameClimateManager::operator delete(void*)@plt>
    0x2c87b2e: xor    eax,eax
    0x2c87b30: add    rsp,0x8
    0x2c87b34: ret
    0x2c87b35: add    eax,0xffffffff
    0x2c87b38: mov    DWORD PTR [rdi+0x18],eax
    0x2c87b3b: ret
    */
    throw "TODO: reconstruct 0x2c87b20";
}
// XP2 pending 0x2c86ee0
void GameCore::Exports::GameClimateManager::operator delete(void * p) {
    /* XP2 assembly
    0x2c86ee0: push   rax
    0x2c86ee1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c86ee6: pop    rax
    0x2c86ee7: ret
    0x2c86ee8: mov    rdi,rax
    0x2c86eeb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c86ee0";
}
// XP2 pending 0x2c86ef0
void * GameCore::Exports::GameClimateManager::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c86ef0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c86ef0";
}
#endif // XP2 scaffold
