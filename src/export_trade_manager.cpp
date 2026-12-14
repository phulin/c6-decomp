
#if 0 // XP2 scaffold
// GameCore::Exports::TradeManager
// XP2 pending 0x2c92e70
GameCore::Exports::TradeManager::TradeManager(GameCore::Trade::Manager * pkTradeManager) {
    /* XP2 assembly
    0x2c92e70: push   r14
    0x2c92e72: push   rbx
    0x2c92e73: push   rax
    0x2c92e74: mov    r14,rsi
    0x2c92e77: mov    rbx,rdi
    0x2c92e7a: call   1f8b870 <GameCore::Interfaces::ITradeManager1::ITradeManager1()@plt>
    0x2c92e7f: mov    rax,QWORD PTR [rip+0xe7a242]        # 3b0d0c8 <vtable for GameCore::Exports::TradeManager+0x1cac8>
    0x2c92e86: add    rax,0x10
    0x2c92e8a: mov    QWORD PTR [rbx],rax
    0x2c92e8d: mov    QWORD PTR [rbx+0x8],r14
    0x2c92e91: mov    DWORD PTR [rbx+0x10],0x1
    0x2c92e98: add    rsp,0x8
    0x2c92e9c: pop    rbx
    0x2c92e9d: pop    r14
    0x2c92e9f: ret
    */
    throw "TODO: reconstruct 0x2c92e70";
}
// XP2 pending 0x2c92ea0
GameCore::Exports::TradeManager::~TradeManager() {
    /* XP2 assembly
    0x2c92ea0: ret
    */
    throw "TODO: reconstruct 0x2c92ea0";
}
// XP2 pending 0x2c92eb0
void * GameCore::Exports::TradeManager::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c92eb0: push   r15
    0x2c92eb2: push   r14
    0x2c92eb4: push   rbx
    0x2c92eb5: mov    r15,rdx
    0x2c92eb8: mov    rbx,rsi
    0x2c92ebb: mov    r14,rdi
    0x2c92ebe: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c92ec3: mov    rcx,rdx
    0x2c92ec6: mov    rdi,rbx
    0x2c92ec9: mov    rsi,r15
    0x2c92ecc: mov    rdx,rax
    0x2c92ecf: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c92ed4: test   al,al
    0x2c92ed6: jne    2c92ef2
    0x2c92ed8: call   1f09c40 <GameCore::Interfaces::ITradeManager1::GetInterfaceId()@plt>
    0x2c92edd: mov    rcx,rdx
    0x2c92ee0: mov    rdi,rbx
    0x2c92ee3: mov    rsi,r15
    0x2c92ee6: mov    rdx,rax
    0x2c92ee9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c92eee: test   al,al
    0x2c92ef0: je     2c92efc
    0x2c92ef2: mov    rdi,r14
    0x2c92ef5: call   1e9c840 <GameCore::Exports::TradeManager::IncrementReference()@plt>
    0x2c92efa: jmp    2c92eff
    0x2c92efc: xor    r14d,r14d
    0x2c92eff: mov    rax,r14
    0x2c92f02: pop    rbx
    0x2c92f03: pop    r14
    0x2c92f05: pop    r15
    0x2c92f07: ret
    */
    throw "TODO: reconstruct 0x2c92eb0";
}
// XP2 pending 0x2c92f20
bool GameCore::Exports::TradeManager::CanStartRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID) const {
    /* XP2 assembly
    0x2c92f20: push   rbp
    0x2c92f21: push   r15
    0x2c92f23: push   r14
    0x2c92f25: push   r12
    0x2c92f27: push   rbx
    0x2c92f28: sub    rsp,0x20
    0x2c92f2c: mov    r14d,r8d
    0x2c92f2f: mov    ebp,ecx
    0x2c92f31: mov    rbx,rdi
    0x2c92f34: lea    r15,[rsp+0x18]
    0x2c92f39: mov    rdi,r15
    0x2c92f3c: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c92f41: lea    r12,[rsp+0x10]
    0x2c92f46: mov    rdi,r12
    0x2c92f49: mov    esi,ebp
    0x2c92f4b: mov    edx,r14d
    0x2c92f4e: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c92f53: mov    rbx,QWORD PTR [rbx+0x8]
    0x2c92f57: lea    r14,[rsp+0x8]
    0x2c92f5c: mov    rdi,r14
    0x2c92f5f: mov    rsi,r15
    0x2c92f62: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c92f67: mov    rbp,rsp
    0x2c92f6a: mov    rdi,rbp
    0x2c92f6d: mov    rsi,r12
    0x2c92f70: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c92f75: xor    ecx,ecx
    0x2c92f77: mov    rdi,rbx
    0x2c92f7a: mov    rsi,r14
    0x2c92f7d: mov    rdx,rbp
    0x2c92f80: call   1e6bd70 <GameCore::Trade::Manager::CanStartRoute(GameCore::Player::CityID, GameCore::Player::CityID, bool)@plt>
    0x2c92f85: add    rsp,0x20
    0x2c92f89: pop    rbx
    0x2c92f8a: pop    r12
    0x2c92f8c: pop    r14
    0x2c92f8e: pop    r15
    0x2c92f90: pop    rbp
    0x2c92f91: ret
    */
    throw "TODO: reconstruct 0x2c92f20";
}
// XP2 pending 0x2c92fa0
bool GameCore::Exports::TradeManager::CanStartRouteWithResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x2c92fa0: push   rbp
    0x2c92fa1: push   r15
    0x2c92fa3: push   r14
    0x2c92fa5: push   r13
    0x2c92fa7: push   r12
    0x2c92fa9: push   rbx
    0x2c92faa: sub    rsp,0x28
    0x2c92fae: mov    r14d,r9d
    0x2c92fb1: mov    r15d,r8d
    0x2c92fb4: mov    ebx,ecx
    0x2c92fb6: mov    rbp,rdi
    0x2c92fb9: lea    r12,[rsp+0x20]
    0x2c92fbe: mov    rdi,r12
    0x2c92fc1: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c92fc6: lea    r13,[rsp+0x18]
    0x2c92fcb: mov    rdi,r13
    0x2c92fce: mov    esi,ebx
    0x2c92fd0: mov    edx,r15d
    0x2c92fd3: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c92fd8: mov    rbx,QWORD PTR [rbp+0x8]
    0x2c92fdc: lea    r15,[rsp+0x10]
    0x2c92fe1: mov    rdi,r15
    0x2c92fe4: mov    rsi,r12
    0x2c92fe7: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c92fec: lea    rbp,[rsp+0x8]
    0x2c92ff1: mov    rdi,rbp
    0x2c92ff4: mov    rsi,r13
    0x2c92ff7: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c92ffc: mov    rdi,rbx
    0x2c92fff: mov    rsi,r15
    0x2c93002: mov    rdx,rbp
    0x2c93005: mov    ecx,r14d
    0x2c93008: call   1e338c0 <GameCore::Trade::Manager::CanStartRouteWithResource(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::ResourceTypes)@plt>
    0x2c9300d: add    rsp,0x28
    0x2c93011: pop    rbx
    0x2c93012: pop    r12
    0x2c93014: pop    r13
    0x2c93016: pop    r14
    0x2c93018: pop    r15
    0x2c9301a: pop    rbp
    0x2c9301b: ret
    */
    throw "TODO: reconstruct 0x2c92fa0";
}
// XP2 pending 0x2c93020
GameCore::FixedPoint GameCore::Exports::TradeManager::CalculateOriginYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x2c93020: push   rbp
    0x2c93021: push   r15
    0x2c93023: push   r14
    0x2c93025: push   r13
    0x2c93027: push   r12
    0x2c93029: push   rbx
    0x2c9302a: sub    rsp,0x28
    0x2c9302e: mov    r15d,r9d
    0x2c93031: mov    ebp,r8d
    0x2c93034: mov    r12,rsi
    0x2c93037: mov    rbx,rdi
    0x2c9303a: lea    r13,[rsp+0x20]
    0x2c9303f: mov    rdi,r13
    0x2c93042: mov    esi,edx
    0x2c93044: mov    edx,ecx
    0x2c93046: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9304b: lea    r14,[rsp+0x18]
    0x2c93050: mov    rdi,r14
    0x2c93053: mov    esi,ebp
    0x2c93055: mov    edx,r15d
    0x2c93058: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9305d: mov    rbp,QWORD PTR [r12+0x8]
    0x2c93062: lea    r15,[rsp+0x10]
    0x2c93067: mov    rdi,r15
    0x2c9306a: mov    rsi,r13
    0x2c9306d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93072: lea    r12,[rsp+0x8]
    0x2c93077: mov    rdi,r12
    0x2c9307a: mov    rsi,r14
    0x2c9307d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93082: mov    rdi,rbx
    0x2c93085: mov    rsi,rbp
    0x2c93088: mov    rdx,r15
    0x2c9308b: mov    rcx,r12
    0x2c9308e: mov    r8d,DWORD PTR [rsp+0x60]
    0x2c93093: call   1f0dbd0 <GameCore::Trade::Manager::CalculateOriginYieldFromPotentialRoute(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2c93098: mov    rax,rbx
    0x2c9309b: add    rsp,0x28
    0x2c9309f: pop    rbx
    0x2c930a0: pop    r12
    0x2c930a2: pop    r13
    0x2c930a4: pop    r14
    0x2c930a6: pop    r15
    0x2c930a8: pop    rbp
    0x2c930a9: ret
    */
    throw "TODO: reconstruct 0x2c93020";
}
// XP2 pending 0x2c930b0
GameCore::FixedPoint GameCore::Exports::TradeManager::CalculateDestinationYieldFromPotentialRoute(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x2c930b0: push   rbp
    0x2c930b1: push   r15
    0x2c930b3: push   r14
    0x2c930b5: push   r13
    0x2c930b7: push   r12
    0x2c930b9: push   rbx
    0x2c930ba: sub    rsp,0x28
    0x2c930be: mov    r15d,r9d
    0x2c930c1: mov    ebp,r8d
    0x2c930c4: mov    r12,rsi
    0x2c930c7: mov    rbx,rdi
    0x2c930ca: lea    r13,[rsp+0x20]
    0x2c930cf: mov    rdi,r13
    0x2c930d2: mov    esi,edx
    0x2c930d4: mov    edx,ecx
    0x2c930d6: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c930db: lea    r14,[rsp+0x18]
    0x2c930e0: mov    rdi,r14
    0x2c930e3: mov    esi,ebp
    0x2c930e5: mov    edx,r15d
    0x2c930e8: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c930ed: mov    rbp,QWORD PTR [r12+0x8]
    0x2c930f2: lea    r15,[rsp+0x10]
    0x2c930f7: mov    rdi,r15
    0x2c930fa: mov    rsi,r13
    0x2c930fd: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93102: lea    r12,[rsp+0x8]
    0x2c93107: mov    rdi,r12
    0x2c9310a: mov    rsi,r14
    0x2c9310d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93112: mov    rdi,rbx
    0x2c93115: mov    rsi,rbp
    0x2c93118: mov    rdx,r15
    0x2c9311b: mov    rcx,r12
    0x2c9311e: mov    r8d,DWORD PTR [rsp+0x60]
    0x2c93123: call   1f2c120 <GameCore::Trade::Manager::CalculateDestinationYieldFromPotentialRoute(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2c93128: mov    rax,rbx
    0x2c9312b: add    rsp,0x28
    0x2c9312f: pop    rbx
    0x2c93130: pop    r12
    0x2c93132: pop    r13
    0x2c93134: pop    r14
    0x2c93136: pop    r15
    0x2c93138: pop    rbp
    0x2c93139: ret
    */
    throw "TODO: reconstruct 0x2c930b0";
}
// XP2 pending 0x2c93140
GameCore::FixedPoint GameCore::Exports::TradeManager::CalculateOriginYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x2c93140: push   rbp
    0x2c93141: push   r15
    0x2c93143: push   r14
    0x2c93145: push   r13
    0x2c93147: push   r12
    0x2c93149: push   rbx
    0x2c9314a: sub    rsp,0x28
    0x2c9314e: mov    r12d,r9d
    0x2c93151: mov    ebp,r8d
    0x2c93154: mov    r13,rsi
    0x2c93157: mov    rbx,rdi
    0x2c9315a: lea    r14,[rsp+0x20]
    0x2c9315f: mov    rdi,r14
    0x2c93162: mov    esi,edx
    0x2c93164: mov    edx,ecx
    0x2c93166: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9316b: lea    r15,[rsp+0x18]
    0x2c93170: mov    rdi,r15
    0x2c93173: mov    esi,ebp
    0x2c93175: mov    edx,r12d
    0x2c93178: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9317d: mov    rbp,QWORD PTR [r13+0x8]
    0x2c93181: lea    r12,[rsp+0x10]
    0x2c93186: mov    rdi,r12
    0x2c93189: mov    rsi,r14
    0x2c9318c: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93191: lea    r14,[rsp+0x8]
    0x2c93196: mov    rdi,r14
    0x2c93199: mov    rsi,r15
    0x2c9319c: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c931a1: mov    rdi,rbx
    0x2c931a4: mov    rsi,rbp
    0x2c931a7: mov    rdx,r12
    0x2c931aa: mov    rcx,r14
    0x2c931ad: mov    r8d,DWORD PTR [rsp+0x60]
    0x2c931b2: mov    r9d,DWORD PTR [rsp+0x68]
    0x2c931b7: call   1e0cf40 <GameCore::Trade::Manager::CalculateOriginYieldFromAttachingResource(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes, GameCore::ResourceTypes) const@plt>
    0x2c931bc: mov    rax,rbx
    0x2c931bf: add    rsp,0x28
    0x2c931c3: pop    rbx
    0x2c931c4: pop    r12
    0x2c931c6: pop    r13
    0x2c931c8: pop    r14
    0x2c931ca: pop    r15
    0x2c931cc: pop    rbp
    0x2c931cd: ret
    */
    throw "TODO: reconstruct 0x2c93140";
}
// XP2 pending 0x2c931d0
GameCore::FixedPoint GameCore::Exports::TradeManager::CalculateDestinationYieldFromAttachingResource(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x2c931d0: push   rbp
    0x2c931d1: push   r15
    0x2c931d3: push   r14
    0x2c931d5: push   r13
    0x2c931d7: push   r12
    0x2c931d9: push   rbx
    0x2c931da: sub    rsp,0x28
    0x2c931de: mov    r12d,r9d
    0x2c931e1: mov    ebp,r8d
    0x2c931e4: mov    r13,rsi
    0x2c931e7: mov    rbx,rdi
    0x2c931ea: lea    r14,[rsp+0x20]
    0x2c931ef: mov    rdi,r14
    0x2c931f2: mov    esi,edx
    0x2c931f4: mov    edx,ecx
    0x2c931f6: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c931fb: lea    r15,[rsp+0x18]
    0x2c93200: mov    rdi,r15
    0x2c93203: mov    esi,ebp
    0x2c93205: mov    edx,r12d
    0x2c93208: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9320d: mov    rbp,QWORD PTR [r13+0x8]
    0x2c93211: lea    r12,[rsp+0x10]
    0x2c93216: mov    rdi,r12
    0x2c93219: mov    rsi,r14
    0x2c9321c: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93221: lea    r14,[rsp+0x8]
    0x2c93226: mov    rdi,r14
    0x2c93229: mov    rsi,r15
    0x2c9322c: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93231: mov    rdi,rbx
    0x2c93234: mov    rsi,rbp
    0x2c93237: mov    rdx,r12
    0x2c9323a: mov    rcx,r14
    0x2c9323d: mov    r8d,DWORD PTR [rsp+0x60]
    0x2c93242: mov    r9d,DWORD PTR [rsp+0x68]
    0x2c93247: call   1e0c8c0 <GameCore::Trade::Manager::CalculateDestinationYieldFromAttachingResource(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes, GameCore::ResourceTypes) const@plt>
    0x2c9324c: mov    rax,rbx
    0x2c9324f: add    rsp,0x28
    0x2c93253: pop    rbx
    0x2c93254: pop    r12
    0x2c93256: pop    r13
    0x2c93258: pop    r14
    0x2c9325a: pop    r15
    0x2c9325c: pop    rbp
    0x2c9325d: ret
    */
    throw "TODO: reconstruct 0x2c931d0";
}
// XP2 pending 0x2c93260
GameCore::FixedPoint GameCore::Exports::TradeManager::CalculateOriginYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x2c93260: push   rbp
    0x2c93261: push   r15
    0x2c93263: push   r14
    0x2c93265: push   r13
    0x2c93267: push   r12
    0x2c93269: push   rbx
    0x2c9326a: sub    rsp,0x28
    0x2c9326e: mov    r15d,r9d
    0x2c93271: mov    ebp,r8d
    0x2c93274: mov    r12,rsi
    0x2c93277: mov    rbx,rdi
    0x2c9327a: lea    r13,[rsp+0x20]
    0x2c9327f: mov    rdi,r13
    0x2c93282: mov    esi,edx
    0x2c93284: mov    edx,ecx
    0x2c93286: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9328b: lea    r14,[rsp+0x18]
    0x2c93290: mov    rdi,r14
    0x2c93293: mov    esi,ebp
    0x2c93295: mov    edx,r15d
    0x2c93298: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9329d: mov    rbp,QWORD PTR [r12+0x8]
    0x2c932a2: lea    r15,[rsp+0x10]
    0x2c932a7: mov    rdi,r15
    0x2c932aa: mov    rsi,r13
    0x2c932ad: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c932b2: lea    r12,[rsp+0x8]
    0x2c932b7: mov    rdi,r12
    0x2c932ba: mov    rsi,r14
    0x2c932bd: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c932c2: mov    rdi,rbx
    0x2c932c5: mov    rsi,rbp
    0x2c932c8: mov    rdx,r15
    0x2c932cb: mov    rcx,r12
    0x2c932ce: mov    r8d,DWORD PTR [rsp+0x60]
    0x2c932d3: call   1e05a70 <GameCore::Trade::Manager::CalculateOriginYieldFromPath(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2c932d8: mov    rax,rbx
    0x2c932db: add    rsp,0x28
    0x2c932df: pop    rbx
    0x2c932e0: pop    r12
    0x2c932e2: pop    r13
    0x2c932e4: pop    r14
    0x2c932e6: pop    r15
    0x2c932e8: pop    rbp
    0x2c932e9: ret
    */
    throw "TODO: reconstruct 0x2c93260";
}
// XP2 pending 0x2c932f0
GameCore::FixedPoint GameCore::Exports::TradeManager::CalculateDestinationYieldFromPath(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x2c932f0: push   rbp
    0x2c932f1: push   r15
    0x2c932f3: push   r14
    0x2c932f5: push   r13
    0x2c932f7: push   r12
    0x2c932f9: push   rbx
    0x2c932fa: sub    rsp,0x28
    0x2c932fe: mov    r15d,r9d
    0x2c93301: mov    ebp,r8d
    0x2c93304: mov    r12,rsi
    0x2c93307: mov    rbx,rdi
    0x2c9330a: lea    r13,[rsp+0x20]
    0x2c9330f: mov    rdi,r13
    0x2c93312: mov    esi,edx
    0x2c93314: mov    edx,ecx
    0x2c93316: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9331b: lea    r14,[rsp+0x18]
    0x2c93320: mov    rdi,r14
    0x2c93323: mov    esi,ebp
    0x2c93325: mov    edx,r15d
    0x2c93328: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9332d: mov    rbp,QWORD PTR [r12+0x8]
    0x2c93332: lea    r15,[rsp+0x10]
    0x2c93337: mov    rdi,r15
    0x2c9333a: mov    rsi,r13
    0x2c9333d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93342: lea    r12,[rsp+0x8]
    0x2c93347: mov    rdi,r12
    0x2c9334a: mov    rsi,r14
    0x2c9334d: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93352: mov    rdi,rbx
    0x2c93355: mov    rsi,rbp
    0x2c93358: mov    rdx,r15
    0x2c9335b: mov    rcx,r12
    0x2c9335e: mov    r8d,DWORD PTR [rsp+0x60]
    0x2c93363: call   1f55730 <GameCore::Trade::Manager::CalculateDestinationYieldFromPath(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2c93368: mov    rax,rbx
    0x2c9336b: add    rsp,0x28
    0x2c9336f: pop    rbx
    0x2c93370: pop    r12
    0x2c93372: pop    r13
    0x2c93374: pop    r14
    0x2c93376: pop    r15
    0x2c93378: pop    rbp
    0x2c93379: ret
    */
    throw "TODO: reconstruct 0x2c932f0";
}
// XP2 pending 0x2c93380
GameCore::FixedPoint GameCore::Exports::TradeManager::CalculateOriginYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x2c93380: push   rbp
    0x2c93381: push   r15
    0x2c93383: push   r14
    0x2c93385: push   r13
    0x2c93387: push   r12
    0x2c93389: push   rbx
    0x2c9338a: sub    rsp,0x28
    0x2c9338e: mov    r12d,r9d
    0x2c93391: mov    ebp,r8d
    0x2c93394: mov    rbx,rsi
    0x2c93397: mov    r13,rdi
    0x2c9339a: lea    r14,[rsp+0x20]
    0x2c9339f: mov    rdi,r14
    0x2c933a2: mov    esi,edx
    0x2c933a4: mov    edx,ecx
    0x2c933a6: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c933ab: lea    r15,[rsp+0x18]
    0x2c933b0: mov    rdi,r15
    0x2c933b3: mov    esi,ebp
    0x2c933b5: mov    edx,r12d
    0x2c933b8: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c933bd: mov    rbx,QWORD PTR [rbx+0x8]
    0x2c933c1: lea    r12,[rsp+0x10]
    0x2c933c6: mov    rdi,r12
    0x2c933c9: mov    rsi,r14
    0x2c933cc: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c933d1: lea    rbp,[rsp+0x8]
    0x2c933d6: mov    rdi,rbp
    0x2c933d9: mov    rsi,r15
    0x2c933dc: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c933e1: mov    DWORD PTR [rsp],0x1
    0x2c933e8: mov    rdi,r13
    0x2c933eb: mov    rsi,rbx
    0x2c933ee: mov    rdx,r12
    0x2c933f1: mov    rcx,rbp
    0x2c933f4: mov    r8d,DWORD PTR [rsp+0x60]
    0x2c933f9: mov    r9d,DWORD PTR [rsp+0x68]
    0x2c933fe: call   1f7a920 <GameCore::Trade::Manager::CalculateOriginYieldFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes, GameCore::ResourceTypes, bool)@plt>
    0x2c93403: mov    rax,r13
    0x2c93406: add    rsp,0x28
    0x2c9340a: pop    rbx
    0x2c9340b: pop    r12
    0x2c9340d: pop    r13
    0x2c9340f: pop    r14
    0x2c93411: pop    r15
    0x2c93413: pop    rbp
    0x2c93414: ret
    */
    throw "TODO: reconstruct 0x2c93380";
}
// XP2 pending 0x2c93420
GameCore::FixedPoint GameCore::Exports::TradeManager::CalculateDestinationYieldFromModifiers(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::PlayerTypes destinationCityPlayer, int destinationCityID, GameCore::YieldTypes yieldType, GameCore::ResourceTypes resourceType) const {
    /* XP2 assembly
    0x2c93420: push   rbp
    0x2c93421: push   r15
    0x2c93423: push   r14
    0x2c93425: push   r13
    0x2c93427: push   r12
    0x2c93429: push   rbx
    0x2c9342a: sub    rsp,0x28
    0x2c9342e: mov    r12d,r9d
    0x2c93431: mov    ebp,r8d
    0x2c93434: mov    rbx,rsi
    0x2c93437: mov    r13,rdi
    0x2c9343a: lea    r14,[rsp+0x20]
    0x2c9343f: mov    rdi,r14
    0x2c93442: mov    esi,edx
    0x2c93444: mov    edx,ecx
    0x2c93446: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9344b: lea    r15,[rsp+0x18]
    0x2c93450: mov    rdi,r15
    0x2c93453: mov    esi,ebp
    0x2c93455: mov    edx,r12d
    0x2c93458: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c9345d: mov    rbx,QWORD PTR [rbx+0x8]
    0x2c93461: lea    r12,[rsp+0x10]
    0x2c93466: mov    rdi,r12
    0x2c93469: mov    rsi,r14
    0x2c9346c: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93471: lea    rbp,[rsp+0x8]
    0x2c93476: mov    rdi,rbp
    0x2c93479: mov    rsi,r15
    0x2c9347c: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93481: mov    DWORD PTR [rsp],0x1
    0x2c93488: mov    rdi,r13
    0x2c9348b: mov    rsi,rbx
    0x2c9348e: mov    rdx,r12
    0x2c93491: mov    rcx,rbp
    0x2c93494: mov    r8d,DWORD PTR [rsp+0x60]
    0x2c93499: mov    r9d,DWORD PTR [rsp+0x68]
    0x2c9349e: call   1ee0ba0 <GameCore::Trade::Manager::CalculateDestinationYieldFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, GameCore::YieldTypes, GameCore::ResourceTypes, bool)@plt>
    0x2c934a3: mov    rax,r13
    0x2c934a6: add    rsp,0x28
    0x2c934aa: pop    rbx
    0x2c934ab: pop    r12
    0x2c934ad: pop    r13
    0x2c934af: pop    r14
    0x2c934b1: pop    r15
    0x2c934b3: pop    rbp
    0x2c934b4: ret
    */
    throw "TODO: reconstruct 0x2c93420";
}
// XP2 pending 0x2c934c0
GameCore::FixedPoint GameCore::Exports::TradeManager::CalculateYieldFromOutgoingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x2c934c0: push   rbp
    0x2c934c1: push   r15
    0x2c934c3: push   r14
    0x2c934c5: push   r12
    0x2c934c7: push   rbx
    0x2c934c8: sub    rsp,0x10
    0x2c934cc: mov    r14d,r8d
    0x2c934cf: mov    rbx,rsi
    0x2c934d2: mov    rbp,rdi
    0x2c934d5: lea    r15,[rsp+0x8]
    0x2c934da: mov    rdi,r15
    0x2c934dd: mov    esi,edx
    0x2c934df: mov    edx,ecx
    0x2c934e1: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c934e6: mov    rbx,QWORD PTR [rbx+0x8]
    0x2c934ea: mov    r12,rsp
    0x2c934ed: mov    rdi,r12
    0x2c934f0: mov    rsi,r15
    0x2c934f3: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c934f8: mov    rdi,rbp
    0x2c934fb: mov    rsi,rbx
    0x2c934fe: mov    rdx,r12
    0x2c93501: mov    ecx,r14d
    0x2c93504: call   1f5c820 <GameCore::Trade::Manager::CalculateYieldFromOutgoingRoutes(GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2c93509: mov    rax,rbp
    0x2c9350c: add    rsp,0x10
    0x2c93510: pop    rbx
    0x2c93511: pop    r12
    0x2c93513: pop    r14
    0x2c93515: pop    r15
    0x2c93517: pop    rbp
    0x2c93518: ret
    */
    throw "TODO: reconstruct 0x2c934c0";
}
// XP2 pending 0x2c93520
GameCore::FixedPoint GameCore::Exports::TradeManager::CalculateYieldFromIncomingRoutes(GameCore::PlayerTypes originCityPlayer, int originCityID, GameCore::YieldTypes yieldType) const {
    /* XP2 assembly
    0x2c93520: push   rbp
    0x2c93521: push   r15
    0x2c93523: push   r14
    0x2c93525: push   r12
    0x2c93527: push   rbx
    0x2c93528: sub    rsp,0x10
    0x2c9352c: mov    r14d,r8d
    0x2c9352f: mov    rbx,rsi
    0x2c93532: mov    rbp,rdi
    0x2c93535: lea    r15,[rsp+0x8]
    0x2c9353a: mov    rdi,r15
    0x2c9353d: mov    esi,edx
    0x2c9353f: mov    edx,ecx
    0x2c93541: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2c93546: mov    rbx,QWORD PTR [rbx+0x8]
    0x2c9354a: mov    r12,rsp
    0x2c9354d: mov    rdi,r12
    0x2c93550: mov    rsi,r15
    0x2c93553: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2c93558: mov    rdi,rbp
    0x2c9355b: mov    rsi,rbx
    0x2c9355e: mov    rdx,r12
    0x2c93561: mov    ecx,r14d
    0x2c93564: call   1eafe90 <GameCore::Trade::Manager::CalculateYieldFromIncomingRoutes(GameCore::Player::CityID, GameCore::YieldTypes) const@plt>
    0x2c93569: mov    rax,rbp
    0x2c9356c: add    rsp,0x10
    0x2c93570: pop    rbx
    0x2c93571: pop    r12
    0x2c93573: pop    r14
    0x2c93575: pop    r15
    0x2c93577: pop    rbp
    0x2c93578: ret
    */
    throw "TODO: reconstruct 0x2c93520";
}
// XP2 pending 0x2c93580
bool GameCore::Exports::TradeManager::HasActiveRoute(GameCore::PlotCoord plotLocation) const {
    /* XP2 assembly
    0x2c93580: push   r14
    0x2c93582: push   rbx
    0x2c93583: push   rax
    0x2c93584: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c93588: mov    r14,rsp
    0x2c9358b: mov    rdi,r14
    0x2c9358e: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c93593: mov    rdi,rbx
    0x2c93596: mov    rsi,r14
    0x2c93599: call   1e61180 <GameCore::Trade::Manager::HasActiveRoute(GameCore::PlotCoord) const@plt>
    0x2c9359e: add    rsp,0x8
    0x2c935a2: pop    rbx
    0x2c935a3: pop    r14
    0x2c935a5: ret
    */
    throw "TODO: reconstruct 0x2c93580";
}
// XP2 pending 0x2c935b0
uint64 GameCore::Exports::TradeManager::GetPlotRouteConnectivity(GameCore::PlotCoord plotLocation) const {
    /* XP2 assembly
    0x2c935b0: push   r14
    0x2c935b2: push   rbx
    0x2c935b3: push   rax
    0x2c935b4: mov    rbx,QWORD PTR [rdi+0x8]
    0x2c935b8: mov    r14,rsp
    0x2c935bb: mov    rdi,r14
    0x2c935be: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2c935c3: mov    rdi,rbx
    0x2c935c6: mov    rsi,r14
    0x2c935c9: call   1e62be0 <GameCore::Trade::Manager::GetPlotRouteConnectivity(GameCore::PlotCoord) const@plt>
    0x2c935ce: add    rsp,0x8
    0x2c935d2: pop    rbx
    0x2c935d3: pop    r14
    0x2c935d5: ret
    */
    throw "TODO: reconstruct 0x2c935b0";
}
// XP2 pending 0x2c935e0
void GameCore::Exports::TradeManager::FillCache(GameCore::TradeManager::Reflection::Constants1 * pkData) const {
    /* XP2 assembly
    0x2c935e0: ret
    */
    throw "TODO: reconstruct 0x2c935e0";
}
// XP2 pending 0x2c935f0
void GameCore::Exports::TradeManager::FillCache(GameCore::TradeManager::Reflection::Variants1 * pkData, bool bOnlyChanged) const {
    /* XP2 assembly
    0x2c935f0: ret
    */
    throw "TODO: reconstruct 0x2c935f0";
}
// XP2 pending 0x2c92f10
void GameCore::Exports::TradeManager::Destroy() {
    /* XP2 assembly
    0x2c92f10: jmp    1ebd4e0 <GameCore::Exports::TradeManager::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c92f10";
}
// XP2 pending 0x2c93640
unsigned int GameCore::Exports::TradeManager::IncrementReference() {
    /* XP2 assembly
    0x2c93640: mov    eax,DWORD PTR [rdi+0x10]
    0x2c93643: add    eax,0x1
    0x2c93646: mov    DWORD PTR [rdi+0x10],eax
    0x2c93649: ret
    */
    throw "TODO: reconstruct 0x2c93640";
}
// XP2 pending 0x2c93650
unsigned int GameCore::Exports::TradeManager::DecrementReference() {
    /* XP2 assembly
    0x2c93650: mov    eax,DWORD PTR [rdi+0x10]
    0x2c93653: cmp    eax,0x1
    0x2c93656: jne    2c93665
    0x2c93658: push   rax
    0x2c93659: call   1e4a710 <GameCore::Exports::TradeManager::operator delete(void*)@plt>
    0x2c9365e: xor    eax,eax
    0x2c93660: add    rsp,0x8
    0x2c93664: ret
    0x2c93665: add    eax,0xffffffff
    0x2c93668: mov    DWORD PTR [rdi+0x10],eax
    0x2c9366b: ret
    */
    throw "TODO: reconstruct 0x2c93650";
}
// XP2 pending 0x2c92e50
void GameCore::Exports::TradeManager::operator delete(void * p) {
    /* XP2 assembly
    0x2c92e50: push   rax
    0x2c92e51: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c92e56: pop    rax
    0x2c92e57: ret
    0x2c92e58: mov    rdi,rax
    0x2c92e5b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c92e50";
}
// XP2 pending 0x2c92e60
void * GameCore::Exports::TradeManager::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c92e60: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c92e60";
}
#endif // XP2 scaffold
