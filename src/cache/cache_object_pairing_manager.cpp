
#if 0 // XP2 scaffold
// GameCore::Cache::ObjectPairing::Manager
// XP2 pending 0x27c4600
GameCore::Cache::ObjectPairing::Manager::Manager() {
    /* XP2 assembly
    0x27c4600: push   r15
    0x27c4602: push   r14
    0x27c4604: push   r12
    0x27c4606: push   rbx
    0x27c4607: sub    rsp,0x18
    0x27c460b: mov    rbx,rdi
    0x27c460e: lea    r14,[rip+0x66c848]        # 2e30e5d <typeinfo name for GameCore::Message::Slot<GameCore::AI::Tactical, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Tactical*, void (GameCore::AI::Tactical::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xbd>
    0x27c4615: lea    r15,[rsp+0x10]
    0x27c461a: mov    rdi,r15
    0x27c461d: mov    rsi,r14
    0x27c4620: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27c4625: mov    rdi,rbx
    0x27c4628: mov    rsi,r15
    0x27c462b: call   1e6a9b0 <eastl::map<GameCore::Player::ComponentID, eastl::vector<GameCore::Player::ComponentID, eastl::allocator>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>::map(eastl::allocator const&)@plt>
    0x27c4630: lea    r15,[rbx+0x30]
    0x27c4634: lea    r12,[rsp+0x8]
    0x27c4639: mov    rdi,r12
    0x27c463c: mov    rsi,r14
    0x27c463f: call   1f20bf0 <eastl::allocator::allocator(char const*)@plt>
    0x27c4644: mov    rdi,r15
    0x27c4647: mov    rsi,r12
    0x27c464a: call   1e540f0 <eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>::map(eastl::allocator const&)@plt>
    0x27c464f: mov    QWORD PTR [rip+0x143e94a],rbx        # 3c02fa0 <GameCore::Cache::ObjectPairing::ms_pkInstance>
    0x27c4656: add    rsp,0x18
    0x27c465a: pop    rbx
    0x27c465b: pop    r12
    0x27c465d: pop    r14
    0x27c465f: pop    r15
    0x27c4661: ret
    0x27c4662: mov    r14,rax
    0x27c4665: mov    rdi,rbx
    0x27c4668: call   1f208f0 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > >, true, true>::~rbtree()@plt>
    0x27c466d: mov    rdi,r14
    0x27c4670: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27c4600";
}
// XP2 pending 0x27c4680
GameCore::Cache::ObjectPairing::Manager::~Manager() {
    /* XP2 assembly
    0x27c4680: push   rbx
    0x27c4681: mov    rbx,rdi
    0x27c4684: mov    QWORD PTR [rip+0x143e911],0x0        # 3c02fa0 <GameCore::Cache::ObjectPairing::ms_pkInstance>
    0x27c468f: lea    rdi,[rbx+0x30]
    0x27c4693: call   1e0df90 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> >, true, true>::~rbtree()@plt>
    0x27c4698: mov    rdi,rbx
    0x27c469b: pop    rbx
    0x27c469c: jmp    1f208f0 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > >, true, true>::~rbtree()@plt>
    */
    throw "TODO: reconstruct 0x27c4680";
}
// XP2 pending 0x27c46b0
void GameCore::Cache::ObjectPairing::Manager::Initialize(const GameCore::ObjectPairing::Manager * pkPairingManager, bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x27c46b0: xor    edx,edx
    0x27c46b2: xor    ecx,ecx
    0x27c46b4: jmp    1e0c7b0 <GameCore::Cache::ObjectPairing::Manager::Update(GameCore::ObjectPairing::Manager const*, bool, bool)@plt>
    */
    throw "TODO: reconstruct 0x27c46b0";
}
// XP2 pending 0x27c4700
void GameCore::Cache::ObjectPairing::Manager::Uninitialize() {
    /* XP2 assembly
    0x27c4700: ret
    */
    throw "TODO: reconstruct 0x27c4700";
}
// XP2 pending 0x27c46c0
void GameCore::Cache::ObjectPairing::Manager::Update(const GameCore::ObjectPairing::Manager * pkPairingManager, bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x27c46c0: push   r14
    0x27c46c2: push   rbx
    0x27c46c3: push   rax
    0x27c46c4: mov    r14,rsi
    0x27c46c7: mov    rbx,rdi
    0x27c46ca: lea    rsi,[r14+0xc0]
    0x27c46d1: call   1eb0e60 <eastl::map<GameCore::Player::ComponentID, eastl::vector<GameCore::Player::ComponentID, eastl::allocator>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>::operator=(eastl::map<GameCore::Player::ComponentID, eastl::vector<GameCore::Player::ComponentID, eastl::allocator>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator> const&)@plt>
    0x27c46d6: add    r14,0x100
    0x27c46dd: add    rbx,0x30
    0x27c46e1: mov    rdi,rbx
    0x27c46e4: mov    rsi,r14
    0x27c46e7: add    rsp,0x8
    0x27c46eb: pop    rbx
    0x27c46ec: pop    r14
    0x27c46ee: jmp    1f30ed0 <eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>::operator=(eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x27c46c0";
}
// XP2 pending 0x27c4710
void GameCore::Cache::ObjectPairing::Manager::Update(const GameCore::Cache::ObjectPairing::EventStream::Entry & kEventData, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x27c4710: push   r15
    0x27c4712: push   r14
    0x27c4714: push   r13
    0x27c4716: push   r12
    0x27c4718: push   rbx
    0x27c4719: sub    rsp,0x10
    0x27c471d: mov    rbx,rsi
    0x27c4720: mov    r14,rdi
    0x27c4723: mov    eax,DWORD PTR [rbx]
    0x27c4725: cmp    eax,0x67872549
    0x27c472a: je     27c4795
    0x27c472c: cmp    eax,0x9442ce92
    0x27c4731: jne    27c47b7
    0x27c4737: lea    r15,[rbx+0x10]
    0x27c473b: mov    rdi,r14
    0x27c473e: mov    rsi,r15
    0x27c4741: call   1f50c30 <GameCore::Cache::ObjectPairing::Manager::GetParent(GameCore::Player::ComponentID const&) const@plt>
    0x27c4746: mov    r12,rax
    0x27c4749: lea    r13,[rsp+0x8]
    0x27c474e: xor    esi,esi
    0x27c4750: mov    rdi,r13
    0x27c4753: call   1f56e60 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const*)@plt>
    0x27c4758: mov    rdi,r12
    0x27c475b: mov    rsi,r13
    0x27c475e: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x27c4763: test   al,al
    0x27c4765: je     27c4775
    0x27c4767: mov    rdi,r14
    0x27c476a: mov    rsi,r12
    0x27c476d: mov    rdx,r15
    0x27c4770: call   1e623a0 <GameCore::Cache::ObjectPairing::Manager::RemoveChild(GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x27c4775: add    rbx,0x8
    0x27c4779: mov    rdi,rbx
    0x27c477c: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27c4781: test   al,al
    0x27c4783: je     27c47b7
    0x27c4785: mov    rdi,r14
    0x27c4788: mov    rsi,rbx
    0x27c478b: mov    rdx,r15
    0x27c478e: call   1f5d960 <GameCore::Cache::ObjectPairing::Manager::AddChild(GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x27c4793: jmp    27c47b7
    0x27c4795: lea    r15,[rbx+0x8]
    0x27c4799: mov    rdi,r15
    0x27c479c: call   1ec25c0 <GameCore::Player::ComponentID::IsValid() const@plt>
    0x27c47a1: test   al,al
    0x27c47a3: je     27c47b7
    0x27c47a5: add    rbx,0x10
    0x27c47a9: mov    rdi,r14
    0x27c47ac: mov    rsi,r15
    0x27c47af: mov    rdx,rbx
    0x27c47b2: call   1e623a0 <GameCore::Cache::ObjectPairing::Manager::RemoveChild(GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x27c47b7: add    rsp,0x10
    0x27c47bb: pop    rbx
    0x27c47bc: pop    r12
    0x27c47be: pop    r13
    0x27c47c0: pop    r14
    0x27c47c2: pop    r15
    0x27c47c4: ret
    */
    throw "TODO: reconstruct 0x27c4710";
}
// XP2 pending 0x27c4ac0
const GameCore::Cache::ObjectPairing::IDArray & GameCore::Cache::ObjectPairing::Manager::GetChildren(const GameCore::Player::ComponentID & kParent) const {
    /* XP2 assembly
    0x27c4ac0: push   r15
    0x27c4ac2: push   r14
    0x27c4ac4: push   rbx
    0x27c4ac5: sub    rsp,0x10
    0x27c4ac9: mov    rbx,rsi
    0x27c4acc: mov    r14,rdi
    0x27c4acf: mov    r15,rsp
    0x27c4ad2: xor    esi,esi
    0x27c4ad4: mov    rdi,r15
    0x27c4ad7: call   1f56e60 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const*)@plt>
    0x27c4adc: mov    rdi,rbx
    0x27c4adf: mov    rsi,r15
    0x27c4ae2: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x27c4ae7: test   al,al
    0x27c4ae9: je     27c4b29
    0x27c4aeb: mov    rdi,r14
    0x27c4aee: mov    rsi,rbx
    0x27c4af1: call   1e67d20 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > >, true, true>::find(GameCore::Player::ComponentID const&) const@plt>
    0x27c4af6: mov    QWORD PTR [rsp],rax
    0x27c4afa: mov    rdi,r14
    0x27c4afd: call   1f4f130 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > >, true, true>::end() const@plt>
    0x27c4b02: mov    QWORD PTR [rsp+0x8],rax
    0x27c4b07: mov    rdi,rsp
    0x27c4b0a: lea    rsi,[rsp+0x8]
    0x27c4b0f: call   1eef220 <bool eastl::operator!=<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > const*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > const&>(eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > const*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > const&> const&, eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > const*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > const&> const&)@plt>
    0x27c4b14: test   al,al
    0x27c4b16: je     27c4b29
    0x27c4b18: mov    rdi,rsp
    0x27c4b1b: call   1e76310 <eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > const*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > const&>::operator->() const@plt>
    0x27c4b20: mov    rbx,rax
    0x27c4b23: add    rbx,0x8
    0x27c4b27: jmp    27c4b3a
    0x27c4b29: mov    al,BYTE PTR [rip+0x143e4a9]        # 3c02fd8 <guard variable for GameCore::Cache::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c4b2f: lea    rbx,[rip+0x143e482]        # 3c02fb8 <GameCore::Cache::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c4b36: test   al,al
    0x27c4b38: je     27c4b47
    0x27c4b3a: mov    rax,rbx
    0x27c4b3d: add    rsp,0x10
    0x27c4b41: pop    rbx
    0x27c4b42: pop    r14
    0x27c4b44: pop    r15
    0x27c4b46: ret
    0x27c4b47: lea    rdi,[rip+0x143e48a]        # 3c02fd8 <guard variable for GameCore::Cache::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c4b4e: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x27c4b53: test   eax,eax
    0x27c4b55: je     27c4b3a
    0x27c4b57: lea    rbx,[rip+0x143e45a]        # 3c02fb8 <GameCore::Cache::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c4b5e: mov    rdi,rbx
    0x27c4b61: call   1efdb80 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::vector()@plt>
    0x27c4b66: mov    rdi,QWORD PTR [rip+0x1359c43]        # 3b1e7b0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::~vector()+0x16fb290>
    0x27c4b6d: lea    rdx,[rip+0x143a74c]        # 3bff2c0 <__dso_handle>
    0x27c4b74: mov    rsi,rbx
    0x27c4b77: call   1f47140 <__cxa_atexit@plt>
    0x27c4b7c: lea    rdi,[rip+0x143e455]        # 3c02fd8 <guard variable for GameCore::Cache::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c4b83: call   1fb1160 <__cxa_guard_release@plt>
    0x27c4b88: jmp    27c4b3a
    0x27c4b8a: mov    rbx,rax
    0x27c4b8d: lea    rdi,[rip+0x143e444]        # 3c02fd8 <guard variable for GameCore::Cache::ObjectPairing::Manager::GetChildren(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c4b94: call   1ee9f90 <__cxa_guard_abort@plt>
    0x27c4b99: mov    rdi,rbx
    0x27c4b9c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27c4ac0";
}
// XP2 pending 0x27c47d0
const GameCore::Player::ComponentID & GameCore::Cache::ObjectPairing::Manager::GetParent(const GameCore::Player::ComponentID & kChild) const {
    /* XP2 assembly
    0x27c47d0: push   r15
    0x27c47d2: push   r14
    0x27c47d4: push   rbx
    0x27c47d5: sub    rsp,0x10
    0x27c47d9: mov    r14,rsi
    0x27c47dc: mov    rbx,rdi
    0x27c47df: mov    r15,rsp
    0x27c47e2: xor    esi,esi
    0x27c47e4: mov    rdi,r15
    0x27c47e7: call   1f56e60 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const*)@plt>
    0x27c47ec: mov    rdi,r14
    0x27c47ef: mov    rsi,r15
    0x27c47f2: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x27c47f7: test   al,al
    0x27c47f9: je     27c483d
    0x27c47fb: add    rbx,0x30
    0x27c47ff: mov    rdi,rbx
    0x27c4802: mov    rsi,r14
    0x27c4805: call   1f42c40 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> >, true, true>::find(GameCore::Player::ComponentID const&) const@plt>
    0x27c480a: mov    QWORD PTR [rsp],rax
    0x27c480e: mov    rdi,rbx
    0x27c4811: call   1eb7630 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> >, true, true>::end() const@plt>
    0x27c4816: mov    QWORD PTR [rsp+0x8],rax
    0x27c481b: mov    rdi,rsp
    0x27c481e: lea    rsi,[rsp+0x8]
    0x27c4823: call   1e2e210 <bool eastl::operator!=<eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID>, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> const*, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> const&>(eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID>, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> const*, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> const&> const&, eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID>, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> const*, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> const&> const&)@plt>
    0x27c4828: test   al,al
    0x27c482a: je     27c483d
    0x27c482c: mov    rdi,rsp
    0x27c482f: call   1ec3bd0 <eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID>, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> const*, eastl::pair<GameCore::Player::ComponentID const, GameCore::Player::ComponentID> const&>::operator->() const@plt>
    0x27c4834: mov    rbx,rax
    0x27c4837: add    rbx,0x8
    0x27c483b: jmp    27c484e
    0x27c483d: mov    al,BYTE PTR [rip+0x143e76d]        # 3c02fb0 <guard variable for GameCore::Cache::ObjectPairing::Manager::GetParent(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c4843: lea    rbx,[rip+0x143e75e]        # 3c02fa8 <GameCore::Cache::ObjectPairing::Manager::GetParent(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c484a: test   al,al
    0x27c484c: je     27c485b
    0x27c484e: mov    rax,rbx
    0x27c4851: add    rsp,0x10
    0x27c4855: pop    rbx
    0x27c4856: pop    r14
    0x27c4858: pop    r15
    0x27c485a: ret
    0x27c485b: lea    rdi,[rip+0x143e74e]        # 3c02fb0 <guard variable for GameCore::Cache::ObjectPairing::Manager::GetParent(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c4862: call   1e7ece0 <__cxa_guard_acquire@plt>
    0x27c4867: test   eax,eax
    0x27c4869: je     27c484e
    0x27c486b: lea    rbx,[rip+0x143e736]        # 3c02fa8 <GameCore::Cache::ObjectPairing::Manager::GetParent(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c4872: mov    rdi,rbx
    0x27c4875: call   1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    0x27c487a: lea    rdi,[rip+0x143e72f]        # 3c02fb0 <guard variable for GameCore::Cache::ObjectPairing::Manager::GetParent(GameCore::Player::ComponentID const&) const::kEmpty>
    0x27c4881: call   1fb1160 <__cxa_guard_release@plt>
    0x27c4886: jmp    27c484e
    */
    throw "TODO: reconstruct 0x27c47d0";
}
// XP2 pending 0x27c4bb0
const GameCore::Cache::ObjectPairing::Manager & GameCore::Cache::ObjectPairing::Manager::GetInstance() {
    /* XP2 assembly
    0x27c4bb0: mov    rax,QWORD PTR [rip+0x143e3e9]        # 3c02fa0 <GameCore::Cache::ObjectPairing::ms_pkInstance>
    0x27c4bb7: ret
    */
    throw "TODO: reconstruct 0x27c4bb0";
}
// XP2 pending 0x27c4990
bool GameCore::Cache::ObjectPairing::Manager::AddChild(const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild) {
    /* XP2 assembly
    0x27c4990: push   r15
    0x27c4992: push   r14
    0x27c4994: push   r13
    0x27c4996: push   r12
    0x27c4998: push   rbx
    0x27c4999: sub    rsp,0x30
    0x27c499d: mov    r14,rdx
    0x27c49a0: mov    r12,rsi
    0x27c49a3: mov    r15,rdi
    0x27c49a6: lea    rbx,[rsp+0x10]
    0x27c49ab: xor    esi,esi
    0x27c49ad: mov    rdi,rbx
    0x27c49b0: call   1f56e60 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const*)@plt>
    0x27c49b5: mov    rdi,r12
    0x27c49b8: mov    rsi,rbx
    0x27c49bb: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x27c49c0: xor    ebx,ebx
    0x27c49c2: test   al,al
    0x27c49c4: je     27c4a96
    0x27c49ca: lea    r13,[rsp+0x8]
    0x27c49cf: xor    esi,esi
    0x27c49d1: mov    rdi,r13
    0x27c49d4: call   1f56e60 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const*)@plt>
    0x27c49d9: mov    rdi,r14
    0x27c49dc: mov    rsi,r13
    0x27c49df: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x27c49e4: test   al,al
    0x27c49e6: je     27c4a96
    0x27c49ec: lea    r13,[rsp+0x8]
    0x27c49f1: mov    rdi,r13
    0x27c49f4: mov    rsi,r15
    0x27c49f7: mov    rdx,r12
    0x27c49fa: call   1eb11c0 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > >, true, true>::find(GameCore::Player::ComponentID const&)@plt>
    0x27c49ff: lea    rbx,[rsp+0x10]
    0x27c4a04: mov    rdi,rbx
    0x27c4a07: mov    rsi,r15
    0x27c4a0a: call   1e37f60 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > >, true, true>::end()@plt>
    0x27c4a0f: mov    rdi,r13
    0x27c4a12: mov    rsi,rbx
    0x27c4a15: call   1e22fa0 <bool eastl::operator==<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >&, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >&>(eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >&> const&, eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >&> const&)@plt>
    0x27c4a1a: test   al,al
    0x27c4a1c: je     27c4a64
    0x27c4a1e: lea    rdi,[rsp+0x10]
    0x27c4a23: call   1efdb80 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::vector()@plt>
    0x27c4a28: mov    rdi,r15
    0x27c4a2b: mov    rsi,r12
    0x27c4a2e: call   1f60c80 <eastl::map<GameCore::Player::ComponentID, eastl::vector<GameCore::Player::ComponentID, eastl::allocator>, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>::operator[](GameCore::Player::ComponentID const&)@plt>
    0x27c4a33: lea    rsi,[rsp+0x10]
    0x27c4a38: mov    rdi,rax
    0x27c4a3b: call   1ef2de0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::operator=(eastl::vector<GameCore::Player::ComponentID, eastl::allocator>&&)@plt>
    0x27c4a40: lea    rdi,[rsp+0x10]
    0x27c4a45: call   1fb9608 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::~vector()@plt>
    0x27c4a4a: lea    rdi,[rsp+0x10]
    0x27c4a4f: mov    rsi,r15
    0x27c4a52: mov    rdx,r12
    0x27c4a55: call   1eb11c0 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > >, true, true>::find(GameCore::Player::ComponentID const&)@plt>
    0x27c4a5a: mov    rax,QWORD PTR [rsp+0x10]
    0x27c4a5f: mov    QWORD PTR [rsp+0x8],rax
    0x27c4a64: lea    rdi,[rsp+0x8]
    0x27c4a69: call   1e32b60 <eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >&>::operator->() const@plt>
    0x27c4a6e: lea    rdi,[rax+0x8]
    0x27c4a72: mov    rsi,r14
    0x27c4a75: call   1fb6ce0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::push_back(GameCore::Player::ComponentID const&)@plt>
    0x27c4a7a: add    r15,0x30
    0x27c4a7e: mov    rdi,r15
    0x27c4a81: mov    rsi,r14
    0x27c4a84: call   1e3c6a0 <eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>::operator[](GameCore::Player::ComponentID const&)@plt>
    0x27c4a89: mov    rdi,rax
    0x27c4a8c: mov    rsi,r12
    0x27c4a8f: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x27c4a94: mov    bl,0x1
    0x27c4a96: mov    eax,ebx
    0x27c4a98: add    rsp,0x30
    0x27c4a9c: pop    rbx
    0x27c4a9d: pop    r12
    0x27c4a9f: pop    r13
    0x27c4aa1: pop    r14
    0x27c4aa3: pop    r15
    0x27c4aa5: ret
    0x27c4aa6: mov    rbx,rax
    0x27c4aa9: lea    rdi,[rsp+0x10]
    0x27c4aae: call   1fb9608 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::~vector()@plt>
    0x27c4ab3: mov    rdi,rbx
    0x27c4ab6: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x27c4990";
}
// XP2 pending 0x27c4890
bool GameCore::Cache::ObjectPairing::Manager::RemoveChild(const GameCore::Player::ComponentID & kParent, const GameCore::Player::ComponentID & kChild) {
    /* XP2 assembly
    0x27c4890: push   r15
    0x27c4892: push   r14
    0x27c4894: push   r13
    0x27c4896: push   r12
    0x27c4898: push   rbx
    0x27c4899: sub    rsp,0x10
    0x27c489d: mov    r15,rdx
    0x27c48a0: mov    r12,rsi
    0x27c48a3: mov    r14,rdi
    0x27c48a6: mov    rbx,rsp
    0x27c48a9: xor    esi,esi
    0x27c48ab: mov    rdi,rbx
    0x27c48ae: call   1f56e60 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const*)@plt>
    0x27c48b3: mov    rdi,r12
    0x27c48b6: mov    rsi,rbx
    0x27c48b9: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x27c48be: test   al,al
    0x27c48c0: je     27c497e
    0x27c48c6: xor    ebx,ebx
    0x27c48c8: lea    r13,[rsp+0x8]
    0x27c48cd: xor    esi,esi
    0x27c48cf: mov    rdi,r13
    0x27c48d2: call   1f56e60 <GameCore::Player::ComponentID::ComponentID(GameCore::Player::ComponentID const*)@plt>
    0x27c48d7: mov    rdi,r15
    0x27c48da: mov    rsi,r13
    0x27c48dd: call   1fa6cc0 <GameCore::Player::ComponentID::operator!=(GameCore::Player::ComponentID const&) const@plt>
    0x27c48e2: test   al,al
    0x27c48e4: je     27c4980
    0x27c48ea: mov    r13,rsp
    0x27c48ed: mov    rdi,r13
    0x27c48f0: mov    rsi,r14
    0x27c48f3: mov    rdx,r12
    0x27c48f6: call   1eb11c0 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > >, true, true>::find(GameCore::Player::ComponentID const&)@plt>
    0x27c48fb: lea    rbx,[rsp+0x8]
    0x27c4900: mov    rdi,rbx
    0x27c4903: mov    rsi,r14
    0x27c4906: call   1e37f60 <eastl::rbtree<GameCore::Player::ComponentID, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::less<GameCore::Player::ComponentID>, eastl::allocator, eastl::use_first<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> > >, true, true>::end()@plt>
    0x27c490b: mov    rdi,r13
    0x27c490e: mov    rsi,rbx
    0x27c4911: call   1e22fa0 <bool eastl::operator==<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >&, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >&>(eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >&> const&, eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >&> const&)@plt>
    0x27c4916: test   al,al
    0x27c4918: jne    27c497e
    0x27c491a: mov    rdi,rsp
    0x27c491d: call   1e32b60 <eastl::rbtree_iterator<eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >*, eastl::pair<GameCore::Player::ComponentID const, eastl::vector<GameCore::Player::ComponentID, eastl::allocator> >&>::operator->() const@plt>
    0x27c4922: mov    r12,rax
    0x27c4925: add    r12,0x8
    0x27c4929: mov    rdi,r12
    0x27c492c: call   1f5f910 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::begin()@plt>
    0x27c4931: mov    rbx,rax
    0x27c4934: jmp    27c4944
    0x27c4936: cs nop WORD PTR [rax+rax*1+0x0]
    0x27c4940: add    rbx,0x8
    0x27c4944: mov    rdi,r12
    0x27c4947: call   1e60a00 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::end()@plt>
    0x27c494c: cmp    rbx,rax
    0x27c494f: je     27c497e
    0x27c4951: mov    rdi,rbx
    0x27c4954: mov    rsi,r15
    0x27c4957: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x27c495c: test   al,al
    0x27c495e: je     27c4940
    0x27c4960: mov    rdi,r12
    0x27c4963: mov    rsi,rbx
    0x27c4966: call   1e13db0 <eastl::vector<GameCore::Player::ComponentID, eastl::allocator>::erase(GameCore::Player::ComponentID*)@plt>
    0x27c496b: add    r14,0x30
    0x27c496f: mov    rdi,r14
    0x27c4972: mov    rsi,r15
    0x27c4975: call   1f8bca0 <eastl::map<GameCore::Player::ComponentID, GameCore::Player::ComponentID, eastl::less<GameCore::Player::ComponentID>, eastl::allocator>::erase(GameCore::Player::ComponentID const&)@plt>
    0x27c497a: mov    bl,0x1
    0x27c497c: jmp    27c4980
    0x27c497e: xor    ebx,ebx
    0x27c4980: mov    eax,ebx
    0x27c4982: add    rsp,0x10
    0x27c4986: pop    rbx
    0x27c4987: pop    r12
    0x27c4989: pop    r13
    0x27c498b: pop    r14
    0x27c498d: pop    r15
    0x27c498f: ret
    */
    throw "TODO: reconstruct 0x27c4890";
}
#endif // XP2 scaffold
