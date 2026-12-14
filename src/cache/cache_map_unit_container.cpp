
#if 0 // XP2 scaffold
// GameCore::Cache::Map::UnitContainer
// XP2 pending 0x27c40e0
GameCore::Cache::Map::UnitContainer::UnitContainer() {
    /* XP2 assembly
    0x27c40e0: jmp    1f2b290 <GameCore::Map::UnitContainer::UnitContainer()@plt>
    */
    throw "TODO: reconstruct 0x27c40e0";
}
// XP2 pending 0x27c43b0
void GameCore::Cache::Map::UnitContainer::Initialize(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex) {
    /* XP2 assembly
    0x27c43b0: push   rbp
    0x27c43b1: push   r15
    0x27c43b3: push   r14
    0x27c43b5: push   r13
    0x27c43b7: push   r12
    0x27c43b9: push   rbx
    0x27c43ba: push   rax
    0x27c43bb: mov    ebp,r8d
    0x27c43be: mov    r12,rcx
    0x27c43c1: mov    r14d,edx
    0x27c43c4: mov    r15d,esi
    0x27c43c7: mov    rbx,rdi
    0x27c43ca: mov    rdi,r12
    0x27c43cd: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x27c43d2: mov    r13d,eax
    0x27c43d5: add    rbx,0x70
    0x27c43d9: movsxd rsi,ebp
    0x27c43dc: mov    rdi,rbx
    0x27c43df: call   1e06a00 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27c43e4: mov    rdi,rax
    0x27c43e7: call   1f9f4e0 <GameCore::Map::SparseComponentIDGridEntry::GetGrid() const@plt>
    0x27c43ec: mov    rdi,rax
    0x27c43ef: mov    esi,r15d
    0x27c43f2: mov    edx,r14d
    0x27c43f5: test   r13d,r13d
    0x27c43f8: je     27c4418
    0x27c43fa: call   1f3ab40 <GameCore::Map::SparseComponentIDGrid::Add(int, int)@plt>
    0x27c43ff: mov    rdi,rax
    0x27c4402: mov    rsi,r12
    0x27c4405: add    rsp,0x8
    0x27c4409: pop    rbx
    0x27c440a: pop    r12
    0x27c440c: pop    r13
    0x27c440e: pop    r14
    0x27c4410: pop    r15
    0x27c4412: pop    rbp
    0x27c4413: jmp    1f38b80 <GameCore::Map::ComponentIDFixedVector::operator=(GameCore::Map::ComponentIDFixedVector const&)@plt>
    0x27c4418: add    rsp,0x8
    0x27c441c: pop    rbx
    0x27c441d: pop    r12
    0x27c441f: pop    r13
    0x27c4421: pop    r14
    0x27c4423: pop    r15
    0x27c4425: pop    rbp
    0x27c4426: jmp    1fa4f70 <GameCore::Map::SparseComponentIDGrid::Clear(int, int)@plt>
    */
    throw "TODO: reconstruct 0x27c43b0";
}
// XP2 pending 0x27c4430
void GameCore::Cache::Map::UnitContainer::Update(int iX, int iY, const GameCore::Map::ComponentIDFixedVector & kUnits, int iLayerIndex, bool bSyncCheck) {
    /* XP2 assembly
    0x27c4430: push   rbp
    0x27c4431: push   r15
    0x27c4433: push   r14
    0x27c4435: push   r13
    0x27c4437: push   r12
    0x27c4439: push   rbx
    0x27c443a: push   rax
    0x27c443b: mov    r13d,r8d
    0x27c443e: mov    r12,rcx
    0x27c4441: mov    DWORD PTR [rsp+0x4],edx
    0x27c4445: mov    r15d,esi
    0x27c4448: mov    rbx,rdi
    0x27c444b: test   r9d,r9d
    0x27c444e: je     27c44c1
    0x27c4450: lea    rdi,[rbx+0x70]
    0x27c4454: movsxd rsi,r13d
    0x27c4457: call   1e06a00 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27c445c: mov    rdi,rax
    0x27c445f: call   1f9f4e0 <GameCore::Map::SparseComponentIDGridEntry::GetGrid() const@plt>
    0x27c4464: mov    rdi,rax
    0x27c4467: mov    esi,r15d
    0x27c446a: mov    edx,DWORD PTR [rsp+0x4]
    0x27c446e: call   1f3b760 <GameCore::Map::SparseComponentIDGrid::Get(int, int) const@plt>
    0x27c4473: mov    rbp,rax
    0x27c4476: test   rbp,rbp
    0x27c4479: je     27c44c1
    0x27c447b: mov    rdi,rbp
    0x27c447e: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x27c4483: test   eax,eax
    0x27c4485: je     27c44c1
    0x27c4487: mov    rdi,rbp
    0x27c448a: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x27c448f: mov    r14d,eax
    0x27c4492: mov    rdi,r12
    0x27c4495: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x27c449a: cmp    r14d,eax
    0x27c449d: jne    27c44c1
    0x27c449f: mov    r14d,0xffffffff
    0x27c44a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x27c44b0: mov    rdi,rbp
    0x27c44b3: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x27c44b8: add    r14d,0x1
    0x27c44bc: cmp    r14d,eax
    0x27c44bf: jb     27c44b0
    0x27c44c1: mov    rdi,r12
    0x27c44c4: call   1f28b90 <Types::Vector<GameCore::Player::ComponentID, Types::LinearAlloc::DefaultInline<GameCore::Player::ComponentID, 8u, 1u, 51u> >::size() const@plt>
    0x27c44c9: mov    ebp,eax
    0x27c44cb: add    rbx,0x70
    0x27c44cf: movsxd rsi,r13d
    0x27c44d2: mov    rdi,rbx
    0x27c44d5: call   1e06a00 <Types::Vector<GameCore::Map::SparseComponentIDGridEntry, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x27c44da: mov    rdi,rax
    0x27c44dd: call   1f9f4e0 <GameCore::Map::SparseComponentIDGridEntry::GetGrid() const@plt>
    0x27c44e2: mov    rdi,rax
    0x27c44e5: mov    esi,r15d
    0x27c44e8: test   ebp,ebp
    0x27c44ea: je     27c450e
    0x27c44ec: mov    edx,DWORD PTR [rsp+0x4]
    0x27c44f0: call   1f3ab40 <GameCore::Map::SparseComponentIDGrid::Add(int, int)@plt>
    0x27c44f5: mov    rdi,rax
    0x27c44f8: mov    rsi,r12
    0x27c44fb: add    rsp,0x8
    0x27c44ff: pop    rbx
    0x27c4500: pop    r12
    0x27c4502: pop    r13
    0x27c4504: pop    r14
    0x27c4506: pop    r15
    0x27c4508: pop    rbp
    0x27c4509: jmp    1f38b80 <GameCore::Map::ComponentIDFixedVector::operator=(GameCore::Map::ComponentIDFixedVector const&)@plt>
    0x27c450e: mov    edx,DWORD PTR [rsp+0x4]
    0x27c4512: add    rsp,0x8
    0x27c4516: pop    rbx
    0x27c4517: pop    r12
    0x27c4519: pop    r13
    0x27c451b: pop    r14
    0x27c451d: pop    r15
    0x27c451f: pop    rbp
    0x27c4520: jmp    1fa4f70 <GameCore::Map::SparseComponentIDGrid::Clear(int, int)@plt>
    */
    throw "TODO: reconstruct 0x27c4430";
}
#endif // XP2 scaffold
