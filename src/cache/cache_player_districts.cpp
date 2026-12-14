
#if 0 // XP2 scaffold
// GameCore::Cache::Player::Districts
// XP2 pending 0x27d13d0
GameCore::Cache::Player::Districts::Districts(GameCore::Cache::Player::Instance * pkParent) {
    /* XP2 assembly
    0x27d13d0: mov    QWORD PTR [rdi],rsi
    0x27d13d3: add    rdi,0x8
    0x27d13d7: jmp    1eb6ad0 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::ReflectedIDContainer()@plt>
    */
    throw "TODO: reconstruct 0x27d13d0";
}
// XP2 pending 0x27d13e0
GameCore::Cache::Player::Districts::~Districts() {
    /* XP2 assembly
    0x27d13e0: add    rdi,0x8
    0x27d13e4: jmp    1e81a00 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::~ReflectedIDContainer()@plt>
    */
    throw "TODO: reconstruct 0x27d13e0";
}
// XP2 pending 0x27d13f0
void GameCore::Cache::Player::Districts::Initialize(const GameCore::Player::Districts * pkPlayerDistricts, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27d13f0: push   rbp
    0x27d13f1: push   r15
    0x27d13f3: push   r14
    0x27d13f5: push   r12
    0x27d13f7: push   rbx
    0x27d13f8: sub    rsp,0x10
    0x27d13fc: mov    ebp,edx
    0x27d13fe: mov    rbx,rsi
    0x27d1401: mov    r14,rdi
    0x27d1404: mov    rdi,rbx
    0x27d1407: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x27d140c: mov    QWORD PTR [rsp+0x8],rax
    0x27d1411: mov    rdi,rbx
    0x27d1414: call   1e6ffc0 <GameCore::Player::Districts::Begin() const@plt>
    0x27d1419: mov    QWORD PTR [rsp],rax
    0x27d141d: mov    rdi,rsp
    0x27d1420: lea    rsi,[rsp+0x8]
    0x27d1425: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27d142a: test   al,al
    0x27d142c: je     27d1482
    0x27d142e: add    r14,0x8
    0x27d1432: mov    rbx,rsp
    0x27d1435: movzx  r12d,bpl
    0x27d1439: lea    r15,[rsp+0x8]
    0x27d143e: xchg   ax,ax
    0x27d1440: mov    rdi,rbx
    0x27d1443: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x27d1448: mov    rbp,rax
    0x27d144b: mov    rdi,rbp
    0x27d144e: call   1fb96d0 <GameCore::District::Instance::GetID() const@plt>
    0x27d1453: mov    rdi,r14
    0x27d1456: mov    esi,eax
    0x27d1458: call   1ee7b80 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::AddAt(unsigned int)@plt>
    0x27d145d: mov    rdi,rax
    0x27d1460: mov    rsi,rbp
    0x27d1463: mov    edx,r12d
    0x27d1466: call   1e11300 <GameCore::Cache::District::Instance::Initialize(GameCore::District::Instance const*, bool)@plt>
    0x27d146b: mov    rdi,rbx
    0x27d146e: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27d1473: mov    rdi,rbx
    0x27d1476: mov    rsi,r15
    0x27d1479: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27d147e: test   al,al
    0x27d1480: jne    27d1440
    0x27d1482: add    rsp,0x10
    0x27d1486: pop    rbx
    0x27d1487: pop    r12
    0x27d1489: pop    r14
    0x27d148b: pop    r15
    0x27d148d: pop    rbp
    0x27d148e: ret
    */
    throw "TODO: reconstruct 0x27d13f0";
}
// XP2 pending 0x27d1490
void GameCore::Cache::Player::Districts::Uninitialize() {
    /* XP2 assembly
    0x27d1490: add    rdi,0x8
    0x27d1494: jmp    1ebc9d0 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::Clear()@plt>
    */
    throw "TODO: reconstruct 0x27d1490";
}
// XP2 pending 0x27d14a0
void GameCore::Cache::Player::Districts::Update(const GameCore::Player::Districts * pkPlayerDistricts, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27d14a0: push   rbp
    0x27d14a1: push   r15
    0x27d14a3: push   r14
    0x27d14a5: push   r13
    0x27d14a7: push   r12
    0x27d14a9: push   rbx
    0x27d14aa: sub    rsp,0x18
    0x27d14ae: mov    r12d,ecx
    0x27d14b1: mov    ebp,edx
    0x27d14b3: mov    rbx,rsi
    0x27d14b6: mov    r14,rdi
    0x27d14b9: mov    rdi,rbx
    0x27d14bc: call   1e65640 <GameCore::Player::Districts::End() const@plt>
    0x27d14c1: mov    QWORD PTR [rsp+0x10],rax
    0x27d14c6: mov    rdi,rbx
    0x27d14c9: call   1e6ffc0 <GameCore::Player::Districts::Begin() const@plt>
    0x27d14ce: mov    QWORD PTR [rsp+0x8],rax
    0x27d14d3: lea    rdi,[rsp+0x8]
    0x27d14d8: lea    rsi,[rsp+0x10]
    0x27d14dd: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27d14e2: test   al,al
    0x27d14e4: je     27d1545
    0x27d14e6: add    r14,0x8
    0x27d14ea: lea    rbx,[rsp+0x8]
    0x27d14ef: movzx  r15d,bpl
    0x27d14f3: movzx  r13d,r12b
    0x27d14f7: lea    r12,[rsp+0x10]
    0x27d14fc: nop    DWORD PTR [rax+0x0]
    0x27d1500: mov    rdi,rbx
    0x27d1503: call   1e339d0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x27d1508: mov    rbp,rax
    0x27d150b: mov    rdi,rbp
    0x27d150e: call   1fb96d0 <GameCore::District::Instance::GetID() const@plt>
    0x27d1513: mov    rdi,r14
    0x27d1516: mov    esi,eax
    0x27d1518: call   1ee7b80 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::AddAt(unsigned int)@plt>
    0x27d151d: mov    rdi,rax
    0x27d1520: mov    rsi,rbp
    0x27d1523: mov    edx,r15d
    0x27d1526: mov    ecx,r13d
    0x27d1529: call   1e422b0 <GameCore::Cache::District::Instance::Update(GameCore::District::Instance const*, bool, bool)@plt>
    0x27d152e: mov    rdi,rbx
    0x27d1531: call   1ee88e0 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x27d1536: mov    rdi,rbx
    0x27d1539: mov    rsi,r12
    0x27d153c: call   1f19e70 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x27d1541: test   al,al
    0x27d1543: jne    27d1500
    0x27d1545: add    rsp,0x18
    0x27d1549: pop    rbx
    0x27d154a: pop    r12
    0x27d154c: pop    r13
    0x27d154e: pop    r14
    0x27d1550: pop    r15
    0x27d1552: pop    rbp
    0x27d1553: ret
    */
    throw "TODO: reconstruct 0x27d14a0";
}
// XP2 pending 0x27d1560
void GameCore::Cache::Player::Districts::Update(const GameCore::Cache::District::EventStream::Entry & kEventEntry, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27d1560: push   rbp
    0x27d1561: push   r14
    0x27d1563: push   rbx
    0x27d1564: mov    r14d,edx
    0x27d1567: mov    rbx,rsi
    0x27d156a: mov    rbp,rdi
    0x27d156d: mov    eax,DWORD PTR [rbx]
    0x27d156f: cmp    eax,0x2
    0x27d1572: je     27d158e
    0x27d1574: cmp    eax,0x1
    0x27d1577: je     27d15c8
    0x27d1579: test   eax,eax
    0x27d157b: jne    27d15c3
    0x27d157d: add    rbp,0x8
    0x27d1581: mov    esi,DWORD PTR [rbx+0x4]
    0x27d1584: mov    rdi,rbp
    0x27d1587: call   1ee7b80 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::AddAt(unsigned int)@plt>
    0x27d158c: jmp    27d15b2
    0x27d158e: add    rbp,0x8
    0x27d1592: mov    esi,DWORD PTR [rbx+0x4]
    0x27d1595: mov    rdi,rbp
    0x27d1598: call   1e83920 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    0x27d159d: test   rax,rax
    0x27d15a0: jne    27d15b2
    0x27d15a2: mov    esi,DWORD PTR [rbx+0x4]
    0x27d15a5: mov    rdi,rbp
    0x27d15a8: call   1ee7b80 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::AddAt(unsigned int)@plt>
    0x27d15ad: test   rax,rax
    0x27d15b0: je     27d15c3
    0x27d15b2: movzx  edx,r14b
    0x27d15b6: mov    rdi,rax
    0x27d15b9: mov    rsi,rbx
    0x27d15bc: call   1e5e030 <GameCore::Cache::District::Instance::Update(GameCore::Cache::District::EventStream::Entry const&, bool)@plt>
    0x27d15c1: jmp    27d15d7
    0x27d15c3: pop    rbx
    0x27d15c4: pop    r14
    0x27d15c6: pop    rbp
    0x27d15c7: ret
    0x27d15c8: add    rbp,0x8
    0x27d15cc: mov    esi,DWORD PTR [rbx+0x4]
    0x27d15cf: mov    rdi,rbp
    0x27d15d2: call   1e5b7a0 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::Remove(unsigned int)@plt>
    0x27d15d7: call   1e95ed0 <GameCore::Cache::Context::EditMap()@plt>
    0x27d15dc: mov    rdi,rax
    0x27d15df: mov    rsi,rbx
    0x27d15e2: pop    rbx
    0x27d15e3: pop    r14
    0x27d15e5: pop    rbp
    0x27d15e6: jmp    1ecebc0 <GameCore::Cache::Map::Instance::Update(GameCore::Cache::District::EventStream::Entry const&)@plt>
    */
    throw "TODO: reconstruct 0x27d1560";
}
// XP2 pending 0x27d15f0
GameCore::Cache::District::Instance * GameCore::Cache::Player::Districts::Find(GameCore::IDType id) const {
    /* XP2 assembly
    0x27d15f0: add    rdi,0x8
    0x27d15f4: jmp    1e83920 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::Find(unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x27d15f0";
}
// XP2 pending 0x2c8f5b0
ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Districts::Begin() const {
    /* XP2 assembly
    0x2c8f5b0: add    rdi,0x8
    0x2c8f5b4: jmp    1f45af0 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::Begin() const@plt>
    */
    throw "TODO: reconstruct 0x2c8f5b0";
}
// XP2 pending 0x2c8f5e0
ReflectedIDContainer<GameCore::Cache::District::Instance, 8, 16>::const_iterator GameCore::Cache::Player::Districts::End() const {
    /* XP2 assembly
    0x2c8f5e0: add    rdi,0x8
    0x2c8f5e4: jmp    1e43f10 <ReflectedIDContainer<GameCore::Cache::District::Instance, 8u, 16u>::End() const@plt>
    */
    throw "TODO: reconstruct 0x2c8f5e0";
}
// XP2 pending 0x27a38a0
const GameCore::Cache::Player::Districts::DistrictList & GameCore::Cache::Player::Districts::GetList() const {
    /* XP2 assembly
    0x27a38a0: lea    rax,[rdi+0x8]
    0x27a38a4: ret
    */
    throw "TODO: reconstruct 0x27a38a0";
}
#endif // XP2 scaffold
