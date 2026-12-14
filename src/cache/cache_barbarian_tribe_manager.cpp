
#if 0 // XP2 scaffold
// GameCore::Cache::Barbarian::Manager
// XP2 pending 0x2708980
GameCore::Cache::Barbarian::Manager::Manager() {
    /* XP2 assembly
    0x2708980: ret
    */
    throw "TODO: reconstruct 0x2708980";
}
// XP2 pending 0x2708990
GameCore::Cache::Barbarian::Manager::~Manager() {
    /* XP2 assembly
    0x2708990: ret
    */
    throw "TODO: reconstruct 0x2708990";
}
// XP2 pending 0x27089a0
void GameCore::Cache::Barbarian::Manager::Initialize(const GameCore::Barbarian::Manager * pkBarbarianManager, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27089a0: ret
    */
    throw "TODO: reconstruct 0x27089a0";
}
// XP2 pending 0x27089c0
void GameCore::Cache::Barbarian::Manager::Uninitialize() {
    /* XP2 assembly
    0x27089c0: ret
    */
    throw "TODO: reconstruct 0x27089c0";
}
// XP2 pending 0x27089d0
void GameCore::Cache::Barbarian::Manager::Update(const GameCore::Barbarian::Manager * pkBarbarianManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27089d0: ret
    */
    throw "TODO: reconstruct 0x27089d0";
}
// XP2 pending 0x27089f0
void GameCore::Cache::Barbarian::Manager::Update(const GameCore::Cache::Barbarian::Manager::Values & kValues) {
    /* XP2 assembly
    0x27089f0: ret
    */
    throw "TODO: reconstruct 0x27089f0";
}
// XP2 pending 0x2708a10
int GameCore::Cache::Barbarian::Manager::GetTribeIndexAtLocation(int iX, int iY) const {
    /* XP2 assembly
    0x2708a10: push   rbp
    0x2708a11: push   r15
    0x2708a13: push   r14
    0x2708a15: push   rbx
    0x2708a16: push   rax
    0x2708a17: mov    r14d,edx
    0x2708a1a: mov    ebp,esi
    0x2708a1c: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708a21: mov    rbx,rax
    0x2708a24: mov    r15,rsp
    0x2708a27: mov    rdi,r15
    0x2708a2a: mov    esi,ebp
    0x2708a2c: mov    edx,r14d
    0x2708a2f: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2708a34: mov    rdi,rbx
    0x2708a37: mov    rsi,r15
    0x2708a3a: call   1ea3610 <GameCore::Barbarian::Manager::GetTribeByCampLocation(GameCore::PlotCoord)@plt>
    0x2708a3f: test   rax,rax
    0x2708a42: je     2708a4e
    0x2708a44: mov    rdi,rax
    0x2708a47: call   1e8b820 <GameCore::Barbarian::Instance::GetTribeIndex() const@plt>
    0x2708a4c: jmp    2708a53
    0x2708a4e: mov    eax,0xffffffff
    0x2708a53: add    rsp,0x8
    0x2708a57: pop    rbx
    0x2708a58: pop    r14
    0x2708a5a: pop    r15
    0x2708a5c: pop    rbp
    0x2708a5d: ret
    */
    throw "TODO: reconstruct 0x2708a10";
}
// XP2 pending 0x2708a60
GameCore::BarbarianTribeTypes GameCore::Cache::Barbarian::Manager::GetTribeType(int iIndex) const {
    /* XP2 assembly
    0x2708a60: push   rbx
    0x2708a61: mov    ebx,esi
    0x2708a63: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708a68: mov    rdi,rax
    0x2708a6b: mov    esi,ebx
    0x2708a6d: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708a72: test   rax,rax
    0x2708a75: je     2708a80
    0x2708a77: mov    rdi,rax
    0x2708a7a: pop    rbx
    0x2708a7b: jmp    1e4ccb0 <GameCore::Barbarian::Instance::GetTribeType() const@plt>
    0x2708a80: mov    eax,0xffffffff
    0x2708a85: pop    rbx
    0x2708a86: ret
    */
    throw "TODO: reconstruct 0x2708a60";
}
// XP2 pending 0x2708a90
GameCore::BarbarianNameTypes GameCore::Cache::Barbarian::Manager::GetTribeNameType(int iIndex) const {
    /* XP2 assembly
    0x2708a90: push   rbx
    0x2708a91: mov    ebx,esi
    0x2708a93: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708a98: mov    rdi,rax
    0x2708a9b: mov    esi,ebx
    0x2708a9d: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708aa2: test   rax,rax
    0x2708aa5: je     2708ab0
    0x2708aa7: mov    rdi,rax
    0x2708aaa: pop    rbx
    0x2708aab: jmp    1e12d10 <GameCore::Barbarian::Instance::GetTribeNameType() const@plt>
    0x2708ab0: mov    eax,0xffffffff
    0x2708ab5: pop    rbx
    0x2708ab6: ret
    */
    throw "TODO: reconstruct 0x2708a90";
}
// XP2 pending 0x2708ac0
GameCore::PlotCoord GameCore::Cache::Barbarian::Manager::GetTribeCampLocation(int iIndex) const {
    /* XP2 assembly
    0x2708ac0: push   rbp
    0x2708ac1: push   rbx
    0x2708ac2: push   rax
    0x2708ac3: mov    ebp,edx
    0x2708ac5: mov    rbx,rdi
    0x2708ac8: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708acd: mov    rdi,rax
    0x2708ad0: mov    esi,ebp
    0x2708ad2: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708ad7: mov    rdi,rbx
    0x2708ada: test   rax,rax
    0x2708add: je     2708ae9
    0x2708adf: mov    rsi,rax
    0x2708ae2: call   1e37ae0 <GameCore::Barbarian::Instance::GetCampLocation() const@plt>
    0x2708ae7: jmp    2708aee
    0x2708ae9: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2708aee: mov    rax,rbx
    0x2708af1: add    rsp,0x8
    0x2708af5: pop    rbx
    0x2708af6: pop    rbp
    0x2708af7: ret
    */
    throw "TODO: reconstruct 0x2708ac0";
}
// XP2 pending 0x2708b00
int GameCore::Cache::Barbarian::Manager::GetTribeConversionPointsRequired(int iIndex) const {
    /* XP2 assembly
    0x2708b00: push   rbx
    0x2708b01: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x2708b06: mov    rdi,rax
    0x2708b09: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x2708b0e: mov    rbx,rax
    0x2708b11: call   1f5ef20 <GameCore::Barbarian::ClansManager::IsActive()@plt>
    0x2708b16: test   al,al
    0x2708b18: je     2708b23
    0x2708b1a: mov    rdi,rbx
    0x2708b1d: pop    rbx
    0x2708b1e: jmp    1e3a0b0 <GameCore::Barbarian::ClansManager::GetConversionPointThreshold() const@plt>
    0x2708b23: xor    eax,eax
    0x2708b25: pop    rbx
    0x2708b26: ret
    */
    throw "TODO: reconstruct 0x2708b00";
}
// XP2 pending 0x2708b30
int GameCore::Cache::Barbarian::Manager::GetTribeConversionPoints(int iIndex) const {
    /* XP2 assembly
    0x2708b30: push   rbx
    0x2708b31: mov    ebx,esi
    0x2708b33: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708b38: mov    rdi,rax
    0x2708b3b: mov    esi,ebx
    0x2708b3d: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708b42: test   rax,rax
    0x2708b45: je     2708b50
    0x2708b47: mov    rdi,rax
    0x2708b4a: pop    rbx
    0x2708b4b: jmp    1f59f10 <GameCore::Barbarian::Instance::GetConversionPoints() const@plt>
    0x2708b50: xor    eax,eax
    0x2708b52: pop    rbx
    0x2708b53: ret
    */
    throw "TODO: reconstruct 0x2708b30";
}
// XP2 pending 0x2708b60
int GameCore::Cache::Barbarian::Manager::GetTribeConversionPercent(int iIndex) const {
    /* XP2 assembly
    0x2708b60: push   rbx
    0x2708b61: mov    ebx,esi
    0x2708b63: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708b68: mov    rdi,rax
    0x2708b6b: mov    esi,ebx
    0x2708b6d: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708b72: test   rax,rax
    0x2708b75: je     2708b80
    0x2708b77: mov    rdi,rax
    0x2708b7a: pop    rbx
    0x2708b7b: jmp    1e8a090 <GameCore::Barbarian::Instance::GetConversionPercent() const@plt>
    0x2708b80: xor    eax,eax
    0x2708b82: pop    rbx
    0x2708b83: ret
    */
    throw "TODO: reconstruct 0x2708b60";
}
// XP2 pending 0x2708b90
Localization::String GameCore::Cache::Barbarian::Manager::GetTribeConversionDisabledHelp(int iIndex) const {
    /* XP2 assembly
    0x2708b90: push   rbp
    0x2708b91: push   r14
    0x2708b93: push   rbx
    0x2708b94: mov    ebp,edx
    0x2708b96: mov    r14,rdi
    0x2708b99: call   1eeb740 <Localization::String::String()@plt>
    0x2708b9e: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x2708ba3: mov    rdi,rax
    0x2708ba6: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x2708bab: mov    rbx,rax
    0x2708bae: call   1f5ef20 <GameCore::Barbarian::ClansManager::IsActive()@plt>
    0x2708bb3: test   al,al
    0x2708bb5: je     2708c04
    0x2708bb7: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x2708bbc: mov    rdi,rax
    0x2708bbf: mov    esi,ebp
    0x2708bc1: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708bc6: mov    rbp,rax
    0x2708bc9: mov    rdi,rbx
    0x2708bcc: call   1fa0910 <GameCore::Barbarian::ClansManager::CountConversionCandidatesAvailable() const@plt>
    0x2708bd1: test   eax,eax
    0x2708bd3: jle    2708bf5
    0x2708bd5: mov    rdi,rbx
    0x2708bd8: mov    rsi,rbp
    0x2708bdb: call   1e3ab30 <GameCore::Barbarian::ClansManager::IsTribeValidCityLocation(GameCore::Barbarian::Instance const*) const@plt>
    0x2708be0: test   al,al
    0x2708be2: jne    2708c04
    0x2708be4: lea    rsi,[rip+0x7feee5]        # 2f07ad0 <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0x70>
    0x2708beb: mov    rdi,r14
    0x2708bee: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2708bf3: jmp    2708c04
    0x2708bf5: lea    rsi,[rip+0x7fee9d]        # 2f07a99 <typeinfo name for GameCore::Cache::AiGrandStrategic::EventStream::Manager+0x39>
    0x2708bfc: mov    rdi,r14
    0x2708bff: call   1f507a0 <Localization::String::operator=(char const*)@plt>
    0x2708c04: mov    rax,r14
    0x2708c07: pop    rbx
    0x2708c08: pop    r14
    0x2708c0a: pop    rbp
    0x2708c0b: ret
    0x2708c0c: jmp    2708c10
    0x2708c0e: jmp    2708c10
    0x2708c10: mov    rbx,rax
    0x2708c13: mov    rdi,r14
    0x2708c16: call   1e2f960 <Localization::String::~String()@plt>
    0x2708c1b: mov    rdi,rbx
    0x2708c1e: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2708b90";
}
// XP2 pending 0x2708c30
int GameCore::Cache::Barbarian::Manager::GetTribeBribeTurnsRemaining(int iIndex, GameCore::PlayerTypes ePlayerType) const {
    /* XP2 assembly
    0x2708c30: push   rbp
    0x2708c31: push   rbx
    0x2708c32: push   rax
    0x2708c33: mov    ebx,edx
    0x2708c35: mov    ebp,esi
    0x2708c37: cmp    ebx,0xffffffff
    0x2708c3a: je     2708c60
    0x2708c3c: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708c41: mov    rdi,rax
    0x2708c44: mov    esi,ebp
    0x2708c46: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708c4b: test   rax,rax
    0x2708c4e: je     2708c60
    0x2708c50: mov    rdi,rax
    0x2708c53: mov    esi,ebx
    0x2708c55: add    rsp,0x8
    0x2708c59: pop    rbx
    0x2708c5a: pop    rbp
    0x2708c5b: jmp    1ee9700 <GameCore::Barbarian::Instance::GetPlayerBribeTurnsRemaining(GameCore::PlayerTypes) const@plt>
    0x2708c60: xor    eax,eax
    0x2708c62: add    rsp,0x8
    0x2708c66: pop    rbx
    0x2708c67: pop    rbp
    0x2708c68: ret
    */
    throw "TODO: reconstruct 0x2708c30";
}
// XP2 pending 0x2708c70
const GameCore::Cache::Unit::Instance * GameCore::Cache::Barbarian::Manager::GetTribeRansomUnit(int iIndex, GameCore::PlayerTypes ePlayerType) const {
    /* XP2 assembly
    0x2708c70: push   rbp
    0x2708c71: push   rbx
    0x2708c72: push   rax
    0x2708c73: mov    ebx,edx
    0x2708c75: mov    ebp,esi
    0x2708c77: cmp    ebx,0xffffffff
    0x2708c7a: je     2708cb7
    0x2708c7c: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708c81: mov    rdi,rax
    0x2708c84: mov    esi,ebp
    0x2708c86: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708c8b: test   rax,rax
    0x2708c8e: je     2708cb7
    0x2708c90: mov    rdi,rax
    0x2708c93: mov    esi,ebx
    0x2708c95: call   1f6e9e0 <GameCore::Barbarian::Instance::FindFirstRansomUnit(GameCore::PlayerTypes) const@plt>
    0x2708c9a: test   rax,rax
    0x2708c9d: je     2708cb7
    0x2708c9f: mov    rbx,rsp
    0x2708ca2: mov    rdi,rbx
    0x2708ca5: mov    rsi,rax
    0x2708ca8: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2708cad: mov    rdi,rbx
    0x2708cb0: call   1e34930 <GameCore::Cache::Context::GetUnit(GameCore::Player::ComponentID const&)@plt>
    0x2708cb5: jmp    2708cb9
    0x2708cb7: xor    eax,eax
    0x2708cb9: add    rsp,0x8
    0x2708cbd: pop    rbx
    0x2708cbe: pop    rbp
    0x2708cbf: ret
    */
    throw "TODO: reconstruct 0x2708c70";
}
// XP2 pending 0x2708cc0
GameCore::PlayerTypes GameCore::Cache::Barbarian::Manager::GetTribeInciteTargetPlayer(int iIndex) const {
    /* XP2 assembly
    0x2708cc0: push   rbx
    0x2708cc1: mov    ebx,esi
    0x2708cc3: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708cc8: mov    rdi,rax
    0x2708ccb: mov    esi,ebx
    0x2708ccd: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708cd2: test   rax,rax
    0x2708cd5: je     2708cfb
    0x2708cd7: mov    rdi,rax
    0x2708cda: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x2708cdf: mov    rcx,QWORD PTR [rax]
    0x2708ce2: mov    esi,0xb1365e2
    0x2708ce7: mov    rdi,rax
    0x2708cea: call   QWORD PTR [rcx+0x60]
    0x2708ced: test   rax,rax
    0x2708cf0: je     2708cfb
    0x2708cf2: mov    rdi,rax
    0x2708cf5: pop    rbx
    0x2708cf6: jmp    1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2708cfb: mov    eax,0xffffffff
    0x2708d00: pop    rbx
    0x2708d01: ret
    */
    throw "TODO: reconstruct 0x2708cc0";
}
// XP2 pending 0x2708d10
GameCore::PlayerTypes GameCore::Cache::Barbarian::Manager::GetTribeInciteSourcePlayer(int iIndex) const {
    /* XP2 assembly
    0x2708d10: push   rbx
    0x2708d11: mov    ebx,esi
    0x2708d13: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708d18: mov    rdi,rax
    0x2708d1b: mov    esi,ebx
    0x2708d1d: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708d22: test   rax,rax
    0x2708d25: je     2708d4b
    0x2708d27: mov    rdi,rax
    0x2708d2a: call   1e55930 <GameCore::Barbarian::Instance::GetDynamicProperties() const@plt>
    0x2708d2f: mov    rcx,QWORD PTR [rax]
    0x2708d32: mov    esi,0x7597d9a4
    0x2708d37: mov    rdi,rax
    0x2708d3a: call   QWORD PTR [rcx+0x60]
    0x2708d3d: test   rax,rax
    0x2708d40: je     2708d4b
    0x2708d42: mov    rdi,rax
    0x2708d45: pop    rbx
    0x2708d46: jmp    1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2708d4b: mov    eax,0xffffffff
    0x2708d50: pop    rbx
    0x2708d51: ret
    */
    throw "TODO: reconstruct 0x2708d10";
}
// XP2 pending 0x2708d60
int GameCore::Cache::Barbarian::Manager::GetTribeInciteCost(int iIndex, GameCore::PlayerTypes eByPlayer, GameCore::PlayerTypes eAgainstPlayer) const {
    /* XP2 assembly
    0x2708d60: push   rbp
    0x2708d61: push   r15
    0x2708d63: push   r14
    0x2708d65: push   rbx
    0x2708d66: push   rax
    0x2708d67: mov    r14d,ecx
    0x2708d6a: mov    r15d,edx
    0x2708d6d: mov    ebx,esi
    0x2708d6f: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x2708d74: mov    rdi,rax
    0x2708d77: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x2708d7c: mov    rbp,rax
    0x2708d7f: call   1f5ef20 <GameCore::Barbarian::ClansManager::IsActive()@plt>
    0x2708d84: test   al,al
    0x2708d86: je     2708da2
    0x2708d88: mov    rdi,rbp
    0x2708d8b: mov    esi,ebx
    0x2708d8d: mov    edx,r15d
    0x2708d90: mov    ecx,r14d
    0x2708d93: add    rsp,0x8
    0x2708d97: pop    rbx
    0x2708d98: pop    r14
    0x2708d9a: pop    r15
    0x2708d9c: pop    rbp
    0x2708d9d: jmp    1eecd70 <GameCore::Barbarian::ClansManager::GetInciteClanGoldCost(int, GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2708da2: xor    eax,eax
    0x2708da4: add    rsp,0x8
    0x2708da8: pop    rbx
    0x2708da9: pop    r14
    0x2708dab: pop    r15
    0x2708dad: pop    rbp
    0x2708dae: ret
    */
    throw "TODO: reconstruct 0x2708d60";
}
// XP2 pending 0x2708db0
eastl::vector<GameCore::PlayerTypes, eastl::allocator> GameCore::Cache::Barbarian::Manager::GetTribeInciteTargets(int iIndex, GameCore::PlayerTypes eForPlayerType) const {
    /* XP2 assembly
    0x2708db0: push   rbp
    0x2708db1: push   r15
    0x2708db3: push   r14
    0x2708db5: push   rbx
    0x2708db6: sub    rsp,0x38
    0x2708dba: mov    r14d,ecx
    0x2708dbd: mov    ebp,edx
    0x2708dbf: mov    r15,rdi
    0x2708dc2: call   1e06d80 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::vector()@plt>
    0x2708dc7: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x2708dcc: mov    rdi,rax
    0x2708dcf: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x2708dd4: call   1f5ef20 <GameCore::Barbarian::ClansManager::IsActive()@plt>
    0x2708dd9: test   al,al
    0x2708ddb: je     2708eb9
    0x2708de1: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x2708de6: mov    rdi,rax
    0x2708de9: mov    esi,ebp
    0x2708deb: call   1ed9b60 <GameCore::Barbarian::Manager::GetTribe(int)@plt>
    0x2708df0: cmp    r14d,0xffffffff
    0x2708df4: je     2708e51
    0x2708df6: lea    rdi,[rsp+0x8]
    0x2708dfb: mov    rsi,rax
    0x2708dfe: mov    edx,r14d
    0x2708e01: call   1e82a20 <GameCore::Barbarian::Instance::GetAvailableInciteTargetsForPlayer(GameCore::PlayerTypes) const@plt>
    0x2708e06: lea    rbx,[rsp+0x8]
    0x2708e0b: mov    rdi,rbx
    0x2708e0e: call   1fb5390 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::begin() const@plt>
    0x2708e13: mov    rbp,rax
    0x2708e16: mov    rdi,rbx
    0x2708e19: call   1f16d10 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::end() const@plt>
    0x2708e1e: mov    r14,rax
    0x2708e21: cmp    rbp,r14
    0x2708e24: je     2708eaf
    0x2708e2a: mov    rbx,rsp
    0x2708e2d: nop    DWORD PTR [rax]
    0x2708e30: mov    rdi,rbx
    0x2708e33: mov    rsi,rbp
    0x2708e36: call   1eacc20 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement::WeightedElement(GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement const&)@plt>
    0x2708e3b: mov    rdi,r15
    0x2708e3e: mov    rsi,rbx
    0x2708e41: call   1f73450 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::push_back(GameCore::PlayerTypes const&)@plt>
    0x2708e46: add    rbp,0x8
    0x2708e4a: cmp    r14,rbp
    0x2708e4d: jne    2708e30
    0x2708e4f: jmp    2708eaf
    0x2708e51: lea    rdi,[rsp+0x8]
    0x2708e56: mov    rsi,rax
    0x2708e59: call   1f0eb90 <GameCore::Barbarian::Instance::GetInciteTargets() const@plt>
    0x2708e5e: lea    rbx,[rsp+0x8]
    0x2708e63: mov    rdi,rbx
    0x2708e66: call   1fb5390 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::begin() const@plt>
    0x2708e6b: mov    rbp,rax
    0x2708e6e: mov    rdi,rbx
    0x2708e71: call   1f16d10 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::end() const@plt>
    0x2708e76: mov    r14,rax
    0x2708e79: cmp    rbp,r14
    0x2708e7c: je     2708eaf
    0x2708e7e: mov    rbx,rsp
    0x2708e81: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2708e90: mov    rdi,rbx
    0x2708e93: mov    rsi,rbp
    0x2708e96: call   1eacc20 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement::WeightedElement(GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::WeightedElement const&)@plt>
    0x2708e9b: mov    rdi,r15
    0x2708e9e: mov    rsi,rbx
    0x2708ea1: call   1f73450 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::push_back(GameCore::PlayerTypes const&)@plt>
    0x2708ea6: add    rbp,0x8
    0x2708eaa: cmp    r14,rbp
    0x2708ead: jne    2708e90
    0x2708eaf: lea    rdi,[rsp+0x8]
    0x2708eb4: call   1effb10 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::~WeightedVector()@plt>
    0x2708eb9: mov    rax,r15
    0x2708ebc: add    rsp,0x38
    0x2708ec0: pop    rbx
    0x2708ec1: pop    r14
    0x2708ec3: pop    r15
    0x2708ec5: pop    rbp
    0x2708ec6: ret
    0x2708ec7: jmp    2708ee6
    0x2708ec9: mov    rbp,rax
    0x2708ecc: jmp    2708ef3
    0x2708ece: jmp    2708ee6
    0x2708ed0: mov    rbp,rax
    0x2708ed3: jmp    2708ef3
    0x2708ed5: mov    rbp,rax
    0x2708ed8: jmp    2708ef3
    0x2708eda: mov    rbp,rax
    0x2708edd: jmp    2708ef3
    0x2708edf: mov    rbp,rax
    0x2708ee2: jmp    2708ef3
    0x2708ee4: jmp    2708ee6
    0x2708ee6: mov    rbp,rax
    0x2708ee9: lea    rdi,[rsp+0x8]
    0x2708eee: call   1effb10 <GameCore::Utilities::WeightedVector<GameCore::PlayerTypes, 1>::~WeightedVector()@plt>
    0x2708ef3: mov    rdi,r15
    0x2708ef6: call   1f20d40 <eastl::vector<GameCore::PlayerTypes, eastl::allocator>::~vector()@plt>
    0x2708efb: mov    rdi,rbp
    0x2708efe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2708db0";
}
// XP2 pending 0x2708f10
bool GameCore::Cache::Barbarian::Manager::IsClanExcludeUnitType(GameCore::UnitTypes eUnitType) const {
    /* XP2 assembly
    0x2708f10: push   rbx
    0x2708f11: mov    ebx,esi
    0x2708f13: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x2708f18: mov    rdi,rax
    0x2708f1b: call   1e32b20 <GameCore::Barbarian::Manager::GetClansManager() const@plt>
    0x2708f20: mov    rdi,rax
    0x2708f23: mov    esi,ebx
    0x2708f25: pop    rbx
    0x2708f26: jmp    1f144c0 <GameCore::Barbarian::ClansManager::IsClanExcludeUnitType(GameCore::UnitTypes) const@plt>
    */
    throw "TODO: reconstruct 0x2708f10";
}
// XP2 pending 0x27089b0
void GameCore::Cache::Barbarian::Manager::Fill(const GameCore::Barbarian::Manager * pkBarbarianManager, GameCore::Cache::Barbarian::Manager::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27089b0: ret
    */
    throw "TODO: reconstruct 0x27089b0";
}
// XP2 pending 0x27089e0
void GameCore::Cache::Barbarian::Manager::Check(const GameCore::Barbarian::Manager * pkBarbarianManager, const GameCore::Cache::Barbarian::Manager::Values & kValues) {
    /* XP2 assembly
    0x27089e0: ret
    */
    throw "TODO: reconstruct 0x27089e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Barbarian::Manager::Values
// XP2 pending 0x2708a00
bool GameCore::Cache::Barbarian::Manager::Values::operator==(const GameCore::Cache::Barbarian::Manager::Values & rhs) const {
    /* XP2 assembly
    0x2708a00: mov    al,0x1
    0x2708a02: ret
    */
    throw "TODO: reconstruct 0x2708a00";
}
#endif // XP2 scaffold
