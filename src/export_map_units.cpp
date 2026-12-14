
#if 0 // XP2 scaffold
// GameCore::Exports::MapUnits
// XP2 pending 0x2c8c050
GameCore::Exports::MapUnits::MapUnits(const GameCore::Map::UnitContainer * pkMapUnits) {
    /* XP2 assembly
    0x2c8c050: push   r14
    0x2c8c052: push   rbx
    0x2c8c053: push   rax
    0x2c8c054: mov    r14,rsi
    0x2c8c057: mov    rbx,rdi
    0x2c8c05a: call   1e11710 <GameCore::Interfaces::IMapUnits1::IMapUnits1()@plt>
    0x2c8c05f: mov    rax,QWORD PTR [rip+0xe86872]        # 3b128d8 <vtable for GameCore::Exports::MapUnits+0x24018>
    0x2c8c066: add    rax,0x10
    0x2c8c06a: mov    QWORD PTR [rbx],rax
    0x2c8c06d: mov    QWORD PTR [rbx+0x8],r14
    0x2c8c071: mov    QWORD PTR [rbx+0x10],0x0
    0x2c8c079: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8c080: add    rsp,0x8
    0x2c8c084: pop    rbx
    0x2c8c085: pop    r14
    0x2c8c087: ret
    */
    throw "TODO: reconstruct 0x2c8c050";
}
// XP2 pending 0x2c8c090
GameCore::Exports::MapUnits::MapUnits(const GameCore::Cache::Map::UnitContainer * pkMapUnits) {
    /* XP2 assembly
    0x2c8c090: push   r14
    0x2c8c092: push   rbx
    0x2c8c093: push   rax
    0x2c8c094: mov    r14,rsi
    0x2c8c097: mov    rbx,rdi
    0x2c8c09a: call   1e11710 <GameCore::Interfaces::IMapUnits1::IMapUnits1()@plt>
    0x2c8c09f: mov    rax,QWORD PTR [rip+0xe86832]        # 3b128d8 <vtable for GameCore::Exports::MapUnits+0x24018>
    0x2c8c0a6: add    rax,0x10
    0x2c8c0aa: mov    QWORD PTR [rbx],rax
    0x2c8c0ad: mov    QWORD PTR [rbx+0x8],0x0
    0x2c8c0b5: mov    QWORD PTR [rbx+0x10],r14
    0x2c8c0b9: mov    DWORD PTR [rbx+0x18],0x1
    0x2c8c0c0: add    rsp,0x8
    0x2c8c0c4: pop    rbx
    0x2c8c0c5: pop    r14
    0x2c8c0c7: ret
    */
    throw "TODO: reconstruct 0x2c8c090";
}
// XP2 pending 0x2c8c0d0
GameCore::Exports::MapUnits::~MapUnits() {
    /* XP2 assembly
    0x2c8c0d0: ret
    */
    throw "TODO: reconstruct 0x2c8c0d0";
}
// XP2 pending 0x2c8c0e0
void * GameCore::Exports::MapUnits::QueryInterface(Types::GUID guidInterface) {
    /* XP2 assembly
    0x2c8c0e0: push   r15
    0x2c8c0e2: push   r14
    0x2c8c0e4: push   rbx
    0x2c8c0e5: mov    r15,rdx
    0x2c8c0e8: mov    rbx,rsi
    0x2c8c0eb: mov    r14,rdi
    0x2c8c0ee: call   1e38c80 <GameCore::Interfaces::ICvUnknown::GetInterfaceId()@plt>
    0x2c8c0f3: mov    rcx,rdx
    0x2c8c0f6: mov    rdi,rbx
    0x2c8c0f9: mov    rsi,r15
    0x2c8c0fc: mov    rdx,rax
    0x2c8c0ff: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8c104: test   al,al
    0x2c8c106: jne    2c8c122
    0x2c8c108: call   1e09070 <GameCore::Interfaces::IMapUnits1::GetInterfaceId()@plt>
    0x2c8c10d: mov    rcx,rdx
    0x2c8c110: mov    rdi,rbx
    0x2c8c113: mov    rsi,r15
    0x2c8c116: mov    rdx,rax
    0x2c8c119: call   1fa37d0 <Types::operator==(Types::guid_t, Types::guid_t)@plt>
    0x2c8c11e: test   al,al
    0x2c8c120: je     2c8c12c
    0x2c8c122: mov    rdi,r14
    0x2c8c125: call   1f69da0 <GameCore::Exports::MapUnits::IncrementReference()@plt>
    0x2c8c12a: jmp    2c8c12f
    0x2c8c12c: xor    r14d,r14d
    0x2c8c12f: mov    rax,r14
    0x2c8c132: pop    rbx
    0x2c8c133: pop    r14
    0x2c8c135: pop    r15
    0x2c8c137: ret
    */
    throw "TODO: reconstruct 0x2c8c0e0";
}
// XP2 pending 0x2c8c150
int GameCore::Exports::MapUnits::GetLayerCount() const {
    /* XP2 assembly
    0x2c8c150: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c154: test   rax,rax
    0x2c8c157: je     2c8c161
    0x2c8c159: mov    rdi,rax
    0x2c8c15c: jmp    1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    0x2c8c161: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c165: jmp    1f6ebd0 <GameCore::Map::UnitContainer::GetLayerCount() const@plt>
    */
    throw "TODO: reconstruct 0x2c8c150";
}
// XP2 pending 0x2c8c170
int GameCore::Exports::MapUnits::GetLayerIDIndex(uint uiLayerID) const {
    /* XP2 assembly
    0x2c8c170: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c174: test   rax,rax
    0x2c8c177: je     2c8c181
    0x2c8c179: mov    rdi,rax
    0x2c8c17c: jmp    1e0d220 <GameCore::Map::UnitContainer::GetLayerIDIndex(unsigned int) const@plt>
    0x2c8c181: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c185: jmp    1e0d220 <GameCore::Map::UnitContainer::GetLayerIDIndex(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c8c170";
}
// XP2 pending 0x2c8c190
uint GameCore::Exports::MapUnits::GetLayerIndexID(int iLayerIndex) const {
    /* XP2 assembly
    0x2c8c190: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c194: test   rax,rax
    0x2c8c197: je     2c8c1a1
    0x2c8c199: mov    rdi,rax
    0x2c8c19c: jmp    1f1f260 <GameCore::Map::UnitContainer::GetLayerIndexID(int) const@plt>
    0x2c8c1a1: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c1a5: jmp    1f1f260 <GameCore::Map::UnitContainer::GetLayerIndexID(int) const@plt>
    */
    throw "TODO: reconstruct 0x2c8c190";
}
// XP2 pending 0x2c8c1b0
const GameCore::Map::ComponentIDFixedVector & GameCore::Exports::MapUnits::GetUnits(int iX, int iY, uint uiLayerID) const {
    /* XP2 assembly
    0x2c8c1b0: push   rax
    0x2c8c1b1: mov    rax,rdi
    0x2c8c1b4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8c1b8: test   rdi,rdi
    0x2c8c1bb: jne    2c8c1c1
    0x2c8c1bd: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8c1c1: call   1e38c70 <GameCore::Map::UnitContainer::GetUnits(int, int, unsigned int) const@plt>
    0x2c8c1c6: pop    rcx
    0x2c8c1c7: ret
    */
    throw "TODO: reconstruct 0x2c8c1b0";
}
// XP2 pending 0x2c8c1d0
const GameCore::Map::ComponentIDFixedVector & GameCore::Exports::MapUnits::GetUnitsByIndex(int iX, int iY, int iLayerIndex) const {
    /* XP2 assembly
    0x2c8c1d0: push   rax
    0x2c8c1d1: mov    rax,rdi
    0x2c8c1d4: mov    rdi,QWORD PTR [rax+0x8]
    0x2c8c1d8: test   rdi,rdi
    0x2c8c1db: jne    2c8c1e1
    0x2c8c1dd: mov    rdi,QWORD PTR [rax+0x10]
    0x2c8c1e1: call   1f9db70 <GameCore::Map::UnitContainer::GetUnitsByIndex(int, int, int) const@plt>
    0x2c8c1e6: pop    rcx
    0x2c8c1e7: ret
    */
    throw "TODO: reconstruct 0x2c8c1d0";
}
// XP2 pending 0x2c8c1f0
uint GameCore::Exports::MapUnits::GetUnitLayer(const GameCore::Player::ComponentID & kID, int iX, int iY) const {
    /* XP2 assembly
    0x2c8c1f0: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c1f4: test   rax,rax
    0x2c8c1f7: je     2c8c201
    0x2c8c1f9: mov    rdi,rax
    0x2c8c1fc: jmp    1f6a680 <GameCore::Map::UnitContainer::GetUnitLayerID(GameCore::Player::ComponentID const&, int, int) const@plt>
    0x2c8c201: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c205: jmp    1f6a680 <GameCore::Map::UnitContainer::GetUnitLayerID(GameCore::Player::ComponentID const&, int, int) const@plt>
    */
    throw "TODO: reconstruct 0x2c8c1f0";
}
// XP2 pending 0x2c8c210
int GameCore::Exports::MapUnits::GetUnitCount(int iX, int iY, uint uiLayerID) const {
    /* XP2 assembly
    0x2c8c210: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c214: test   rax,rax
    0x2c8c217: je     2c8c221
    0x2c8c219: mov    rdi,rax
    0x2c8c21c: jmp    1f0d7a0 <GameCore::Map::UnitContainer::GetUnitCount(int, int, unsigned int) const@plt>
    0x2c8c221: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c225: jmp    1f0d7a0 <GameCore::Map::UnitContainer::GetUnitCount(int, int, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2c8c210";
}
// XP2 pending 0x2c8c230
int GameCore::Exports::MapUnits::GetUnitCountByIndex(int iX, int iY, int iLayerIndex) const {
    /* XP2 assembly
    0x2c8c230: mov    rax,QWORD PTR [rdi+0x8]
    0x2c8c234: test   rax,rax
    0x2c8c237: je     2c8c241
    0x2c8c239: mov    rdi,rax
    0x2c8c23c: jmp    1f2a450 <GameCore::Map::UnitContainer::GetUnitCountByIndex(int, int, int) const@plt>
    0x2c8c241: mov    rdi,QWORD PTR [rdi+0x10]
    0x2c8c245: jmp    1f2a450 <GameCore::Map::UnitContainer::GetUnitCountByIndex(int, int, int) const@plt>
    */
    throw "TODO: reconstruct 0x2c8c230";
}
// XP2 pending 0x2c8c140
void GameCore::Exports::MapUnits::Destroy() {
    /* XP2 assembly
    0x2c8c140: jmp    1fb8510 <GameCore::Exports::MapUnits::DecrementReference()@plt>
    */
    throw "TODO: reconstruct 0x2c8c140";
}
// XP2 pending 0x2c8c290
unsigned int GameCore::Exports::MapUnits::IncrementReference() {
    /* XP2 assembly
    0x2c8c290: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8c293: add    eax,0x1
    0x2c8c296: mov    DWORD PTR [rdi+0x18],eax
    0x2c8c299: ret
    */
    throw "TODO: reconstruct 0x2c8c290";
}
// XP2 pending 0x2c8c2a0
unsigned int GameCore::Exports::MapUnits::DecrementReference() {
    /* XP2 assembly
    0x2c8c2a0: mov    eax,DWORD PTR [rdi+0x18]
    0x2c8c2a3: cmp    eax,0x1
    0x2c8c2a6: jne    2c8c2b5
    0x2c8c2a8: push   rax
    0x2c8c2a9: call   1f3f2d0 <GameCore::Exports::MapUnits::operator delete(void*)@plt>
    0x2c8c2ae: xor    eax,eax
    0x2c8c2b0: add    rsp,0x8
    0x2c8c2b4: ret
    0x2c8c2b5: add    eax,0xffffffff
    0x2c8c2b8: mov    DWORD PTR [rdi+0x18],eax
    0x2c8c2bb: ret
    */
    throw "TODO: reconstruct 0x2c8c2a0";
}
// XP2 pending 0x2c8c030
void GameCore::Exports::MapUnits::operator delete(void * p) {
    /* XP2 assembly
    0x2c8c030: push   rax
    0x2c8c031: call   1e24a90 <GameCore::Exports::Context::Free(void*)@plt>
    0x2c8c036: pop    rax
    0x2c8c037: ret
    0x2c8c038: mov    rdi,rax
    0x2c8c03b: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2c8c030";
}
// XP2 pending 0x2c8c040
void * GameCore::Exports::MapUnits::operator new(size_t bytes) {
    /* XP2 assembly
    0x2c8c040: jmp    1e57790 <GameCore::Exports::Context::Allocate(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2c8c040";
}
#endif // XP2 scaffold
