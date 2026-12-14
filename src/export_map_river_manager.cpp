
#if 0 // XP2 scaffold
// GameCore::Exports::MapRiverManager
// XP2 pending 0x2c8b800
GameCore::Exports::MapRiverManager::MapRiverManager(const GameCore::Map::River::Manager * pkMapRiverManager) {
    /* XP2 assembly
    0x2c8b800: push   r14
    0x2c8b802: push   rbx
    0x2c8b803: push   rax
    0x2c8b804: mov    r14,rsi
    0x2c8b807: mov    rbx,rdi
    0x2c8b80a: call   1fabfc0 <GameCore::Interfaces::IMapRiverManager1::IMapRiverManager1()@plt>
    0x2c8b80f: mov    rax,QWORD PTR [rip+0xe858ea]        # 3b11100 <vtable for GameCore::Exports::MapRiverManager+0x22a50>
    0x2c8b816: add    rax,0x10
    0x2c8b81a: mov    QWORD PTR [rbx],rax
    0x2c8b81d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8b821: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8b829: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8b830: add    rsp,0x8
    0x2c8b834: pop    rbx
    0x2c8b835: pop    r14
    0x2c8b837: ret
    */
    throw "TODO: reconstruct 0x2c8b800";
}
// XP2 pending 0x2c8b840
GameCore::Exports::MapRiverManager::MapRiverManager(const GameCore::Cache::Map::River::Manager * pkMapRiverManager) {
    /* XP2 assembly
    0x2c8b840: push   r14
    0x2c8b842: push   rbx
    0x2c8b843: push   rax
    0x2c8b844: mov    r14,rsi
    0x2c8b847: mov    rbx,rdi
    0x2c8b84a: call   1fabfc0 <GameCore::Interfaces::IMapRiverManager1::IMapRiverManager1()@plt>
    0x2c8b84f: mov    rax,QWORD PTR [rip+0xe858aa]        # 3b11100 <vtable for GameCore::Exports::MapRiverManager+0x22a50>
    0x2c8b856: add    rax,0x10
    0x2c8b85a: mov    QWORD PTR [rbx],rax
    0x2c8b85d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8b865: mov    QWORD PTR [rbx+0x10],r14
    0x2c8b869: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8b870: add    rsp,0x8
    0x2c8b874: pop    rbx
    0x2c8b875: pop    r14
    0x2c8b877: ret
    */
    throw "TODO: reconstruct 0x2c8b840";
}
// XP2 pending 0x2c8b880
GameCore::Exports::MapRiverManager::~MapRiverManager() {
    /* XP2 assembly
    0x2c8b880: ret
    */
    throw "TODO: reconstruct 0x2c8b880";
}
// XP2 pending 0x2c8b890
void * GameCore::Exports::MapRiverManager::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8b890: push   r15
    0x2c8b892: push   r14
    0x2c8b894: push   rbx
    0x2c8b895: mov    r15,rdx
    0x2c8b898: mov    rbx,rsi
    0x2c8b89b: mov    r14,rdi
    0x2c8b89e: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8b8a3: mov    rcx,rdx
    0x2c8b8a6: mov    rdi,rbx
    0x2c8b8a9: mov    rsi,r15
    0x2c8b8ac: mov    rdx,rax
    0x2c8b8af: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8b8b4: test   al,al
    0x2c8b8b6: jne    2c8b8d2
    0x2c8b8b8: call   1fa34b0 <GameCore::Interfaces::IMapRiverManager1::GetInterfaceId()@plt>
    0x2c8b8bd: mov    rcx,rdx
    0x2c8b8c0: mov    rdi,rbx
    0x2c8b8c3: mov    rsi,r15
    0x2c8b8c6: mov    rdx,rax
    0x2c8b8c9: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8b8ce: test   al,al
    0x2c8b8d0: je     2c8b8dc
    0x2c8b8d2: mov    rdi,r14
    0x2c8b8d5: call   1e86840 <GameCore::Exports::MapRiverManager::IncrementReference()@plt>
    0x2c8b8da: jmp    2c8b8df
    0x2c8b8dc: xor    r14d,r14d
    0x2c8b8df: mov    rax,r14
    0x2c8b8e2: pop    rbx
    0x2c8b8e3: pop    r14
    0x2c8b8e5: pop    r15
    0x2c8b8e7: ret
    */
    throw "TODO: reconstruct 0x2c8b890";
}
// XP2 pending 0x2c8b900
uint GameCore::Exports::MapRiverManager::GetNumRivers() const {
    /* XP2 assembly
    0x2c8b900: push   rax
    0x2c8b901: mov    rax,rdi
    0x2c8b904: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b908: test   rdi,rdi
    0x2c8b90b: je     2c8b91b
    0x2c8b90d: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8b912: mov    rdi,rax
    0x2c8b915: pop    rax
    0x2c8b916: jmp    1f1a210 <GameCore::Map::River::RiverDataModel::GetNumRivers() const@plt>
    0x2c8b91b: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b91f: test   rdi,rdi
    0x2c8b922: je     2c8b933
    0x2c8b924: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8b929: mov    rcx,QWORD PTR [rax]
    0x2c8b92c: mov    rdi,rax
    0x2c8b92f: pop    rax
    0x2c8b930: jmp    QWORD PTR [rcx+0x10]
    0x2c8b933: xor    eax,eax
    0x2c8b935: pop    rcx
    0x2c8b936: ret
    */
    throw "TODO: reconstruct 0x2c8b900";
}
// XP2 pending 0x2c8b940
GameCore::NamedRiverTypes GameCore::Exports::MapRiverManager::GetRiverTypeAtIndex(uint uiIndex) const {
    /* XP2 assembly
    0x2c8b940: push   rbx
    0x2c8b941: mov    ebx,esi
    0x2c8b943: mov    rax,rdi
    0x2c8b946: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8b94a: test   rdi,rdi
    0x2c8b94d: je     2c8b95f
    0x2c8b94f: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8b954: mov    rdi,rax
    0x2c8b957: mov    esi,ebx
    0x2c8b959: pop    rbx
    0x2c8b95a: jmp    1f0a190 <GameCore::Map::River::RiverDataModel::GetRiverTypeAtIndex(unsigned int) const@plt>
    0x2c8b95f: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8b963: test   rdi,rdi
    0x2c8b966: je     2c8b97c
    0x2c8b968: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8b96d: mov    rcx,QWORD PTR [rax]
    0x2c8b970: mov    rcx,QWORD PTR [rcx+0x18]
    0x2c8b974: mov    rdi,rax
    0x2c8b977: mov    esi,ebx
    0x2c8b979: pop    rbx
    0x2c8b97a: jmp    rcx
    0x2c8b97c: mov    eax,0xffffffff
    0x2c8b981: pop    rbx
    0x2c8b982: ret
    */
    throw "TODO: reconstruct 0x2c8b940";
}
// XP2 pending 0x2c8b990
GameCore::Interfaces::NamedRiverTypesVector GameCore::Exports::MapRiverManager::GetRiverTypes(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8b990: push   rbp
    0x2c8b991: push   rbx
    0x2c8b992: push   rax
    0x2c8b993: mov    ebp,edx
    0x2c8b995: mov    rbx,rdi
    0x2c8b998: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c8b99c: test   rdi,rdi
    0x2c8b99f: je     2c8b9b5
    0x2c8b9a1: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8b9a6: mov    rdi,rbx
    0x2c8b9a9: mov    rsi,rax
    0x2c8b9ac: mov    edx,ebp
    0x2c8b9ae: call   1e35ea0 <GameCore::Map::River::RiverDataModel::GetRiverTypes(int) const@plt>
    0x2c8b9b3: jmp    2c8b9db
    0x2c8b9b5: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c8b9b9: test   rdi,rdi
    0x2c8b9bc: je     2c8b9d3
    0x2c8b9be: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8b9c3: mov    rcx,QWORD PTR [rax]
    0x2c8b9c6: mov    rdi,rbx
    0x2c8b9c9: mov    rsi,rax
    0x2c8b9cc: mov    edx,ebp
    0x2c8b9ce: call   QWORD PTR [rcx+0x30]
    0x2c8b9d1: jmp    2c8b9db
    0x2c8b9d3: mov    rdi,rbx
    0x2c8b9d6: call   1f5b9f0 <eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>::vector()@plt>
    0x2c8b9db: mov    rax,rbx
    0x2c8b9de: add    rsp,0x8
    0x2c8b9e2: pop    rbx
    0x2c8b9e3: pop    rbp
    0x2c8b9e4: ret
    */
    throw "TODO: reconstruct 0x2c8b990";
}
// XP2 pending 0x2c8b9f0
Localization::String GameCore::Exports::MapRiverManager::GetRiverNameString(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8b9f0: push   rbp
    0x2c8b9f1: push   rbx
    0x2c8b9f2: push   rax
    0x2c8b9f3: mov    ebp,edx
    0x2c8b9f5: mov    rbx,rdi
    0x2c8b9f8: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c8b9fc: test   rdi,rdi
    0x2c8b9ff: je     2c8ba15
    0x2c8ba01: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8ba06: mov    rdi,rbx
    0x2c8ba09: mov    rsi,rax
    0x2c8ba0c: mov    edx,ebp
    0x2c8ba0e: call   1e3b540 <GameCore::Map::River::RiverDataModel::GetRiverNameString(int) const@plt>
    0x2c8ba13: jmp    2c8ba3b
    0x2c8ba15: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c8ba19: test   rdi,rdi
    0x2c8ba1c: je     2c8ba33
    0x2c8ba1e: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8ba23: mov    rcx,QWORD PTR [rax]
    0x2c8ba26: mov    rdi,rbx
    0x2c8ba29: mov    rsi,rax
    0x2c8ba2c: mov    edx,ebp
    0x2c8ba2e: call   QWORD PTR [rcx+0x48]
    0x2c8ba31: jmp    2c8ba3b
    0x2c8ba33: mov    rdi,rbx
    0x2c8ba36: call   1eeb740 <Localization::String::String()@plt>
    0x2c8ba3b: mov    rax,rbx
    0x2c8ba3e: add    rsp,0x8
    0x2c8ba42: pop    rbx
    0x2c8ba43: pop    rbp
    0x2c8ba44: ret
    */
    throw "TODO: reconstruct 0x2c8b9f0";
}
// XP2 pending 0x2c8ba50
Localization::String GameCore::Exports::MapRiverManager::GetRiverName(GameCore::NamedRiverTypes eRiver) const {
    /* XP2 assembly
    0x2c8ba50: push   rbp
    0x2c8ba51: push   rbx
    0x2c8ba52: push   rax
    0x2c8ba53: mov    ebp,edx
    0x2c8ba55: mov    rbx,rdi
    0x2c8ba58: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c8ba5c: test   rdi,rdi
    0x2c8ba5f: je     2c8ba75
    0x2c8ba61: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8ba66: mov    rdi,rbx
    0x2c8ba69: mov    rsi,rax
    0x2c8ba6c: mov    edx,ebp
    0x2c8ba6e: call   1e0e1c0 <GameCore::Map::River::RiverDataModel::GetRiverName(GameCore::NamedRiverTypes) const@plt>
    0x2c8ba73: jmp    2c8ba9b
    0x2c8ba75: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c8ba79: test   rdi,rdi
    0x2c8ba7c: je     2c8ba93
    0x2c8ba7e: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8ba83: mov    rcx,QWORD PTR [rax]
    0x2c8ba86: mov    rdi,rbx
    0x2c8ba89: mov    rsi,rax
    0x2c8ba8c: mov    edx,ebp
    0x2c8ba8e: call   QWORD PTR [rcx+0x50]
    0x2c8ba91: jmp    2c8ba9b
    0x2c8ba93: mov    rdi,rbx
    0x2c8ba96: call   1eeb740 <Localization::String::String()@plt>
    0x2c8ba9b: mov    rax,rbx
    0x2c8ba9e: add    rsp,0x8
    0x2c8baa2: pop    rbx
    0x2c8baa3: pop    rbp
    0x2c8baa4: ret
    */
    throw "TODO: reconstruct 0x2c8ba50";
}
// XP2 pending 0x2c8bab0
GameCore::PlotCoord GameCore::Exports::MapRiverManager::GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const {
    /* XP2 assembly
    0x2c8bab0: push   rbp
    0x2c8bab1: push   rbx
    0x2c8bab2: push   rax
    0x2c8bab3: mov    ebp,edx
    0x2c8bab5: mov    rbx,rdi
    0x2c8bab8: mov    rdi,QWORD PTR [rsi+0x8]
    0x2c8babc: test   rdi,rdi
    0x2c8babf: je     2c8bad5
    0x2c8bac1: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bac6: mov    rdi,rbx
    0x2c8bac9: mov    rsi,rax
    0x2c8bacc: mov    edx,ebp
    0x2c8bace: call   1fb6f70 <GameCore::Map::River::RiverDataModel::GetFloodplainLocation(GameCore::NamedRiverTypes) const@plt>
    0x2c8bad3: jmp    2c8bafb
    0x2c8bad5: mov    rdi,QWORD PTR [rsi+0x10]
    0x2c8bad9: test   rdi,rdi
    0x2c8badc: je     2c8baf3
    0x2c8bade: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bae3: mov    rcx,QWORD PTR [rax]
    0x2c8bae6: mov    rdi,rbx
    0x2c8bae9: mov    rsi,rax
    0x2c8baec: mov    edx,ebp
    0x2c8baee: call   QWORD PTR [rcx+0x70]
    0x2c8baf1: jmp    2c8bafb
    0x2c8baf3: mov    rdi,rbx
    0x2c8baf6: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2c8bafb: mov    rax,rbx
    0x2c8bafe: add    rsp,0x8
    0x2c8bb02: pop    rbx
    0x2c8bb03: pop    rbp
    0x2c8bb04: ret
    */
    throw "TODO: reconstruct 0x2c8bab0";
}
// XP2 pending 0x2c8bb10
int GameCore::Exports::MapRiverManager::GetNumFloodableRivers() const {
    /* XP2 assembly
    0x2c8bb10: push   rax
    0x2c8bb11: mov    rax,rdi
    0x2c8bb14: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8bb18: test   rdi,rdi
    0x2c8bb1b: je     2c8bb2b
    0x2c8bb1d: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bb22: mov    rdi,rax
    0x2c8bb25: pop    rax
    0x2c8bb26: jmp    1f55f70 <GameCore::Map::River::RiverDataModel::GetNumFloodableRivers() const@plt>
    0x2c8bb2b: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8bb2f: test   rdi,rdi
    0x2c8bb32: je     2c8bb46
    0x2c8bb34: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bb39: mov    rcx,QWORD PTR [rax]
    0x2c8bb3c: mov    rdi,rax
    0x2c8bb3f: pop    rax
    0x2c8bb40: jmp    QWORD PTR [rcx+0x88]
    0x2c8bb46: xor    eax,eax
    0x2c8bb48: pop    rcx
    0x2c8bb49: ret
    */
    throw "TODO: reconstruct 0x2c8bb10";
}
// XP2 pending 0x2c8bb50
int GameCore::Exports::MapRiverManager::GetNumFloods() const {
    /* XP2 assembly
    0x2c8bb50: push   rax
    0x2c8bb51: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8bb55: test   rax,rax
    0x2c8bb58: je     2c8bb63
    0x2c8bb5a: mov    rdi,rax
    0x2c8bb5d: pop    rax
    0x2c8bb5e: jmp    1eecf20 <GameCore::Map::River::Manager::GetNumFloods() const@plt>
    0x2c8bb63: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8bb67: test   rdi,rdi
    0x2c8bb6a: je     2c8bb7e
    0x2c8bb6c: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bb71: mov    rcx,QWORD PTR [rax]
    0x2c8bb74: mov    rdi,rax
    0x2c8bb77: pop    rax
    0x2c8bb78: jmp    QWORD PTR [rcx+0x90]
    0x2c8bb7e: xor    eax,eax
    0x2c8bb80: pop    rcx
    0x2c8bb81: ret
    */
    throw "TODO: reconstruct 0x2c8bb50";
}
// XP2 pending 0x2c8bb90
GameCore::NamedRiverTypes GameCore::Exports::MapRiverManager::GetRiverForFloodplain(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8bb90: push   rbx
    0x2c8bb91: mov    ebx,esi
    0x2c8bb93: mov    rax,rdi
    0x2c8bb96: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8bb9a: test   rdi,rdi
    0x2c8bb9d: je     2c8bbaf
    0x2c8bb9f: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bba4: mov    rdi,rax
    0x2c8bba7: mov    esi,ebx
    0x2c8bba9: pop    rbx
    0x2c8bbaa: jmp    1e2bf90 <GameCore::Map::River::RiverDataModel::GetRiverForFloodplain(int) const@plt>
    0x2c8bbaf: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8bbb3: test   rdi,rdi
    0x2c8bbb6: je     2c8bbcf
    0x2c8bbb8: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bbbd: mov    rcx,QWORD PTR [rax]
    0x2c8bbc0: mov    rcx,QWORD PTR [rcx+0x98]
    0x2c8bbc7: mov    rdi,rax
    0x2c8bbca: mov    esi,ebx
    0x2c8bbcc: pop    rbx
    0x2c8bbcd: jmp    rcx
    0x2c8bbcf: mov    eax,0xffffffff
    0x2c8bbd4: pop    rbx
    0x2c8bbd5: ret
    */
    throw "TODO: reconstruct 0x2c8bb90";
}
// XP2 pending 0x2c8bbe0
bool GameCore::Exports::MapRiverManager::CanBeFlooded(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8bbe0: push   rbx
    0x2c8bbe1: mov    ebx,esi
    0x2c8bbe3: mov    rax,rdi
    0x2c8bbe6: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8bbea: test   rdi,rdi
    0x2c8bbed: je     2c8bbff
    0x2c8bbef: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bbf4: mov    rdi,rax
    0x2c8bbf7: mov    esi,ebx
    0x2c8bbf9: pop    rbx
    0x2c8bbfa: jmp    1ead1b0 <GameCore::Map::River::RiverDataModel::CanBeFlooded(int) const@plt>
    0x2c8bbff: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8bc03: test   rdi,rdi
    0x2c8bc06: je     2c8bc1f
    0x2c8bc08: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bc0d: mov    rcx,QWORD PTR [rax]
    0x2c8bc10: mov    rcx,QWORD PTR [rcx+0xa0]
    0x2c8bc17: mov    rdi,rax
    0x2c8bc1a: mov    esi,ebx
    0x2c8bc1c: pop    rbx
    0x2c8bc1d: jmp    rcx
    0x2c8bc1f: xor    eax,eax
    0x2c8bc21: pop    rbx
    0x2c8bc22: ret
    */
    throw "TODO: reconstruct 0x2c8bbe0";
}
// XP2 pending 0x2c8bc30
bool GameCore::Exports::MapRiverManager::IsFlooded(int iPlotIndex, GameCore::Map::Reflection::RiverFlood1 * pkFloodInfo) const {
    /* XP2 assembly
    0x2c8bc30: push   rbp
    0x2c8bc31: push   rbx
    0x2c8bc32: push   rax
    0x2c8bc33: mov    rbx,rdx
    0x2c8bc36: mov    ebp,esi
    0x2c8bc38: mov    rax,rdi
    0x2c8bc3b: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8bc3f: test   rdi,rdi
    0x2c8bc42: je     2c8bc5c
    0x2c8bc44: call   1e69e90 <GameCore::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bc49: mov    rdi,rax
    0x2c8bc4c: mov    esi,ebp
    0x2c8bc4e: mov    rdx,rbx
    0x2c8bc51: add    rsp,0x8
    0x2c8bc55: pop    rbx
    0x2c8bc56: pop    rbp
    0x2c8bc57: jmp    1e07870 <GameCore::Map::River::RiverDataModel::IsFlooded(int, GameCore::Map::Reflection::RiverFlood1*) const@plt>
    0x2c8bc5c: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8bc60: test   rdi,rdi
    0x2c8bc63: je     2c8bc84
    0x2c8bc65: call   1f22e20 <GameCore::Cache::Map::River::Manager::GetRiverModel() const@plt>
    0x2c8bc6a: mov    rcx,QWORD PTR [rax]
    0x2c8bc6d: mov    rcx,QWORD PTR [rcx+0xa8]
    0x2c8bc74: mov    rdi,rax
    0x2c8bc77: mov    esi,ebp
    0x2c8bc79: mov    rdx,rbx
    0x2c8bc7c: add    rsp,0x8
    0x2c8bc80: pop    rbx
    0x2c8bc81: pop    rbp
    0x2c8bc82: jmp    rcx
    0x2c8bc84: xor    eax,eax
    0x2c8bc86: add    rsp,0x8
    0x2c8bc8a: pop    rbx
    0x2c8bc8b: pop    rbp
    0x2c8bc8c: ret
    */
    throw "TODO: reconstruct 0x2c8bc30";
}
// XP2 pending 0x2c8b8f0
void GameCore::Exports::MapRiverManager::Destroy() {
    /* XP2 assembly
    0x2c8b8f0: jmp    1e4f650 <GameCore::Exports::MapRiverManager::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8b8f0";
}
// XP2 pending 0x2c8bcb0
unsigned int GameCore::Exports::MapRiverManager::IncrementReference() {
    /* XP2 assembly
    0x2c8bcb0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8bcb3: add    eax,0x1
    0x2c8bcb6: mov    DWORD PTR [rdi+0x18],eax
    0x2c8bcb9: ret
    */
    throw "TODO: reconstruct 0x2c8bcb0";
}
// XP2 pending 0x2c8bcc0
unsigned int GameCore::Exports::MapRiverManager::DecrementReference() {
    /* XP2 assembly
    0x2c8bcc0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8bcc3: cmp    eax,0x1
    0x2c8bcc6: jne    2c8bcd5
    0x2c8bcc8: push   rax
    0x2c8bcc9: call   1ec05f0 <GameCore::Exports::MapRiverManager::operator delete(void*)@plt>
    0x2c8bcce: xor    eax,eax
    0x2c8bcd0: add    rsp,0x8
    0x2c8bcd4: ret
    0x2c8bcd5: add    eax,0xffffffff
    0x2c8bcd8: mov    DWORD PTR [rdi+0x18],eax
    0x2c8bcdb: ret
    */
    throw "TODO: reconstruct 0x2c8bcc0";
}
// XP2 pending 0x2c8b7e0
void GameCore::Exports::MapRiverManager::operator delete(void * p) {
    /* XP2 assembly
    0x2c8b7e0: push   rax
    0x2c8b7e1: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8b7e6: pop    rax
    0x2c8b7e7: ret
    0x2c8b7e8: mov    rdi,rax
    0x2c8b7eb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8b7e0";
}
// XP2 pending 0x2c8b7f0
void * GameCore::Exports::MapRiverManager::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8b7f0: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8b7f0";
}
#endif // XP2 scaffold
