
#if 0 // XP2 scaffold
// GameCore::Exports::MapTerrainManager
// XP2 pending 0x2c8bd40
GameCore::Exports::MapTerrainManager::MapTerrainManager(const GameCore::Map::Terrain::Manager * pkMapTerrainManager) {
    /* XP2 assembly
    0x2c8bd40: push   r14
    0x2c8bd42: push   rbx
    0x2c8bd43: push   rax
    0x2c8bd44: mov    r14,rsi
    0x2c8bd47: mov    rbx,rdi
    0x2c8bd4a: call   1f70630 <GameCore::Interfaces::IMapTerrainManager1::IMapTerrainManager1()@plt>
    0x2c8bd4f: mov    rax,QWORD PTR [rip+0xe885e2]        # 3b14338 <vtable for GameCore::Exports::MapTerrainManager+0x25b58>
    0x2c8bd56: add    rax,0x10
    0x2c8bd5a: mov    QWORD PTR [rbx],rax
    0x2c8bd5d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8bd61: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8bd69: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8bd70: add    rsp,0x8
    0x2c8bd74: pop    rbx
    0x2c8bd75: pop    r14
    0x2c8bd77: ret
    */
    throw "TODO: reconstruct 0x2c8bd40";
}
// XP2 pending 0x2c8bd80
GameCore::Exports::MapTerrainManager::MapTerrainManager(const GameCore::Cache::Map::Terrain::Manager * pkMapTerrainManager) {
    /* XP2 assembly
    0x2c8bd80: push   r14
    0x2c8bd82: push   rbx
    0x2c8bd83: push   rax
    0x2c8bd84: mov    r14,rsi
    0x2c8bd87: mov    rbx,rdi
    0x2c8bd8a: call   1f70630 <GameCore::Interfaces::IMapTerrainManager1::IMapTerrainManager1()@plt>
    0x2c8bd8f: mov    rax,QWORD PTR [rip+0xe885a2]        # 3b14338 <vtable for GameCore::Exports::MapTerrainManager+0x25b58>
    0x2c8bd96: add    rax,0x10
    0x2c8bd9a: mov    QWORD PTR [rbx],rax
    0x2c8bd9d: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8bda5: mov    QWORD PTR [rbx+0x10],r14
    0x2c8bda9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8bdb0: add    rsp,0x8
    0x2c8bdb4: pop    rbx
    0x2c8bdb5: pop    r14
    0x2c8bdb7: ret
    */
    throw "TODO: reconstruct 0x2c8bd80";
}
// XP2 pending 0x2c8bdc0
GameCore::Exports::MapTerrainManager::~MapTerrainManager() {
    /* XP2 assembly
    0x2c8bdc0: ret
    */
    throw "TODO: reconstruct 0x2c8bdc0";
}
// XP2 pending 0x2c8bdd0
void * GameCore::Exports::MapTerrainManager::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8bdd0: push   r15
    0x2c8bdd2: push   r14
    0x2c8bdd4: push   rbx
    0x2c8bdd5: mov    r15,rdx
    0x2c8bdd8: mov    rbx,rsi
    0x2c8bddb: mov    r14,rdi
    0x2c8bdde: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8bde3: mov    rcx,rdx
    0x2c8bde6: mov    rdi,rbx
    0x2c8bde9: mov    rsi,r15
    0x2c8bdec: mov    rdx,rax
    0x2c8bdef: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8bdf4: test   al,al
    0x2c8bdf6: jne    2c8be12
    0x2c8bdf8: call   1f361a0 <GameCore::Interfaces::IMapTerrainManager1::GetInterfaceId()@plt>
    0x2c8bdfd: mov    rcx,rdx
    0x2c8be00: mov    rdi,rbx
    0x2c8be03: mov    rsi,r15
    0x2c8be06: mov    rdx,rax
    0x2c8be09: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8be0e: test   al,al
    0x2c8be10: je     2c8be1c
    0x2c8be12: mov    rdi,r14
    0x2c8be15: call   1e12bf0 <GameCore::Exports::MapTerrainManager::IncrementReference()@plt>
    0x2c8be1a: jmp    2c8be1f
    0x2c8be1c: xor    r14d,r14d
    0x2c8be1f: mov    rax,r14
    0x2c8be22: pop    rbx
    0x2c8be23: pop    r14
    0x2c8be25: pop    r15
    0x2c8be27: ret
    */
    throw "TODO: reconstruct 0x2c8bdd0";
}
// XP2 pending 0x2c8be40
GameCore::CoastalLowlandTypes GameCore::Exports::MapTerrainManager::GetCoastalLowlandType(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8be40: push   rbx
    0x2c8be41: mov    ebx,esi
    0x2c8be43: mov    rax,rdi
    0x2c8be46: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8be4a: test   rdi,rdi
    0x2c8be4d: je     2c8be56
    0x2c8be4f: call   1ec9c80 <GameCore::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2c8be54: jmp    2c8be64
    0x2c8be56: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8be5a: test   rdi,rdi
    0x2c8be5d: je     2c8be6f
    0x2c8be5f: call   1f21b60 <GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2c8be64: mov    rdi,rax
    0x2c8be67: mov    esi,ebx
    0x2c8be69: pop    rbx
    0x2c8be6a: jmp    1f95fe0 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetCoastalLowlandType(int) const@plt>
    0x2c8be6f: mov    eax,0xffffffff
    0x2c8be74: pop    rbx
    0x2c8be75: ret
    */
    throw "TODO: reconstruct 0x2c8be40";
}
// XP2 pending 0x2c8be80
bool GameCore::Exports::MapTerrainManager::IsFlooded(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8be80: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8be84: test   rax,rax
    0x2c8be87: je     2c8be91
    0x2c8be89: mov    rdi,rax
    0x2c8be8c: jmp    1e94770 <GameCore::Map::Terrain::Manager::IsFlooded(int) const@plt>
    0x2c8be91: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8be95: test   rdi,rdi
    0x2c8be98: je     2c8be9f
    0x2c8be9a: jmp    1fa3760 <GameCore::Cache::Map::Terrain::Manager::IsFlooded(int) const@plt>
    0x2c8be9f: xor    eax,eax
    0x2c8bea1: ret
    */
    throw "TODO: reconstruct 0x2c8be80";
}
// XP2 pending 0x2c8beb0
bool GameCore::Exports::MapTerrainManager::IsSubmerged(int iPlotIndex) const {
    /* XP2 assembly
    0x2c8beb0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8beb4: test   rax,rax
    0x2c8beb7: je     2c8bec1
    0x2c8beb9: mov    rdi,rax
    0x2c8bebc: jmp    1f5d3e0 <GameCore::Map::Terrain::Manager::IsSubmerged(int) const@plt>
    0x2c8bec1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8bec5: test   rdi,rdi
    0x2c8bec8: je     2c8becf
    0x2c8beca: jmp    1f0d240 <GameCore::Cache::Map::Terrain::Manager::IsSubmerged(int) const@plt>
    0x2c8becf: xor    eax,eax
    0x2c8bed1: ret
    */
    throw "TODO: reconstruct 0x2c8beb0";
}
// XP2 pending 0x2c8bee0
bool GameCore::Exports::MapTerrainManager::GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const {
    /* XP2 assembly
    0x2c8bee0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8bee4: test   rax,rax
    0x2c8bee7: je     2c8bef1
    0x2c8bee9: mov    rdi,rax
    0x2c8beec: jmp    1ea36d0 <GameCore::Map::Terrain::Manager::FillCache(int, GameCore::Map::Reflection::CoastalLowLand1*) const@plt>
    0x2c8bef1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8bef5: test   rdi,rdi
    0x2c8bef8: je     2c8beff
    0x2c8befa: jmp    1eaa880 <GameCore::Cache::Map::Terrain::Manager::FillCache(int, GameCore::Map::Reflection::CoastalLowLand1*) const@plt>
    0x2c8beff: xor    eax,eax
    0x2c8bf01: ret
    */
    throw "TODO: reconstruct 0x2c8bee0";
}
// XP2 pending 0x2c8bf10
bool GameCore::Exports::MapTerrainManager::GetCoastalLowlandInfo(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLandProtection1 * pOut) const {
    /* XP2 assembly
    0x2c8bf10: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8bf14: test   rdi,rdi
    0x2c8bf17: je     2c8bf1e
    0x2c8bf19: jmp    1e6cda0 <GameCore::Cache::Map::Terrain::Manager::FillCache(int, GameCore::Map::Reflection::CoastalLowLandProtection1*) const@plt>
    0x2c8bf1e: xor    eax,eax
    0x2c8bf20: ret
    */
    throw "TODO: reconstruct 0x2c8bf10";
}
// XP2 pending 0x2c8bf30
void GameCore::Exports::MapTerrainManager::GetProtectedPlots(GameCore::Interfaces::IMapTerrainManager1::PlotArray & kPlots, const GameCore::Player::CityID & kCityID, GameCore::CoastalLowlandTypes eLowlandType) const {
    /* XP2 assembly
    0x2c8bf30: push   rbp
    0x2c8bf31: push   r15
    0x2c8bf33: push   r14
    0x2c8bf35: push   rbx
    0x2c8bf36: push   rax
    0x2c8bf37: mov    r14d,ecx
    0x2c8bf3a: mov    r15,rdx
    0x2c8bf3d: mov    rbp,rsi
    0x2c8bf40: mov    rbx,rdi
    0x2c8bf43: mov    rdi,QWORD PTR [rbx+0x8]
    0x2c8bf47: test   rdi,rdi
    0x2c8bf4a: je     2c8bf62
    0x2c8bf4c: call   1ec9c80 <GameCore::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2c8bf51: mov    rdi,rax
    0x2c8bf54: mov    rsi,rbp
    0x2c8bf57: mov    rdx,r15
    0x2c8bf5a: mov    ecx,r14d
    0x2c8bf5d: call   1ed0330 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetProtectedPlots(eastl::vector<int, eastl::allocator>&, GameCore::Player::CityID const&, GameCore::CoastalLowlandTypes) const@plt>
    0x2c8bf62: mov    rdi,QWORD PTR [rbx+0x10]
    0x2c8bf66: test   rdi,rdi
    0x2c8bf69: je     2c8bf8b
    0x2c8bf6b: call   1f21b60 <GameCore::Cache::Map::Terrain::Manager::GetCoastalLowlands() const@plt>
    0x2c8bf70: mov    rdi,rax
    0x2c8bf73: mov    rsi,rbp
    0x2c8bf76: mov    rdx,r15
    0x2c8bf79: mov    ecx,r14d
    0x2c8bf7c: add    rsp,0x8
    0x2c8bf80: pop    rbx
    0x2c8bf81: pop    r14
    0x2c8bf83: pop    r15
    0x2c8bf85: pop    rbp
    0x2c8bf86: jmp    1ed0330 <GameCore::Map::Terrain::CoastalLowlandDataModel::GetProtectedPlots(eastl::vector<int, eastl::allocator>&, GameCore::Player::CityID const&, GameCore::CoastalLowlandTypes) const@plt>
    0x2c8bf8b: add    rsp,0x8
    0x2c8bf8f: pop    rbx
    0x2c8bf90: pop    r14
    0x2c8bf92: pop    r15
    0x2c8bf94: pop    rbp
    0x2c8bf95: ret
    */
    throw "TODO: reconstruct 0x2c8bf30";
}
// XP2 pending 0x2c8be30
void GameCore::Exports::MapTerrainManager::Destroy() {
    /* XP2 assembly
    0x2c8be30: jmp    1e31cb0 <GameCore::Exports::MapTerrainManager::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8be30";
}
// XP2 pending 0x2c8bfc0
unsigned int GameCore::Exports::MapTerrainManager::IncrementReference() {
    /* XP2 assembly
    0x2c8bfc0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8bfc3: add    eax,0x1
    0x2c8bfc6: mov    DWORD PTR [rdi+0x18],eax
    0x2c8bfc9: ret
    */
    throw "TODO: reconstruct 0x2c8bfc0";
}
// XP2 pending 0x2c8bfd0
unsigned int GameCore::Exports::MapTerrainManager::DecrementReference() {
    /* XP2 assembly
    0x2c8bfd0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8bfd3: cmp    eax,0x1
    0x2c8bfd6: jne    2c8bfe5
    0x2c8bfd8: push   rax
    0x2c8bfd9: call   1e72e50 <GameCore::Exports::MapTerrainManager::operator delete(void*)@plt>
    0x2c8bfde: xor    eax,eax
    0x2c8bfe0: add    rsp,0x8
    0x2c8bfe4: ret
    0x2c8bfe5: add    eax,0xffffffff
    0x2c8bfe8: mov    DWORD PTR [rdi+0x18],eax
    0x2c8bfeb: ret
    */
    throw "TODO: reconstruct 0x2c8bfd0";
}
// XP2 pending 0x2c8bd20
void GameCore::Exports::MapTerrainManager::operator delete(void * p) {
    /* XP2 assembly
    0x2c8bd20: push   rax
    0x2c8bd21: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8bd26: pop    rax
    0x2c8bd27: ret
    0x2c8bd28: mov    rdi,rax
    0x2c8bd2b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8bd20";
}
// XP2 pending 0x2c8bd30
void * GameCore::Exports::MapTerrainManager::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8bd30: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8bd30";
}
#endif // XP2 scaffold
