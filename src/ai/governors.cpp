
#if 0 // XP2 scaffold
// GameCore::AI::GovernorAnalysis
// XP2 pending 0x211c280
GameCore::AI::GovernorAnalysis::~GovernorAnalysis() {
    /* XP2 assembly
    0x211c280: push   rbx
    0x211c281: mov    rbx,rdi
    0x211c284: lea    rdi,[rbx+0x28]
    0x211c288: call   1e5dea0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211c28d: add    rbx,0x10
    0x211c291: mov    rdi,rbx
    0x211c294: pop    rbx
    0x211c295: jmp    1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x211c280";
}
// XP2 pending 0x211c6f0
GameCore::AI::GovernorAnalysis & GameCore::AI::GovernorAnalysis::operator=(GameCore::AI::GovernorAnalysis &&) {
    /* XP2 assembly
    0x211c6f0: push   r14
    0x211c6f2: push   rbx
    0x211c6f3: push   rax
    0x211c6f4: mov    rbx,rsi
    0x211c6f7: mov    r14,rdi
    0x211c6fa: mov    eax,DWORD PTR [rbx+0x8]
    0x211c6fd: mov    DWORD PTR [r14+0x8],eax
    0x211c701: mov    rax,QWORD PTR [rbx]
    0x211c704: mov    QWORD PTR [r14],rax
    0x211c707: lea    rdi,[r14+0x10]
    0x211c70b: lea    rsi,[rbx+0x10]
    0x211c70f: call   1e21330 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x211c714: lea    rdi,[r14+0x28]
    0x211c718: add    rbx,0x28
    0x211c71c: mov    rsi,rbx
    0x211c71f: call   1fb4650 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x211c724: mov    rax,r14
    0x211c727: add    rsp,0x8
    0x211c72b: pop    rbx
    0x211c72c: pop    r14
    0x211c72e: ret
    */
    throw "TODO: reconstruct 0x211c6f0";
}
// XP2 pending 0x211c8e0
GameCore::AI::GovernorAnalysis::GovernorAnalysis(GameCore::AI::GovernorAnalysis &&) {
    /* XP2 assembly
    0x211c8e0: push   r15
    0x211c8e2: push   r14
    0x211c8e4: push   rbx
    0x211c8e5: mov    r15,rsi
    0x211c8e8: mov    rbx,rdi
    0x211c8eb: mov    eax,DWORD PTR [r15+0x8]
    0x211c8ef: mov    DWORD PTR [rbx+0x8],eax
    0x211c8f2: mov    rax,QWORD PTR [r15]
    0x211c8f5: mov    QWORD PTR [rbx],rax
    0x211c8f8: lea    r14,[rbx+0x10]
    0x211c8fc: lea    rsi,[r15+0x10]
    0x211c900: mov    rdi,r14
    0x211c903: call   1f6db80 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x211c908: add    rbx,0x28
    0x211c90c: add    r15,0x28
    0x211c910: mov    rdi,rbx
    0x211c913: mov    rsi,r15
    0x211c916: call   1e332d0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x211c91b: pop    rbx
    0x211c91c: pop    r14
    0x211c91e: pop    r15
    0x211c920: ret
    0x211c921: mov    rbx,rax
    0x211c924: mov    rdi,r14
    0x211c927: call   1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211c92c: mov    rdi,rbx
    0x211c92f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211c8e0";
}
// XP2 pending 0x211def0
GameCore::AI::GovernorAnalysis & GameCore::AI::GovernorAnalysis::operator=(const GameCore::AI::GovernorAnalysis &) {
    /* XP2 assembly
    0x211def0: push   r14
    0x211def2: push   rbx
    0x211def3: push   rax
    0x211def4: mov    rbx,rsi
    0x211def7: mov    r14,rdi
    0x211defa: mov    eax,DWORD PTR [rbx+0x8]
    0x211defd: mov    DWORD PTR [r14+0x8],eax
    0x211df01: mov    rax,QWORD PTR [rbx]
    0x211df04: mov    QWORD PTR [r14],rax
    0x211df07: lea    rdi,[r14+0x10]
    0x211df0b: lea    rsi,[rbx+0x10]
    0x211df0f: call   1eab500 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211df14: lea    rdi,[r14+0x28]
    0x211df18: add    rbx,0x28
    0x211df1c: mov    rsi,rbx
    0x211df1f: call   1f80c80 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211df24: mov    rax,r14
    0x211df27: add    rsp,0x8
    0x211df2b: pop    rbx
    0x211df2c: pop    r14
    0x211df2e: ret
    */
    throw "TODO: reconstruct 0x211def0";
}
// XP2 pending 0x211df30
GameCore::AI::GovernorAnalysis::GovernorAnalysis(const GameCore::AI::GovernorAnalysis &) {
    /* XP2 assembly
    0x211df30: push   r15
    0x211df32: push   r14
    0x211df34: push   rbx
    0x211df35: mov    r15,rsi
    0x211df38: mov    rbx,rdi
    0x211df3b: mov    eax,DWORD PTR [r15+0x8]
    0x211df3f: mov    DWORD PTR [rbx+0x8],eax
    0x211df42: mov    rax,QWORD PTR [r15]
    0x211df45: mov    QWORD PTR [rbx],rax
    0x211df48: lea    r14,[rbx+0x10]
    0x211df4c: lea    rsi,[r15+0x10]
    0x211df50: mov    rdi,r14
    0x211df53: call   1f5fee0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211df58: add    rbx,0x28
    0x211df5c: add    r15,0x28
    0x211df60: mov    rdi,rbx
    0x211df63: mov    rsi,r15
    0x211df66: call   1e2a0f0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211df6b: pop    rbx
    0x211df6c: pop    r14
    0x211df6e: pop    r15
    0x211df70: ret
    0x211df71: mov    rbx,rax
    0x211df74: mov    rdi,r14
    0x211df77: call   1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x211df7c: mov    rdi,rbx
    0x211df7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211df30";
}
// XP2 pending 0x2116270
GameCore::AI::GovernorAnalysis::GovernorAnalysis() {
    /* XP2 assembly
    0x2116270: push   r14
    0x2116272: push   rbx
    0x2116273: push   rax
    0x2116274: mov    rbx,rdi
    0x2116277: mov    QWORD PTR [rbx],0x0
    0x211627e: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x2116285: lea    r14,[rbx+0x10]
    0x2116289: mov    rdi,r14
    0x211628c: call   1e0b7e0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2116291: add    rbx,0x28
    0x2116295: mov    rdi,rbx
    0x2116298: call   1eb6ee0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x211629d: add    rsp,0x8
    0x21162a1: pop    rbx
    0x21162a2: pop    r14
    0x21162a4: ret
    0x21162a5: mov    rbx,rax
    0x21162a8: mov    rdi,r14
    0x21162ab: call   1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21162b0: mov    rdi,rbx
    0x21162b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2116270";
}
// XP2 pending 0x21162c0
void GameCore::AI::GovernorAnalysis::Initialize(GameCore::GovernorTypes governor, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x21162c0: push   rbx
    0x21162c1: mov    rbx,rdi
    0x21162c4: mov    QWORD PTR [rbx],rdx
    0x21162c7: mov    DWORD PTR [rbx+0x8],esi
    0x21162ca: lea    rdi,[rbx+0x10]
    0x21162ce: call   1fb4560 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21162d3: add    rbx,0x28
    0x21162d7: mov    rdi,rbx
    0x21162da: pop    rbx
    0x21162db: jmp    1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    */
    throw "TODO: reconstruct 0x21162c0";
}
// XP2 pending 0x21162e0
void GameCore::AI::GovernorAnalysis::Evaluate() {
    /* XP2 assembly
    0x21162e0: push   rbp
    0x21162e1: push   r15
    0x21162e3: push   r14
    0x21162e5: push   r13
    0x21162e7: push   r12
    0x21162e9: push   rbx
    0x21162ea: sub    rsp,0x78
    0x21162ee: mov    rbp,rdi
    0x21162f1: cmp    DWORD PTR [rbp+0x8],0xffffffff
    0x21162f5: je     21167a0
    0x21162fb: mov    rdi,QWORD PTR [rbp+0x0]
    0x21162ff: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2116304: lea    rdi,[rsp+0x10]
    0x2116309: mov    rsi,rax
    0x211630c: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2116311: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2116316: mov    rdi,rax
    0x2116319: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x211631e: mov    rdi,rax
    0x2116321: call   1f0f620 <GameCore::AI::GlobalAi::GetGovernorModifierAnalyzers() const@plt>
    0x2116326: mov    QWORD PTR [rsp+0x38],rax
    0x211632b: mov    rdi,QWORD PTR [rbp+0x0]
    0x211632f: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2116334: mov    QWORD PTR [rsp+0x20],rax
    0x2116339: mov    rdi,rax
    0x211633c: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2116341: mov    ebx,eax
    0x2116343: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2116348: mov    rdi,rax
    0x211634b: call   1fb8b70 <GameCore::Player::Manager::GetAliveMinorsCount() const@plt>
    0x2116350: lea    r12d,[rbx+rax*1]
    0x2116354: add    r12d,0x1
    0x2116358: lea    r15,[rbp+0x10]
    0x211635c: lea    r14,[rsp+0x8]
    0x2116361: mov    esi,0xffffffff
    0x2116366: mov    edx,0xffffffff
    0x211636b: mov    rdi,r14
    0x211636e: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x2116373: mov    rdi,r15
    0x2116376: mov    esi,r12d
    0x2116379: mov    rdx,r14
    0x211637c: call   1ea21d0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::Player::CityID const&)@plt>
    0x2116381: lea    rbx,[rbp+0x28]
    0x2116385: lea    r14,[rsp+0x8]
    0x211638a: xor    esi,esi
    0x211638c: mov    rdi,r14
    0x211638f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2116394: mov    QWORD PTR [rsp+0x30],rbx
    0x2116399: mov    rdi,rbx
    0x211639c: mov    esi,r12d
    0x211639f: mov    rdx,r14
    0x21163a2: mov    r14,r15
    0x21163a5: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x21163aa: mov    rdi,QWORD PTR [rbp+0x0]
    0x21163ae: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21163b3: mov    edi,eax
    0x21163b5: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x21163ba: mov    rbx,rax
    0x21163bd: mov    QWORD PTR [rsp+0x18],rbp
    0x21163c2: mov    esi,DWORD PTR [rbp+0x8]
    0x21163c5: mov    rdi,rbx
    0x21163c8: call   1efa200 <GameCore::Player::Governors::HasGovernor(GameCore::GovernorTypes) const@plt>
    0x21163cd: test   al,al
    0x21163cf: jne    21163e9
    0x21163d1: mov    rax,QWORD PTR [rsp+0x18]
    0x21163d6: mov    esi,DWORD PTR [rax+0x8]
    0x21163d9: mov    rdi,rbx
    0x21163dc: call   1f16770 <GameCore::Player::Governors::CanEverAppointGovernor(GameCore::GovernorTypes) const@plt>
    0x21163e1: test   al,al
    0x21163e3: je     21167a0
    0x21163e9: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x21163ee: mov    rcx,QWORD PTR [rsp+0x18]
    0x21163f3: mov    esi,DWORD PTR [rcx+0x8]
    0x21163f6: mov    rdi,rax
    0x21163f9: call   1e401e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::At(unsigned int) const@plt>
    0x21163fe: mov    r13,rax
    0x2116401: mov    rdi,r13
    0x2116404: call   1e550e0 <GameCore::Definition::Governor::GetSecretSocietyCollection() const@plt>
    0x2116409: mov    rbx,rax
    0x211640c: mov    rdi,rbx
    0x211640f: call   1e45860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::begin() const@plt>
    0x2116414: mov    rbp,rax
    0x2116417: mov    rdi,rbx
    0x211641a: call   1f1dd40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::SecretSociety>::end() const@plt>
    0x211641f: mov    r15,rax
    0x2116422: mov    r12d,0x1
    0x2116428: cmp    rbp,r15
    0x211642b: je     2116491
    0x211642d: nop    DWORD PTR [rax]
    0x2116430: cmp    QWORD PTR [rbp+0x0],0x0
    0x2116435: je     2116488
    0x2116437: call   1e8ff20 <GameCore::Game::SecretSocietyManager::Get()@plt>
    0x211643c: mov    rbx,rax
    0x211643f: mov    rdi,QWORD PTR [rbp+0x0]
    0x2116443: call   1eeb9b0 <GameCore::Definition::SecretSociety::GetCollectionIndex() const@plt>
    0x2116448: mov    rdi,rbx
    0x211644b: mov    esi,eax
    0x211644d: call   1f9c350 <GameCore::Game::SecretSocietyManager::GetNumPlayersInSociety(GameCore::SecretSocietyTypes) const@plt>
    0x2116452: mov    r12d,eax
    0x2116455: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x211645a: mov    rdi,rax
    0x211645d: call   1fb95c0 <GameCore::Player::Manager::GetWasEverAliveMajorsCount() const@plt>
    0x2116462: mov    ebx,eax
    0x2116464: call   1e87d90 <GameCore::Definitions::GetSecretSocietyDefinitions()@plt>
    0x2116469: mov    rdi,rax
    0x211646c: call   1f539c0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::SecretSociety>::GetCount() const@plt>
    0x2116471: mov    ecx,eax
    0x2116473: mov    eax,ebx
    0x2116475: cdq
    0x2116476: idiv   ecx
    0x2116478: add    eax,0x1
    0x211647b: cmp    r12d,eax
    0x211647e: jg     21167a0
    0x2116484: add    r12d,0x1
    0x2116488: add    rbp,0x8
    0x211648c: cmp    r15,rbp
    0x211648f: jne    2116430
    0x2116491: mov    QWORD PTR [rsp+0x50],r13
    0x2116496: lea    rbx,[rsp+0x8]
    0x211649b: mov    rdi,rbx
    0x211649e: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x21164a3: xor    esi,esi
    0x21164a5: mov    QWORD PTR [rsp+0x28],r14
    0x21164aa: mov    rdi,r14
    0x21164ad: call   1f3c550 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21164b2: mov    rdi,rax
    0x21164b5: mov    rsi,rbx
    0x21164b8: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x21164bd: mov    rbx,QWORD PTR [rsp+0x18]
    0x21164c2: mov    r13d,DWORD PTR [rbx+0x8]
    0x21164c6: lea    r15,[rsp+0x70]
    0x21164cb: lea    rsi,[rsp+0x10]
    0x21164d0: mov    rdi,r15
    0x21164d3: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21164d8: mov    rbp,QWORD PTR [rbx]
    0x21164db: movsxd rsi,DWORD PTR [rbx+0x8]
    0x21164df: mov    rdi,QWORD PTR [rsp+0x38]
    0x21164e4: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21164e9: lea    r14,[rsp+0x68]
    0x21164ee: mov    ecx,0x0
    0x21164f3: mov    r8d,0x64
    0x21164f9: mov    rdi,r14
    0x21164fc: mov    esi,r13d
    0x21164ff: mov    rdx,r15
    0x2116502: mov    r9,rbp
    0x2116505: push   rax
    0x2116506: push   0x0
    0x2116508: call   1e743a0 <GameCore::AI::ValueManager::Value(GameCore::GovernorTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const*, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x211650d: add    rsp,0x10
    0x2116511: lea    rbx,[rsp+0x48]
    0x2116516: mov    rdi,rbx
    0x2116519: mov    esi,r12d
    0x211651c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2116521: lea    rbp,[rsp+0x8]
    0x2116526: mov    rdi,rbp
    0x2116529: mov    rsi,r14
    0x211652c: mov    rdx,rbx
    0x211652f: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2116534: xor    esi,esi
    0x2116536: mov    rbx,QWORD PTR [rsp+0x30]
    0x211653b: mov    rdi,rbx
    0x211653e: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2116543: mov    rdi,rax
    0x2116546: mov    rsi,rbp
    0x2116549: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211654e: mov    rbp,QWORD PTR [rsp+0x20]
    0x2116553: mov    rdi,rbp
    0x2116556: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x211655b: mov    QWORD PTR [rsp+0x8],rax
    0x2116560: mov    rdi,rbp
    0x2116563: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x2116568: mov    QWORD PTR [rsp+0x48],rax
    0x211656d: lea    rdi,[rsp+0x8]
    0x2116572: lea    rsi,[rsp+0x48]
    0x2116577: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x211657c: test   al,al
    0x211657e: je     2116660
    0x2116584: mov    ebx,0x1
    0x2116589: nop    DWORD PTR [rax+0x0]
    0x2116590: lea    rbp,[rsp+0x8]
    0x2116595: mov    rdi,rbp
    0x2116598: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x211659d: mov    r12,rax
    0x21165a0: lea    rbp,[rsp+0x60]
    0x21165a5: mov    rdi,rbp
    0x21165a8: mov    rsi,r12
    0x21165ab: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21165b0: mov    rdi,QWORD PTR [rsp+0x28]
    0x21165b5: mov    rsi,rbx
    0x21165b8: call   1f3c550 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21165bd: mov    rdi,rax
    0x21165c0: mov    rsi,rbp
    0x21165c3: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x21165c8: mov    rbp,QWORD PTR [rsp+0x18]
    0x21165cd: mov    r13d,DWORD PTR [rbp+0x8]
    0x21165d1: lea    r15,[rsp+0x58]
    0x21165d6: mov    rdi,r15
    0x21165d9: lea    rsi,[rsp+0x10]
    0x21165de: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21165e3: mov    r14,QWORD PTR [rbp+0x0]
    0x21165e7: movsxd rsi,DWORD PTR [rbp+0x8]
    0x21165eb: mov    rdi,QWORD PTR [rsp+0x38]
    0x21165f0: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21165f5: mov    ecx,0x0
    0x21165fa: mov    r8d,0x64
    0x2116600: lea    rbp,[rsp+0x60]
    0x2116605: mov    rdi,rbp
    0x2116608: mov    esi,r13d
    0x211660b: mov    rdx,r15
    0x211660e: mov    r9,r14
    0x2116611: push   rax
    0x2116612: push   r12
    0x2116614: call   1e743a0 <GameCore::AI::ValueManager::Value(GameCore::GovernorTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const*, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2116619: add    rsp,0x10
    0x211661d: mov    rdi,QWORD PTR [rsp+0x30]
    0x2116622: mov    rsi,rbx
    0x2116625: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x211662a: mov    rdi,rax
    0x211662d: mov    rsi,rbp
    0x2116630: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2116635: add    rbx,0x1
    0x2116639: lea    rbp,[rsp+0x8]
    0x211663e: mov    rdi,rbp
    0x2116641: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2116646: mov    rdi,rbp
    0x2116649: lea    rsi,[rsp+0x48]
    0x211664e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2116653: test   al,al
    0x2116655: jne    2116590
    0x211665b: mov    r13d,ebx
    0x211665e: jmp    2116666
    0x2116660: mov    r13d,0x1
    0x2116666: mov    rdi,QWORD PTR [rsp+0x50]
    0x211666b: call   1f1dd80 <GameCore::Definition::Governor::IsAssignCityState() const@plt>
    0x2116670: test   al,al
    0x2116672: je     21167a0
    0x2116678: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x211667d: mov    rdi,rax
    0x2116680: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x2116685: mov    r14,rax
    0x2116688: mov    rdi,r14
    0x211668b: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2116690: mov    rbx,rax
    0x2116693: mov    rdi,r14
    0x2116696: mov    r14,QWORD PTR [rsp+0x28]
    0x211669b: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21166a0: mov    QWORD PTR [rsp+0x20],rax
    0x21166a5: cmp    rbx,rax
    0x21166a8: je     21167a0
    0x21166ae: xchg   ax,ax
    0x21166b0: mov    rdi,QWORD PTR [rbx]
    0x21166b3: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21166b8: mov    rdi,rax
    0x21166bb: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x21166c0: mov    r12,rax
    0x21166c3: test   r12,r12
    0x21166c6: je     211678d
    0x21166cc: mov    rax,QWORD PTR [rsp+0x18]
    0x21166d1: mov    rdi,QWORD PTR [rax]
    0x21166d4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21166d9: mov    rbp,rax
    0x21166dc: mov    rdi,QWORD PTR [rbx]
    0x21166df: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21166e4: mov    rdi,rbp
    0x21166e7: mov    esi,eax
    0x21166e9: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x21166ee: test   al,al
    0x21166f0: je     211678d
    0x21166f6: lea    rbp,[rsp+0x8]
    0x21166fb: mov    rdi,rbp
    0x21166fe: mov    rsi,r12
    0x2116701: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2116706: mov    rdi,r14
    0x2116709: mov    rsi,r13
    0x211670c: call   1f3c550 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2116711: mov    rdi,rax
    0x2116714: mov    rsi,rbp
    0x2116717: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x211671c: mov    r14,QWORD PTR [rsp+0x18]
    0x2116721: mov    ebp,DWORD PTR [r14+0x8]
    0x2116725: lea    rax,[rsp+0x40]
    0x211672a: mov    rdi,rax
    0x211672d: lea    rsi,[rsp+0x10]
    0x2116732: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2116737: mov    r15,QWORD PTR [r14]
    0x211673a: movsxd rsi,DWORD PTR [r14+0x8]
    0x211673e: mov    r14,QWORD PTR [rsp+0x28]
    0x2116743: mov    rdi,QWORD PTR [rsp+0x38]
    0x2116748: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x211674d: mov    ecx,0x0
    0x2116752: mov    r8d,0x64
    0x2116758: lea    rdi,[rsp+0x8]
    0x211675d: mov    esi,ebp
    0x211675f: lea    rdx,[rsp+0x40]
    0x2116764: mov    r9,r15
    0x2116767: push   rax
    0x2116768: push   r12
    0x211676a: call   1e743a0 <GameCore::AI::ValueManager::Value(GameCore::GovernorTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, GameCore::City::Instance const*, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x211676f: add    rsp,0x10
    0x2116773: mov    rdi,QWORD PTR [rsp+0x30]
    0x2116778: mov    rsi,r13
    0x211677b: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2116780: mov    rdi,rax
    0x2116783: lea    rsi,[rsp+0x8]
    0x2116788: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211678d: add    r13,0x1
    0x2116791: add    rbx,0x8
    0x2116795: cmp    QWORD PTR [rsp+0x20],rbx
    0x211679a: jne    21166b0
    0x21167a0: add    rsp,0x78
    0x21167a4: pop    rbx
    0x21167a5: pop    r12
    0x21167a7: pop    r13
    0x21167a9: pop    r14
    0x21167ab: pop    r15
    0x21167ad: pop    rbp
    0x21167ae: ret
    */
    throw "TODO: reconstruct 0x21162e0";
}
// XP2 pending 0x21167b0
GameCore::FixedPoint GameCore::AI::GovernorAnalysis::Value() const {
    /* XP2 assembly
    0x21167b0: push   r15
    0x21167b2: push   r14
    0x21167b4: push   r12
    0x21167b6: push   rbx
    0x21167b7: push   rax
    0x21167b8: mov    r12,rsi
    0x21167bb: mov    r14,rdi
    0x21167be: add    r12,0x28
    0x21167c2: mov    rdi,r12
    0x21167c5: call   1e8d860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21167ca: mov    rbx,rax
    0x21167cd: mov    r15,rbx
    0x21167d0: mov    rdi,r12
    0x21167d3: call   1e5c480 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21167d8: mov    r12,rax
    0x21167db: cmp    rbx,r12
    0x21167de: je     2116820
    0x21167e0: add    rbx,0x4
    0x21167e4: cmp    rbx,r12
    0x21167e7: je     2116820
    0x21167e9: nop    DWORD PTR [rax+0x0]
    0x21167f0: mov    rdi,r15
    0x21167f3: mov    rsi,rbx
    0x21167f6: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21167fb: mov    rsi,rbx
    0x21167fe: test   al,al
    0x2116800: jne    2116805
    0x2116802: mov    rsi,r15
    0x2116805: add    rbx,0x4
    0x2116809: mov    r15,rsi
    0x211680c: cmp    r12,rbx
    0x211680f: jne    21167f0
    0x2116811: test   rsi,rsi
    0x2116814: je     2116828
    0x2116816: mov    rdi,r14
    0x2116819: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211681e: jmp    2116835
    0x2116820: mov    rsi,r15
    0x2116823: test   rsi,rsi
    0x2116826: jne    2116816
    0x2116828: mov    esi,0xffffffff
    0x211682d: mov    rdi,r14
    0x2116830: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2116835: mov    rax,r14
    0x2116838: add    rsp,0x8
    0x211683c: pop    rbx
    0x211683d: pop    r12
    0x211683f: pop    r14
    0x2116841: pop    r15
    0x2116843: ret
    */
    throw "TODO: reconstruct 0x21167b0";
}
// XP2 pending 0x2116850
GameCore::FixedPoint GameCore::AI::GovernorAnalysis::Value(GameCore::Player::CityID cityId) const {
    /* XP2 assembly
    0x2116850: push   r15
    0x2116852: push   r14
    0x2116854: push   r13
    0x2116856: push   r12
    0x2116858: push   rbx
    0x2116859: mov    r12,rdx
    0x211685c: mov    r15,rsi
    0x211685f: mov    r14,rdi
    0x2116862: lea    r13,[r15+0x10]
    0x2116866: mov    rdi,r13
    0x2116869: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x211686e: mov    ebx,eax
    0x2116870: add    r15,0x28
    0x2116874: mov    rdi,r15
    0x2116877: call   1f57860 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x211687c: cmp    ebx,eax
    0x211687e: jne    21168bd
    0x2116880: mov    rdi,r13
    0x2116883: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2116888: test   eax,eax
    0x211688a: je     21168bd
    0x211688c: xor    ebx,ebx
    0x211688e: xchg   ax,ax
    0x2116890: mov    rdi,r13
    0x2116893: mov    rsi,rbx
    0x2116896: call   1e0f130 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x211689b: mov    rdi,rax
    0x211689e: mov    rsi,r12
    0x21168a1: call   1f814a0 <GameCore::Player::ComponentID::operator==(GameCore::Player::ComponentID const&) const@plt>
    0x21168a6: test   al,al
    0x21168a8: jne    21168d7
    0x21168aa: add    rbx,0x1
    0x21168ae: mov    rdi,r13
    0x21168b1: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21168b6: mov    eax,eax
    0x21168b8: cmp    rbx,rax
    0x21168bb: jb     2116890
    0x21168bd: mov    esi,0xffffffff
    0x21168c2: mov    rdi,r14
    0x21168c5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21168ca: mov    rax,r14
    0x21168cd: pop    rbx
    0x21168ce: pop    r12
    0x21168d0: pop    r13
    0x21168d2: pop    r14
    0x21168d4: pop    r15
    0x21168d6: ret
    0x21168d7: mov    rdi,r15
    0x21168da: mov    rsi,rbx
    0x21168dd: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x21168e2: mov    rdi,r14
    0x21168e5: mov    rsi,rax
    0x21168e8: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21168ed: jmp    21168ca
    */
    throw "TODO: reconstruct 0x2116850";
}
// XP2 pending 0x2116130
AutoVariableString GameCore::AI::GovernorAnalysis::toString() const {
    /* XP2 assembly
    0x2116130: push   r14
    0x2116132: push   rbx
    0x2116133: push   rax
    0x2116134: mov    r14,rsi
    0x2116137: mov    rbx,rdi
    0x211613a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x211613f: mov    esi,0x40
    0x2116144: mov    rdi,rbx
    0x2116147: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x211614c: mov    edx,DWORD PTR [r14+0x8]
    0x2116150: lea    rsi,[rip+0xd116f0]        # 2e27847 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x37>
    0x2116157: xor    eax,eax
    0x2116159: mov    rdi,rbx
    0x211615c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2116161: lea    rsi,[rip+0xd116fd]        # 2e27865 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x55>
    0x2116168: mov    rdi,rbx
    0x211616b: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2116170: lea    rsi,[r14+0x10]
    0x2116174: mov    rdi,rbx
    0x2116177: call   1ed8340 <AutoVariableString& operator<< <GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211617c: lea    rsi,[rip+0xd116ee]        # 2e27871 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x61>
    0x2116183: mov    rdi,rbx
    0x2116186: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x211618b: add    r14,0x28
    0x211618f: mov    rdi,rbx
    0x2116192: mov    rsi,r14
    0x2116195: call   1e7b150 <AutoVariableString& operator<< <FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211619a: mov    rax,rbx
    0x211619d: add    rsp,0x8
    0x21161a1: pop    rbx
    0x21161a2: pop    r14
    0x21161a4: ret
    0x21161a5: mov    r14,rax
    0x21161a8: mov    rdi,rbx
    0x21161ab: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21161b0: mov    rdi,r14
    0x21161b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2116130";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GovernorAnalyzer
// XP2 pending 0x2119530
GameCore::AI::GovernorAnalyzer::~GovernorAnalyzer() {
    /* XP2 assembly
    0x2119530: push   rbx
    0x2119531: mov    rbx,rdi
    0x2119534: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2119539: mov    rdi,rbx
    0x211953c: pop    rbx
    0x211953d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2119530";
}
// XP2 pending 0x2116ad0
GameCore::AI::GovernorAnalyzer::GovernorAnalyzer() {
    /* XP2 assembly
    0x2116ad0: push   rbx
    0x2116ad1: mov    rbx,rdi
    0x2116ad4: call   1f4b010 <Platform::Job::Job()@plt>
    0x2116ad9: mov    rax,QWORD PTR [rip+0x1a00ff8]        # 3b17ad8 <vtable for GameCore::AI::GovernorAnalyzer+0xfc3f8>
    0x2116ae0: add    rax,0x10
    0x2116ae4: mov    QWORD PTR [rbx],rax
    0x2116ae7: mov    QWORD PTR [rbx+0x28],0x0
    0x2116aef: mov    WORD PTR [rbx+0x38],0x1
    0x2116af5: pop    rbx
    0x2116af6: ret
    */
    throw "TODO: reconstruct 0x2116ad0";
}
// XP2 pending 0x2116b00
void GameCore::AI::GovernorAnalyzer::Initialize(GameCore::GovernorIndexList<GameCore::AI::GovernorAnalysis> & analyzers, GameCore::GovernorPromotionIndexList<GameCore::AI::GovernorPromotionAnalysis> & promotionAnalyzers, bool canUseGovs) {
    /* XP2 assembly
    0x2116b00: mov    QWORD PTR [rdi+0x28],rsi
    0x2116b04: mov    QWORD PTR [rdi+0x30],rdx
    0x2116b08: mov    BYTE PTR [rdi+0x38],cl
    0x2116b0b: ret
    */
    throw "TODO: reconstruct 0x2116b00";
}
// XP2 pending 0x2116b10
void GameCore::AI::GovernorAnalyzer::Execute(const uint32 nThreadID) {
    /* XP2 assembly
    0x2116b10: push   r15
    0x2116b12: push   r14
    0x2116b14: push   rbx
    0x2116b15: mov    r14,rdi
    0x2116b18: mov    rdi,QWORD PTR [r14+0x28]
    0x2116b1c: test   rdi,rdi
    0x2116b1f: je     2116ba1
    0x2116b25: cmp    BYTE PTR [r14+0x38],0x0
    0x2116b2a: je     2116ba1
    0x2116b2c: call   1e2e7a0 <GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>::edit()@plt>
    0x2116b31: mov    r15,rax
    0x2116b34: mov    rdi,r15
    0x2116b37: call   1eb5000 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2116b3c: mov    rbx,rax
    0x2116b3f: mov    rdi,r15
    0x2116b42: call   1eca9f0 <Types::Vector<GameCore::AI::GovernorAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2116b47: mov    r15,rax
    0x2116b4a: cmp    rbx,r15
    0x2116b4d: je     2116b61
    0x2116b4f: nop
    0x2116b50: mov    rdi,rbx
    0x2116b53: call   1ee9690 <GameCore::AI::GovernorAnalysis::Evaluate()@plt>
    0x2116b58: add    rbx,0x40
    0x2116b5c: cmp    r15,rbx
    0x2116b5f: jne    2116b50
    0x2116b61: mov    rdi,QWORD PTR [r14+0x30]
    0x2116b65: call   1f1d410 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::edit()@plt>
    0x2116b6a: mov    r15,rax
    0x2116b6d: mov    rdi,r15
    0x2116b70: call   1e0dd20 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2116b75: mov    rbx,rax
    0x2116b78: mov    rdi,r15
    0x2116b7b: call   1f28120 <Types::Vector<GameCore::AI::GovernorPromotionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2116b80: mov    r15,rax
    0x2116b83: cmp    rbx,r15
    0x2116b86: je     2116ba1
    0x2116b88: nop    DWORD PTR [rax+rax*1+0x0]
    0x2116b90: mov    rdi,rbx
    0x2116b93: call   1f15060 <GameCore::AI::GovernorPromotionAnalysis::Evaluate()@plt>
    0x2116b98: add    rbx,0x38
    0x2116b9c: cmp    r15,rbx
    0x2116b9f: jne    2116b90
    0x2116ba1: mov    BYTE PTR [r14+0x39],0x1
    0x2116ba6: pop    rbx
    0x2116ba7: pop    r14
    0x2116ba9: pop    r15
    0x2116bab: ret
    */
    throw "TODO: reconstruct 0x2116b10";
}
// XP2 pending 0x211dd70
void GameCore::AI::GovernorAnalyzer::ResetTurn() {
    /* XP2 assembly
    0x211dd70: mov    BYTE PTR [rdi+0x39],0x0
    0x211dd74: ret
    */
    throw "TODO: reconstruct 0x211dd70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::GovernorPromotionAnalysis
// XP2 pending 0x211a090
GameCore::AI::GovernorPromotionAnalysis & GameCore::AI::GovernorPromotionAnalysis::operator=(GameCore::AI::GovernorPromotionAnalysis &&) {
    /* XP2 assembly
    0x211a090: push   r14
    0x211a092: push   rbx
    0x211a093: push   rax
    0x211a094: mov    rbx,rsi
    0x211a097: mov    r14,rdi
    0x211a09a: mov    eax,DWORD PTR [rbx+0x8]
    0x211a09d: mov    DWORD PTR [r14+0x8],eax
    0x211a0a1: mov    rax,QWORD PTR [rbx]
    0x211a0a4: mov    QWORD PTR [r14],rax
    0x211a0a7: lea    rdi,[r14+0x10]
    0x211a0ab: lea    rsi,[rbx+0x10]
    0x211a0af: call   1e9f650 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::operator=(eastl::vector<GameCore::GovernorTypes, eastl::allocator>&&)@plt>
    0x211a0b4: lea    rdi,[r14+0x30]
    0x211a0b8: add    rbx,0x30
    0x211a0bc: mov    rsi,rbx
    0x211a0bf: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211a0c4: mov    rax,r14
    0x211a0c7: add    rsp,0x8
    0x211a0cb: pop    rbx
    0x211a0cc: pop    r14
    0x211a0ce: ret
    */
    throw "TODO: reconstruct 0x211a090";
}
// XP2 pending 0x211a0d0
GameCore::AI::GovernorPromotionAnalysis::~GovernorPromotionAnalysis() {
    /* XP2 assembly
    0x211a0d0: add    rdi,0x10
    0x211a0d4: jmp    1e8b640 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x211a0d0";
}
// XP2 pending 0x211a520
GameCore::AI::GovernorPromotionAnalysis::GovernorPromotionAnalysis(GameCore::AI::GovernorPromotionAnalysis &&) {
    /* XP2 assembly
    0x211a520: push   r15
    0x211a522: push   r14
    0x211a524: push   rbx
    0x211a525: mov    r15,rsi
    0x211a528: mov    rbx,rdi
    0x211a52b: mov    eax,DWORD PTR [r15+0x8]
    0x211a52f: mov    DWORD PTR [rbx+0x8],eax
    0x211a532: mov    rax,QWORD PTR [r15]
    0x211a535: mov    QWORD PTR [rbx],rax
    0x211a538: lea    r14,[rbx+0x10]
    0x211a53c: lea    rsi,[r15+0x10]
    0x211a540: mov    rdi,r14
    0x211a543: call   1e65780 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::vector(eastl::vector<GameCore::GovernorTypes, eastl::allocator>&&)@plt>
    0x211a548: add    rbx,0x30
    0x211a54c: add    r15,0x30
    0x211a550: mov    rdi,rbx
    0x211a553: mov    rsi,r15
    0x211a556: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211a55b: pop    rbx
    0x211a55c: pop    r14
    0x211a55e: pop    r15
    0x211a560: ret
    0x211a561: mov    rbx,rax
    0x211a564: mov    rdi,r14
    0x211a567: call   1e8b640 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::~vector()@plt>
    0x211a56c: mov    rdi,rbx
    0x211a56f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211a520";
}
// XP2 pending 0x211a690
GameCore::AI::GovernorPromotionAnalysis & GameCore::AI::GovernorPromotionAnalysis::operator=(const GameCore::AI::GovernorPromotionAnalysis &) {
    /* XP2 assembly
    0x211a690: push   r14
    0x211a692: push   rbx
    0x211a693: push   rax
    0x211a694: mov    rbx,rsi
    0x211a697: mov    r14,rdi
    0x211a69a: mov    eax,DWORD PTR [rbx+0x8]
    0x211a69d: mov    DWORD PTR [r14+0x8],eax
    0x211a6a1: mov    rax,QWORD PTR [rbx]
    0x211a6a4: mov    QWORD PTR [r14],rax
    0x211a6a7: lea    rdi,[r14+0x10]
    0x211a6ab: lea    rsi,[rbx+0x10]
    0x211a6af: call   1e4adf0 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::operator=(eastl::vector<GameCore::GovernorTypes, eastl::allocator> const&)@plt>
    0x211a6b4: lea    rdi,[r14+0x30]
    0x211a6b8: add    rbx,0x30
    0x211a6bc: mov    rsi,rbx
    0x211a6bf: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211a6c4: mov    rax,r14
    0x211a6c7: add    rsp,0x8
    0x211a6cb: pop    rbx
    0x211a6cc: pop    r14
    0x211a6ce: ret
    */
    throw "TODO: reconstruct 0x211a690";
}
// XP2 pending 0x211a6d0
GameCore::AI::GovernorPromotionAnalysis::GovernorPromotionAnalysis(const GameCore::AI::GovernorPromotionAnalysis &) {
    /* XP2 assembly
    0x211a6d0: push   r15
    0x211a6d2: push   r14
    0x211a6d4: push   rbx
    0x211a6d5: mov    r15,rsi
    0x211a6d8: mov    rbx,rdi
    0x211a6db: mov    eax,DWORD PTR [r15+0x8]
    0x211a6df: mov    DWORD PTR [rbx+0x8],eax
    0x211a6e2: mov    rax,QWORD PTR [r15]
    0x211a6e5: mov    QWORD PTR [rbx],rax
    0x211a6e8: lea    r14,[rbx+0x10]
    0x211a6ec: lea    rsi,[r15+0x10]
    0x211a6f0: mov    rdi,r14
    0x211a6f3: call   1e418b0 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::vector(eastl::vector<GameCore::GovernorTypes, eastl::allocator> const&)@plt>
    0x211a6f8: add    rbx,0x30
    0x211a6fc: add    r15,0x30
    0x211a700: mov    rdi,rbx
    0x211a703: mov    rsi,r15
    0x211a706: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211a70b: pop    rbx
    0x211a70c: pop    r14
    0x211a70e: pop    r15
    0x211a710: ret
    0x211a711: mov    rbx,rax
    0x211a714: mov    rdi,r14
    0x211a717: call   1e8b640 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::~vector()@plt>
    0x211a71c: mov    rdi,rbx
    0x211a71f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x211a6d0";
}
// XP2 pending 0x21168f0
GameCore::AI::GovernorPromotionAnalysis::GovernorPromotionAnalysis() {
    /* XP2 assembly
    0x21168f0: push   r14
    0x21168f2: push   rbx
    0x21168f3: push   rax
    0x21168f4: mov    rbx,rdi
    0x21168f7: mov    QWORD PTR [rbx],0x0
    0x21168fe: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x2116905: lea    r14,[rbx+0x10]
    0x2116909: mov    rdi,r14
    0x211690c: call   1e5f580 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::vector()@plt>
    0x2116911: add    rbx,0x30
    0x2116915: xor    esi,esi
    0x2116917: mov    rdi,rbx
    0x211691a: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211691f: add    rsp,0x8
    0x2116923: pop    rbx
    0x2116924: pop    r14
    0x2116926: ret
    0x2116927: mov    rbx,rax
    0x211692a: mov    rdi,r14
    0x211692d: call   1e8b640 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::~vector()@plt>
    0x2116932: mov    rdi,rbx
    0x2116935: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21168f0";
}
// XP2 pending 0x2116940
void GameCore::AI::GovernorPromotionAnalysis::Initialize(GameCore::GovernorPromotionTypes promotion, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2116940: push   rbp
    0x2116941: push   r15
    0x2116943: push   r14
    0x2116945: push   r13
    0x2116947: push   r12
    0x2116949: push   rbx
    0x211694a: push   rax
    0x211694b: mov    rbp,rdx
    0x211694e: mov    r14,rdi
    0x2116951: mov    QWORD PTR [r14],rbp
    0x2116954: mov    r15d,esi
    0x2116957: mov    DWORD PTR [r14+0x8],r15d
    0x211695b: add    r14,0x10
    0x211695f: mov    rdi,r14
    0x2116962: call   1e976a0 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::clear()@plt>
    0x2116967: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x211696c: mov    rbx,rax
    0x211696f: mov    rdi,rbp
    0x2116972: call   1e0edc0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const*)@plt>
    0x2116977: mov    r12,rax
    0x211697a: mov    rdi,rbx
    0x211697d: call   1e22e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::begin() const@plt>
    0x2116982: mov    rbp,rax
    0x2116985: mov    rdi,rbx
    0x2116988: call   1e50360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::end() const@plt>
    0x211698d: mov    rbx,rax
    0x2116990: cmp    rbp,rbx
    0x2116993: je     21169df
    0x2116995: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21169a0: mov    r13,QWORD PTR [rbp+0x0]
    0x21169a4: mov    rdi,r13
    0x21169a7: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x21169ac: mov    rdi,r12
    0x21169af: mov    esi,eax
    0x21169b1: mov    edx,r15d
    0x21169b4: call   1f66e50 <GameCore::Player::Governors::CanEverEarnPromotion(GameCore::GovernorTypes, GameCore::GovernorPromotionTypes) const@plt>
    0x21169b9: test   al,al
    0x21169bb: je     21169d6
    0x21169bd: mov    rdi,r13
    0x21169c0: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x21169c5: mov    DWORD PTR [rsp+0x4],eax
    0x21169c9: mov    rdi,r14
    0x21169cc: lea    rsi,[rsp+0x4]
    0x21169d1: call   1f84d80 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::push_back(GameCore::GovernorTypes&&)@plt>
    0x21169d6: add    rbp,0x8
    0x21169da: cmp    rbx,rbp
    0x21169dd: jne    21169a0
    0x21169df: add    rsp,0x8
    0x21169e3: pop    rbx
    0x21169e4: pop    r12
    0x21169e6: pop    r13
    0x21169e8: pop    r14
    0x21169ea: pop    r15
    0x21169ec: pop    rbp
    0x21169ed: ret
    */
    throw "TODO: reconstruct 0x2116940";
}
// XP2 pending 0x21169f0
void GameCore::AI::GovernorPromotionAnalysis::Evaluate() {
    /* XP2 assembly
    0x21169f0: push   rbp
    0x21169f1: push   r15
    0x21169f3: push   r14
    0x21169f5: push   r13
    0x21169f7: push   r12
    0x21169f9: push   rbx
    0x21169fa: sub    rsp,0x28
    0x21169fe: mov    rbx,rdi
    0x2116a01: cmp    DWORD PTR [rbx+0x8],0xffffffff
    0x2116a05: je     2116ab2
    0x2116a0b: mov    rdi,QWORD PTR [rbx]
    0x2116a0e: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x2116a13: lea    r14,[rsp+0x20]
    0x2116a18: mov    rdi,r14
    0x2116a1b: mov    rsi,rax
    0x2116a1e: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x2116a23: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2116a28: mov    rdi,rax
    0x2116a2b: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2116a30: mov    rdi,rax
    0x2116a33: call   1ef3d30 <GameCore::AI::GlobalAi::GetGovernorPromotionModifierAnalyzers() const@plt>
    0x2116a38: mov    r15,rax
    0x2116a3b: mov    r13d,DWORD PTR [rbx+0x8]
    0x2116a3f: lea    r12,[rsp+0x10]
    0x2116a44: mov    rdi,r12
    0x2116a47: mov    rsi,r14
    0x2116a4a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2116a4f: mov    r14,QWORD PTR [rbx]
    0x2116a52: movsxd rsi,DWORD PTR [rbx+0x8]
    0x2116a56: mov    rdi,r15
    0x2116a59: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2116a5e: mov    QWORD PTR [rsp],rax
    0x2116a62: lea    rbp,[rsp+0x18]
    0x2116a67: xor    ecx,ecx
    0x2116a69: mov    r8d,0x64
    0x2116a6f: mov    esi,r13d
    0x2116a72: mov    rdi,rbp
    0x2116a75: mov    rdx,r12
    0x2116a78: mov    r9,r14
    0x2116a7b: call   1e1e660 <GameCore::AI::ValueManager::Value(GameCore::GovernorPromotionTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x2116a80: lea    r14,[rsp+0x8]
    0x2116a85: mov    esi,0xa
    0x2116a8a: mov    rdi,r14
    0x2116a8d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2116a92: mov    rdi,rbp
    0x2116a95: mov    rsi,r14
    0x2116a98: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2116a9d: test   al,al
    0x2116a9f: cmovne rbp,r14
    0x2116aa3: add    rbx,0x30
    0x2116aa7: mov    rdi,rbx
    0x2116aaa: mov    rsi,rbp
    0x2116aad: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2116ab2: add    rsp,0x28
    0x2116ab6: pop    rbx
    0x2116ab7: pop    r12
    0x2116ab9: pop    r13
    0x2116abb: pop    r14
    0x2116abd: pop    r15
    0x2116abf: pop    rbp
    0x2116ac0: ret
    */
    throw "TODO: reconstruct 0x21169f0";
}
// XP2 pending 0x2119370
GameCore::FixedPoint GameCore::AI::GovernorPromotionAnalysis::Value() const {
    /* XP2 assembly
    0x2119370: push   rbx
    0x2119371: mov    rbx,rdi
    0x2119374: add    rsi,0x30
    0x2119378: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211937d: mov    rax,rbx
    0x2119380: pop    rbx
    0x2119381: ret
    */
    throw "TODO: reconstruct 0x2119370";
}
// XP2 pending 0x2118030
bool GameCore::AI::GovernorPromotionAnalysis::HasGovernor(GameCore::GovernorTypes eGovernor) const {
    /* XP2 assembly
    0x2118030: push   rbp
    0x2118031: push   r14
    0x2118033: push   rbx
    0x2118034: mov    ebp,esi
    0x2118036: mov    r14,rdi
    0x2118039: add    r14,0x10
    0x211803d: mov    rdi,r14
    0x2118040: call   1e9a930 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::begin() const@plt>
    0x2118045: mov    rbx,rax
    0x2118048: mov    rdi,r14
    0x211804b: call   1e8f0c0 <eastl::vector<GameCore::GovernorTypes, eastl::allocator>::end() const@plt>
    0x2118050: cmp    rbx,rax
    0x2118053: je     211806d
    0x2118055: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2118060: cmp    DWORD PTR [rbx],ebp
    0x2118062: je     2118071
    0x2118064: add    rbx,0x4
    0x2118068: cmp    rax,rbx
    0x211806b: jne    2118060
    0x211806d: xor    eax,eax
    0x211806f: jmp    2118073
    0x2118071: mov    al,0x1
    0x2118073: pop    rbx
    0x2118074: pop    r14
    0x2118076: pop    rbp
    0x2118077: ret
    */
    throw "TODO: reconstruct 0x2118030";
}
// XP2 pending 0x2116210
AutoVariableString GameCore::AI::GovernorPromotionAnalysis::toString() const {
    /* XP2 assembly
    0x2116210: push   rbp
    0x2116211: push   r14
    0x2116213: push   rbx
    0x2116214: mov    rbx,rsi
    0x2116217: mov    r14,rdi
    0x211621a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x211621f: mov    esi,0x40
    0x2116224: mov    rdi,r14
    0x2116227: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x211622c: mov    ebp,DWORD PTR [rbx+0x8]
    0x211622f: add    rbx,0x30
    0x2116233: mov    rdi,rbx
    0x2116236: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x211623b: mov    ecx,eax
    0x211623d: lea    rsi,[rip+0xd11639]        # 2e2787d <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x6d>
    0x2116244: xor    eax,eax
    0x2116246: mov    rdi,r14
    0x2116249: mov    edx,ebp
    0x211624b: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2116250: mov    rax,r14
    0x2116253: pop    rbx
    0x2116254: pop    r14
    0x2116256: pop    rbp
    0x2116257: ret
    0x2116258: mov    rbx,rax
    0x211625b: mov    rdi,r14
    0x211625e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116263: mov    rdi,rbx
    0x2116266: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2116210";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::Governors
// XP2 pending 0x2116bb0
const GameCore::AI::Governors & GameCore::AI::Governors::Get(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2116bb0: push   rbx
    0x2116bb1: mov    ebx,edi
    0x2116bb3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2116bb8: mov    rdi,rax
    0x2116bbb: mov    esi,ebx
    0x2116bbd: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2116bc2: mov    rcx,QWORD PTR [rip+0x1a02c87]        # 3b19850 <GameCore::AI::Governors::ms_uiComponentIndex-0xe640c>
    0x2116bc9: mov    esi,DWORD PTR [rcx]
    0x2116bcb: mov    rdi,rax
    0x2116bce: call   1e191c0 <GameCore::Player::IInstance::GetAIComponentByIndex(unsigned int) const@plt>
    0x2116bd3: pop    rbx
    0x2116bd4: ret
    */
    throw "TODO: reconstruct 0x2116bb0";
}
// XP2 pending 0x2116be0
const GameCore::AI::Governors & GameCore::AI::Governors::Get(const GameCore::Player::IInstance * pkPlayer) {
    /* XP2 assembly
    0x2116be0: push   rax
    0x2116be1: mov    rax,QWORD PTR [rip+0x1a02c68]        # 3b19850 <GameCore::AI::Governors::ms_uiComponentIndex-0xe640c>
    0x2116be8: mov    esi,DWORD PTR [rax]
    0x2116bea: call   1e191c0 <GameCore::Player::IInstance::GetAIComponentByIndex(unsigned int) const@plt>
    0x2116bef: pop    rcx
    0x2116bf0: ret
    */
    throw "TODO: reconstruct 0x2116be0";
}
// XP2 pending 0x2116c00
const GameCore::AI::Governors & GameCore::AI::Governors::Get(const GameCore::Player::IInstance & kPlayer) {
    /* XP2 assembly
    0x2116c00: push   rax
    0x2116c01: mov    rax,QWORD PTR [rip+0x1a02c48]        # 3b19850 <GameCore::AI::Governors::ms_uiComponentIndex-0xe640c>
    0x2116c08: mov    esi,DWORD PTR [rax]
    0x2116c0a: call   1e191c0 <GameCore::Player::IInstance::GetAIComponentByIndex(unsigned int) const@plt>
    0x2116c0f: pop    rcx
    0x2116c10: ret
    */
    throw "TODO: reconstruct 0x2116c00";
}
// XP2 pending 0x2116c20
GameCore::AI::Governors & GameCore::AI::Governors::Edit(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2116c20: push   rbx
    0x2116c21: mov    ebx,edi
    0x2116c23: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2116c28: mov    rdi,rax
    0x2116c2b: mov    esi,ebx
    0x2116c2d: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2116c32: mov    rcx,QWORD PTR [rip+0x1a02c17]        # 3b19850 <GameCore::AI::Governors::ms_uiComponentIndex-0xe640c>
    0x2116c39: mov    esi,DWORD PTR [rcx]
    0x2116c3b: mov    rdi,rax
    0x2116c3e: call   1e8eb20 <GameCore::Player::IInstance::EditAIComponentByIndex(unsigned int)@plt>
    0x2116c43: pop    rbx
    0x2116c44: ret
    */
    throw "TODO: reconstruct 0x2116c20";
}
// XP2 pending 0x2116c50
GameCore::AI::Governors & GameCore::AI::Governors::Edit(GameCore::Player::IInstance * pkPlayer) {
    /* XP2 assembly
    0x2116c50: push   rax
    0x2116c51: mov    rax,QWORD PTR [rip+0x1a02bf8]        # 3b19850 <GameCore::AI::Governors::ms_uiComponentIndex-0xe640c>
    0x2116c58: mov    esi,DWORD PTR [rax]
    0x2116c5a: call   1e8eb20 <GameCore::Player::IInstance::EditAIComponentByIndex(unsigned int)@plt>
    0x2116c5f: pop    rcx
    0x2116c60: ret
    */
    throw "TODO: reconstruct 0x2116c50";
}
// XP2 pending 0x2116c70
GameCore::AI::Governors & GameCore::AI::Governors::Edit(GameCore::Player::IInstance & kPlayer) {
    /* XP2 assembly
    0x2116c70: push   rax
    0x2116c71: mov    rax,QWORD PTR [rip+0x1a02bd8]        # 3b19850 <GameCore::AI::Governors::ms_uiComponentIndex-0xe640c>
    0x2116c78: mov    esi,DWORD PTR [rax]
    0x2116c7a: call   1e8eb20 <GameCore::Player::IInstance::EditAIComponentByIndex(unsigned int)@plt>
    0x2116c7f: pop    rcx
    0x2116c80: ret
    */
    throw "TODO: reconstruct 0x2116c70";
}
// XP2 pending 0x2116c90
void GameCore::AI::Governors::Register(const char * pszComponentID, GameCore::Player::CreateAIComponentFunc kFunc) {
    /* XP2 assembly
    0x2116c90: push   r15
    0x2116c92: push   r14
    0x2116c94: push   r12
    0x2116c96: push   rbx
    0x2116c97: sub    rsp,0x38
    0x2116c9b: mov    rbx,rsi
    0x2116c9e: mov    r14,rdi
    0x2116ca1: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2116ca6: mov    r15,rax
    0x2116ca9: mov    r12,rsp
    0x2116cac: mov    rdi,r12
    0x2116caf: mov    rsi,rbx
    0x2116cb2: call   1e86040 <std::__1::function<GameCore::AI::PlayerComponent* ()>::function(std::__1::function<GameCore::AI::PlayerComponent* ()> const&)@plt>
    0x2116cb7: mov    rdi,r15
    0x2116cba: mov    rsi,r14
    0x2116cbd: mov    rdx,r12
    0x2116cc0: call   1f532d0 <GameCore::Player::Manager::RegisterAIComponent(char const*, std::__1::function<GameCore::AI::PlayerComponent* ()>)@plt>
    0x2116cc5: mov    rcx,QWORD PTR [rip+0x1a02b84]        # 3b19850 <GameCore::AI::Governors::ms_uiComponentIndex-0xe640c>
    0x2116ccc: mov    DWORD PTR [rcx],eax
    0x2116cce: mov    rdi,rsp
    0x2116cd1: call   1e98640 <std::__1::function<GameCore::AI::PlayerComponent* ()>::~function()@plt>
    0x2116cd6: add    rsp,0x38
    0x2116cda: pop    rbx
    0x2116cdb: pop    r12
    0x2116cdd: pop    r14
    0x2116cdf: pop    r15
    0x2116ce1: ret
    0x2116ce2: mov    rbx,rax
    0x2116ce5: mov    rdi,rsp
    0x2116ce8: call   1e98640 <std::__1::function<GameCore::AI::PlayerComponent* ()>::~function()@plt>
    0x2116ced: mov    rdi,rbx
    0x2116cf0: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2116c90";
}
// XP2 pending 0x2116d00
GameCore::AI::Governors * GameCore::AI::Governors::Create() {
    /* XP2 assembly
    0x2116d00: push   rbp
    0x2116d01: push   r14
    0x2116d03: push   rbx
    0x2116d04: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2116d09: mov    ebp,eax
    0x2116d0b: lea    rdx,[rip+0xd10b8e]        # 2e278a0 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x90>
    0x2116d12: mov    edi,0x1f8
    0x2116d17: mov    ecx,0x186
    0x2116d1c: mov    r8d,0x33
    0x2116d22: xor    r9d,r9d
    0x2116d25: mov    esi,ebp
    0x2116d27: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2116d2c: mov    rbx,rax
    0x2116d2f: mov    rdi,rbx
    0x2116d32: call   1e42e90 <GameCore::AI::Governors::Governors()@plt>
    0x2116d37: mov    rax,rbx
    0x2116d3a: pop    rbx
    0x2116d3b: pop    r14
    0x2116d3d: pop    rbp
    0x2116d3e: ret
    0x2116d3f: mov    r14,rax
    0x2116d42: lea    rdx,[rip+0xd10b57]        # 2e278a0 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x90>
    0x2116d49: mov    ecx,0x186
    0x2116d4e: mov    r8d,0x33
    0x2116d54: xor    r9d,r9d
    0x2116d57: mov    rdi,rbx
    0x2116d5a: mov    esi,ebp
    0x2116d5c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2116d61: mov    rdi,r14
    0x2116d64: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2116d00";
}
// XP2 pending 0x2116d70
GameCore::AI::Governors::Governors() {
    /* XP2 assembly
    0x2116d70: push   rbp
    0x2116d71: push   r15
    0x2116d73: push   r14
    0x2116d75: push   r13
    0x2116d77: push   r12
    0x2116d79: push   rbx
    0x2116d7a: sub    rsp,0x48
    0x2116d7e: mov    r15,rdi
    0x2116d81: call   1eb2da0 <GameCore::AI::PlayerComponent::PlayerComponent()@plt>
    0x2116d86: mov    rax,QWORD PTR [rip+0x1a0aa4b]        # 3b217d8 <vtable for GameCore::AI::Governors+0x1060d0>
    0x2116d8d: add    rax,0x10
    0x2116d91: mov    QWORD PTR [r15],rax
    0x2116d94: lea    rsi,[rip+0xd10b4d]        # 2e278e8 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0xd8>
    0x2116d9b: lea    rdi,[rsp+0x10]
    0x2116da0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2116da5: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2116daa: lea    r14,[r15+0x8]
    0x2116dae: lea    rdx,[rsp+0x10]
    0x2116db3: mov    rdi,r14
    0x2116db6: mov    rsi,r15
    0x2116db9: mov    rcx,rax
    0x2116dbc: call   1edfb60 <FAutoArchiveClassContainer<GameCore::AI::Governors>::FAutoArchiveClassContainer(GameCore::AI::Governors&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2116dc1: lea    rdi,[rsp+0x10]
    0x2116dc6: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116dcb: lea    rdi,[r15+0xa0]
    0x2116dd2: mov    QWORD PTR [rsp+0x40],rdi
    0x2116dd7: call   1efd710 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr()@plt>
    0x2116ddc: lea    rbp,[r15+0xa8]
    0x2116de3: mov    rdi,rbp
    0x2116de6: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2116deb: lea    rbx,[r15+0xb8]
    0x2116df2: mov    rdi,rbx
    0x2116df5: mov    QWORD PTR [rsp+0x38],rbp
    0x2116dfa: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2116dff: mov    QWORD PTR [rsp+0x30],rbx
    0x2116e04: lea    rbp,[r15+0xc8]
    0x2116e0b: mov    rdi,rbp
    0x2116e0e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2116e13: lea    rbx,[r15+0xd8]
    0x2116e1a: mov    rdi,rbx
    0x2116e1d: call   1f324c0 <GameCore::AI::GovernorAnalyzer::GovernorAnalyzer()@plt>
    0x2116e22: lea    rsi,[rip+0xce5a9e]        # 2dfc8c7 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xf7>
    0x2116e29: lea    rdi,[rsp+0x10]
    0x2116e2e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2116e33: lea    r12,[r15+0x118]
    0x2116e3a: mov    BYTE PTR [rsp+0x7],0x0
    0x2116e3f: lea    rsi,[rsp+0x10]
    0x2116e44: lea    rcx,[rsp+0x7]
    0x2116e49: xor    r8d,r8d
    0x2116e4c: mov    rdi,r12
    0x2116e4f: mov    rdx,r14
    0x2116e52: call   1efe7b0 <FAutoVariable<bool, GameCore::AI::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2116e57: lea    rdi,[rsp+0x10]
    0x2116e5c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116e61: lea    rsi,[rip+0xd10a8e]        # 2e278f6 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0xe6>
    0x2116e68: lea    rdi,[rsp+0x10]
    0x2116e6d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2116e72: lea    r13,[r15+0x130]
    0x2116e79: lea    rsi,[rsp+0x10]
    0x2116e7e: mov    rdi,r13
    0x2116e81: mov    rdx,r14
    0x2116e84: call   1e57380 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>, GameCore::AI::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2116e89: lea    rdi,[rsp+0x10]
    0x2116e8e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116e93: lea    rsi,[rip+0xd10a70]        # 2e2790a <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0xfa>
    0x2116e9a: lea    rdi,[rsp+0x10]
    0x2116e9f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2116ea4: lea    rdi,[r15+0x198]
    0x2116eab: lea    rsi,[rsp+0x10]
    0x2116eb0: mov    rdx,r14
    0x2116eb3: call   1e5b440 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>, GameCore::AI::Governors>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2116eb8: lea    rdi,[rsp+0x10]
    0x2116ebd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116ec2: add    rsp,0x48
    0x2116ec6: pop    rbx
    0x2116ec7: pop    r12
    0x2116ec9: pop    r13
    0x2116ecb: pop    r14
    0x2116ecd: pop    r15
    0x2116ecf: pop    rbp
    0x2116ed0: ret
    0x2116ed1: mov    QWORD PTR [rsp+0x8],rax
    0x2116ed6: lea    rdi,[rsp+0x10]
    0x2116edb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116ee0: jmp    2116ee7
    0x2116ee2: mov    QWORD PTR [rsp+0x8],rax
    0x2116ee7: mov    rdi,r13
    0x2116eea: call   1f08b20 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>, GameCore::AI::Governors>::~FAutoVariable()@plt>
    0x2116eef: jmp    2116f07
    0x2116ef1: mov    QWORD PTR [rsp+0x8],rax
    0x2116ef6: lea    rdi,[rsp+0x10]
    0x2116efb: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116f00: jmp    2116f07
    0x2116f02: mov    QWORD PTR [rsp+0x8],rax
    0x2116f07: mov    rdi,r12
    0x2116f0a: call   1f729b0 <FAutoVariable<bool, GameCore::AI::Governors>::~FAutoVariable()@plt>
    0x2116f0f: jmp    2116f27
    0x2116f11: mov    QWORD PTR [rsp+0x8],rax
    0x2116f16: lea    rdi,[rsp+0x10]
    0x2116f1b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116f20: jmp    2116f27
    0x2116f22: mov    QWORD PTR [rsp+0x8],rax
    0x2116f27: mov    rdi,rbx
    0x2116f2a: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2116f2f: mov    rdi,rbp
    0x2116f32: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2116f37: mov    rdi,QWORD PTR [rsp+0x30]
    0x2116f3c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2116f41: mov    rdi,QWORD PTR [rsp+0x38]
    0x2116f46: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2116f4b: mov    rdi,QWORD PTR [rsp+0x40]
    0x2116f50: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2116f55: mov    rdi,r14
    0x2116f58: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2116f5d: mov    rdi,r15
    0x2116f60: call   1eb8b40 <GameCore::AI::PlayerComponent::~PlayerComponent()@plt>
    0x2116f65: mov    rdi,QWORD PTR [rsp+0x8]
    0x2116f6a: call   1f76d40 <_Unwind_Resume@plt>
    0x2116f6f: mov    QWORD PTR [rsp+0x8],rax
    0x2116f74: jmp    2116f2f
    0x2116f76: mov    QWORD PTR [rsp+0x8],rax
    0x2116f7b: jmp    2116f37
    0x2116f7d: mov    QWORD PTR [rsp+0x8],rax
    0x2116f82: jmp    2116f41
    0x2116f84: mov    QWORD PTR [rsp+0x8],rax
    0x2116f89: jmp    2116f4b
    0x2116f8b: mov    QWORD PTR [rsp+0x8],rax
    0x2116f90: jmp    2116f5d
    0x2116f92: mov    QWORD PTR [rsp+0x8],rax
    0x2116f97: lea    rdi,[rsp+0x10]
    0x2116f9c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2116fa1: jmp    2116f5d
    */
    throw "TODO: reconstruct 0x2116d70";
}
// XP2 pending 0x2116fb0
GameCore::AI::Governors::~Governors() {
    /* XP2 assembly
    0x2116fb0: push   rbx
    0x2116fb1: mov    rbx,rdi
    0x2116fb4: mov    rax,QWORD PTR [rip+0x1a0a81d]        # 3b217d8 <vtable for GameCore::AI::Governors+0x1060d0>
    0x2116fbb: add    rax,0x10
    0x2116fbf: mov    QWORD PTR [rbx],rax
    0x2116fc2: lea    rdi,[rbx+0x198]
    0x2116fc9: call   1e9ca70 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>, GameCore::AI::Governors>::~FAutoVariable()@plt>
    0x2116fce: lea    rdi,[rbx+0x130]
    0x2116fd5: call   1f08b20 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>, GameCore::AI::Governors>::~FAutoVariable()@plt>
    0x2116fda: lea    rdi,[rbx+0x118]
    0x2116fe1: call   1f729b0 <FAutoVariable<bool, GameCore::AI::Governors>::~FAutoVariable()@plt>
    0x2116fe6: lea    rdi,[rbx+0xd8]
    0x2116fed: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2116ff2: lea    rdi,[rbx+0xc8]
    0x2116ff9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2116ffe: lea    rdi,[rbx+0xb8]
    0x2117005: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x211700a: lea    rdi,[rbx+0xa8]
    0x2117011: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2117016: lea    rdi,[rbx+0xa0]
    0x211701d: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2117022: lea    rdi,[rbx+0x8]
    0x2117026: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x211702b: mov    rdi,rbx
    0x211702e: pop    rbx
    0x211702f: jmp    1eb8b40 <GameCore::AI::PlayerComponent::~PlayerComponent()@plt>
    */
    throw "TODO: reconstruct 0x2116fb0";
}
// XP2 pending 0x2117040
GameCore::AI::Governors::~Governors() {
    /* XP2 assembly
    0x2117040: push   rbx
    0x2117041: mov    rbx,rdi
    0x2117044: call   1e2cbf0 <GameCore::AI::Governors::~Governors()@plt>
    0x2117049: mov    rdi,rbx
    0x211704c: pop    rbx
    0x211704d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2117040";
}
// XP2 pending 0x2117060
void GameCore::AI::Governors::Initialize(GameCore::Player::IInstance * player) {
    /* XP2 assembly
    0x2117060: push   r14
    0x2117062: push   rbx
    0x2117063: push   rax
    0x2117064: mov    rbx,rdi
    0x2117067: mov    r14,rsp
    0x211706a: mov    rdi,r14
    0x211706d: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x2117072: lea    rdi,[rbx+0xa0]
    0x2117079: mov    rsi,r14
    0x211707c: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x2117081: mov    rdi,r14
    0x2117084: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2117089: mov    rdi,rbx
    0x211708c: call   1e54680 <GameCore::AI::Governors::InitArchive()@plt>
    0x2117091: mov    rdi,rbx
    0x2117094: call   1f30f70 <GameCore::AI::Governors::InitializeLists()@plt>
    0x2117099: add    rsp,0x8
    0x211709d: pop    rbx
    0x211709e: pop    r14
    0x21170a0: ret
    */
    throw "TODO: reconstruct 0x2117060";
}
// XP2 pending 0x21170b0
void GameCore::AI::Governors::Uninitialize() {
    /* XP2 assembly
    0x21170b0: push   r14
    0x21170b2: push   rbx
    0x21170b3: push   rax
    0x21170b4: mov    rbx,rdi
    0x21170b7: lea    rdi,[rbx+0x8]
    0x21170bb: mov    esi,0xffffffff
    0x21170c0: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x21170c5: lea    rdi,[rbx+0xa8]
    0x21170cc: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x21170d1: lea    rdi,[rbx+0xb8]
    0x21170d8: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x21170dd: lea    rdi,[rbx+0xc8]
    0x21170e4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x21170e9: mov    r14,rsp
    0x21170ec: xor    esi,esi
    0x21170ee: mov    rdi,r14
    0x21170f1: call   1f18c60 <GameCore::ParentPtr<GameCore::Player::Instance>::ParentPtr(GameCore::Player::Instance*)@plt>
    0x21170f6: add    rbx,0xa0
    0x21170fd: mov    rdi,rbx
    0x2117100: mov    rsi,r14
    0x2117103: call   1efe620 <GameCore::ParentPtr<GameCore::Player::Instance>::operator=(GameCore::ParentPtr<GameCore::Player::Instance> const&)@plt>
    0x2117108: mov    rdi,r14
    0x211710b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2117110: add    rsp,0x8
    0x2117114: pop    rbx
    0x2117115: pop    r14
    0x2117117: ret
    */
    throw "TODO: reconstruct 0x21170b0";
}
// XP2 pending 0x2117120
void GameCore::AI::Governors::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x2117120: push   rbp
    0x2117121: push   r15
    0x2117123: push   r14
    0x2117125: push   r13
    0x2117127: push   r12
    0x2117129: push   rbx
    0x211712a: sub    rsp,0x168
    0x2117131: mov    r15,rdi
    0x2117134: cmp    esi,0x2
    0x2117137: jne    21175fe
    0x211713d: mov    rdi,r15
    0x2117140: call   1ee66c0 <GameCore::AI::Governors::LogGovernorAnalysis() const@plt>
    0x2117145: lea    r14,[r15+0xa0]
    0x211714c: mov    rdi,r14
    0x211714f: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2117154: mov    rdi,rax
    0x2117157: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x211715c: test   al,al
    0x211715e: jne    21175fe
    0x2117164: mov    rdi,r14
    0x2117167: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x211716c: mov    rdi,rax
    0x211716f: call   1e0edc0 <GameCore::Player::Governors::Get(GameCore::Player::IInstance const*)@plt>
    0x2117174: mov    r13,rax
    0x2117177: lea    rdi,[rsp+0x8]
    0x211717c: xor    esi,esi
    0x211717e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2117183: mov    rdi,r13
    0x2117186: call   1e67980 <GameCore::Player::Governors::CanAppoint() const@plt>
    0x211718b: test   al,al
    0x211718d: jne    211719f
    0x211718f: mov    rdi,r13
    0x2117192: call   1f31c60 <GameCore::Player::Governors::CanPromote() const@plt>
    0x2117197: test   al,al
    0x2117199: je     21175f6
    0x211719f: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x21171a4: mov    rbx,rax
    0x21171a7: call   1e47910 <GameCore::Definitions::GetGovernorPromotionDefinitions()@plt>
    0x21171ac: mov    rdi,rbx
    0x21171af: call   1e22e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::begin() const@plt>
    0x21171b4: mov    rbp,rax
    0x21171b7: mov    QWORD PTR [rsp+0x38],rbx
    0x21171bc: mov    rdi,rbx
    0x21171bf: call   1e50360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::end() const@plt>
    0x21171c4: mov    rcx,rbp
    0x21171c7: cmp    rbp,rax
    0x21171ca: je     21175f6
    0x21171d0: mov    QWORD PTR [rsp+0x28],r14
    0x21171d5: lea    rax,[r15+0x140]
    0x21171dc: mov    QWORD PTR [rsp+0x20],rax
    0x21171e1: mov    QWORD PTR [rsp+0x30],r15
    0x21171e6: lea    rbx,[r15+0x1a8]
    0x21171ed: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x21171f5: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x21171fd: mov    rbp,rcx
    0x2117200: mov    QWORD PTR [rsp+0x18],rbx
    0x2117205: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2117210: mov    rdi,QWORD PTR [rbp+0x0]
    0x2117214: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x2117219: mov    r12d,eax
    0x211721c: mov    rdi,r13
    0x211721f: mov    esi,r12d
    0x2117222: call   1efa200 <GameCore::Player::Governors::HasGovernor(GameCore::GovernorTypes) const@plt>
    0x2117227: test   al,al
    0x2117229: mov    QWORD PTR [rsp+0x40],rbp
    0x211722e: je     21173c0
    0x2117234: mov    rdi,QWORD PTR [rbp+0x0]
    0x2117238: call   1f18320 <GameCore::Definition::Governor::GetPromotionCollection() const@plt>
    0x211723d: mov    rbx,rax
    0x2117240: mov    rdi,rbx
    0x2117243: call   1e992a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::begin() const@plt>
    0x2117248: mov    rbp,rax
    0x211724b: mov    rdi,rbx
    0x211724e: call   1efe5c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::end() const@plt>
    0x2117253: mov    r15,rax
    0x2117256: cmp    rbp,r15
    0x2117259: je     2117428
    0x211725f: mov    rbx,QWORD PTR [rsp+0x18]
    0x2117264: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2117270: mov    rdi,QWORD PTR [rbp+0x0]
    0x2117274: test   rdi,rdi
    0x2117277: je     21173b0
    0x211727d: mov    r14,r13
    0x2117280: call   1f9a420 <GameCore::Definition::GovernorPromotion::GetCollectionIndex() const@plt>
    0x2117285: mov    rdi,rbx
    0x2117288: mov    esi,eax
    0x211728a: call   1f924e0 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::operator[](int) const@plt>
    0x211728f: lea    r13,[rsp+0x50]
    0x2117294: mov    rdi,r13
    0x2117297: mov    rsi,rax
    0x211729a: call   1ea4760 <GameCore::AI::GovernorPromotionAnalysis::Value() const@plt>
    0x211729f: mov    rdi,r13
    0x21172a2: lea    rsi,[rsp+0x8]
    0x21172a7: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21172ac: mov    r13,r14
    0x21172af: test   al,al
    0x21172b1: je     21173b0
    0x21172b7: mov    rdi,r13
    0x21172ba: mov    esi,r12d
    0x21172bd: call   1f0fde0 <GameCore::Player::Governors::GetGovernor(GameCore::GovernorTypes) const@plt>
    0x21172c2: test   rax,rax
    0x21172c5: je     21173b0
    0x21172cb: mov    rdi,r13
    0x21172ce: mov    esi,r12d
    0x21172d1: call   1f0fde0 <GameCore::Player::Governors::GetGovernor(GameCore::GovernorTypes) const@plt>
    0x21172d6: mov    rbx,rax
    0x21172d9: mov    rdi,QWORD PTR [rbp+0x0]
    0x21172dd: call   1f9a420 <GameCore::Definition::GovernorPromotion::GetCollectionIndex() const@plt>
    0x21172e2: mov    rdi,rbx
    0x21172e5: mov    esi,eax
    0x21172e7: call   1e76ef0 <GameCore::Governor::Instance::HasPromotion(GameCore::GovernorPromotionTypes) const@plt>
    0x21172ec: test   al,al
    0x21172ee: jne    21173a0
    0x21172f4: mov    rdi,r13
    0x21172f7: mov    esi,r12d
    0x21172fa: call   1f0fde0 <GameCore::Player::Governors::GetGovernor(GameCore::GovernorTypes) const@plt>
    0x21172ff: mov    rbx,rax
    0x2117302: mov    rdi,QWORD PTR [rbp+0x0]
    0x2117306: call   1f9a420 <GameCore::Definition::GovernorPromotion::GetCollectionIndex() const@plt>
    0x211730b: mov    rdi,r13
    0x211730e: mov    rsi,rbx
    0x2117311: mov    edx,eax
    0x2117313: call   1f1a850 <GameCore::Player::Governors::CanEarnPromotion(GameCore::Governor::Instance const*, GameCore::GovernorPromotionTypes) const@plt>
    0x2117318: test   al,al
    0x211731a: je     21173a0
    0x2117320: mov    rdi,QWORD PTR [rbp+0x0]
    0x2117324: call   1f9a420 <GameCore::Definition::GovernorPromotion::GetCollectionIndex() const@plt>
    0x2117329: mov    rbx,QWORD PTR [rsp+0x18]
    0x211732e: mov    rdi,rbx
    0x2117331: mov    esi,eax
    0x2117333: call   1f924e0 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::operator[](int) const@plt>
    0x2117338: lea    r14,[rsp+0x48]
    0x211733d: mov    rdi,r14
    0x2117340: mov    rsi,rax
    0x2117343: call   1ea4760 <GameCore::AI::GovernorPromotionAnalysis::Value() const@plt>
    0x2117348: mov    rdi,r14
    0x211734b: lea    rsi,[rsp+0x8]
    0x2117350: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2117355: test   al,al
    0x2117357: je     21173b0
    0x2117359: mov    rdi,QWORD PTR [rbp+0x0]
    0x211735d: call   1f9a420 <GameCore::Definition::GovernorPromotion::GetCollectionIndex() const@plt>
    0x2117362: mov    rdi,rbx
    0x2117365: mov    esi,eax
    0x2117367: call   1f924e0 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::operator[](int) const@plt>
    0x211736c: lea    r14,[rsp+0xf8]
    0x2117374: mov    rdi,r14
    0x2117377: mov    rsi,rax
    0x211737a: call   1ea4760 <GameCore::AI::GovernorPromotionAnalysis::Value() const@plt>
    0x211737f: lea    rdi,[rsp+0x8]
    0x2117384: mov    rsi,r14
    0x2117387: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211738c: mov    rdi,QWORD PTR [rbp+0x0]
    0x2117390: call   1f9a420 <GameCore::Definition::GovernorPromotion::GetCollectionIndex() const@plt>
    0x2117395: mov    DWORD PTR [rsp+0x10],eax
    0x2117399: mov    DWORD PTR [rsp+0x14],r12d
    0x211739e: jmp    21173b0
    0x21173a0: mov    rbx,QWORD PTR [rsp+0x18]
    0x21173a5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21173b0: add    rbp,0x8
    0x21173b4: cmp    r15,rbp
    0x21173b7: jne    2117270
    0x21173bd: jmp    2117428
    0x21173bf: nop
    0x21173c0: mov    rdi,QWORD PTR [rsp+0x20]
    0x21173c5: mov    esi,r12d
    0x21173c8: call   1f4cd70 <GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>::operator[](int) const@plt>
    0x21173cd: lea    rbp,[rsp+0x58]
    0x21173d2: mov    rdi,rbp
    0x21173d5: mov    rsi,rax
    0x21173d8: call   1e6bee0 <GameCore::AI::GovernorAnalysis::Value() const@plt>
    0x21173dd: mov    rdi,rbp
    0x21173e0: lea    rsi,[rsp+0x8]
    0x21173e5: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21173ea: test   al,al
    0x21173ec: je     2117428
    0x21173ee: mov    rdi,QWORD PTR [rsp+0x20]
    0x21173f3: mov    esi,r12d
    0x21173f6: call   1f4cd70 <GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>::operator[](int) const@plt>
    0x21173fb: lea    rbp,[rsp+0xf8]
    0x2117403: mov    rdi,rbp
    0x2117406: mov    rsi,rax
    0x2117409: call   1e6bee0 <GameCore::AI::GovernorAnalysis::Value() const@plt>
    0x211740e: lea    rdi,[rsp+0x8]
    0x2117413: mov    rsi,rbp
    0x2117416: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211741b: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x2117423: mov    DWORD PTR [rsp+0x14],r12d
    0x2117428: mov    rbp,QWORD PTR [rsp+0x40]
    0x211742d: add    rbp,0x8
    0x2117431: mov    rdi,QWORD PTR [rsp+0x38]
    0x2117436: call   1e50360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::end() const@plt>
    0x211743b: cmp    rbp,rax
    0x211743e: jne    2117210
    0x2117444: mov    ebx,DWORD PTR [rsp+0x14]
    0x2117448: cmp    ebx,0xffffffff
    0x211744b: mov    r15,QWORD PTR [rsp+0x30]
    0x2117450: mov    r14,QWORD PTR [rsp+0x28]
    0x2117455: je     21175f6
    0x211745b: mov    ebp,DWORD PTR [rsp+0x10]
    0x211745f: lea    rdi,[rsp+0xa8]
    0x2117467: cmp    ebp,0xffffffff
    0x211746a: je     211752e
    0x2117470: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x2117475: lea    rdi,[rsp+0x60]
    0x211747a: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x211747f: lea    rdi,[rsp+0x60]
    0x2117484: mov    esi,0xaf5e1625
    0x2117489: mov    edx,ebx
    0x211748b: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x2117490: lea    rdi,[rsp+0x60]
    0x2117495: mov    esi,0x6d4bd4ea
    0x211749a: mov    edx,ebp
    0x211749c: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x21174a1: mov    rdi,r14
    0x21174a4: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21174a9: mov    rdi,rax
    0x21174ac: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21174b1: lea    rdx,[rsp+0x60]
    0x21174b6: lea    rcx,[rsp+0xa8]
    0x21174be: mov    esi,0x7d3da99d
    0x21174c3: mov    edi,eax
    0x21174c5: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x21174ca: mov    rdi,r14
    0x21174cd: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21174d2: mov    rdi,rax
    0x21174d5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21174da: lea    rsi,[rsp+0xa8]
    0x21174e2: xor    edx,edx
    0x21174e4: xor    ecx,ecx
    0x21174e6: mov    edi,eax
    0x21174e8: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x21174ed: test   al,al
    0x21174ef: je     21175df
    0x21174f5: mov    rdi,r14
    0x21174f8: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21174fd: mov    rdi,rax
    0x2117500: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2117505: lea    rdi,[rsp+0xf8]
    0x211750d: lea    rdx,[rsp+0xa8]
    0x2117515: mov    esi,eax
    0x2117517: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x211751c: lea    rdi,[rsp+0xf8]
    0x2117524: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x2117529: jmp    21175d2
    0x211752e: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x2117533: lea    rdi,[rsp+0x60]
    0x2117538: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x211753d: lea    rdi,[rsp+0x60]
    0x2117542: mov    esi,0xaf5e1625
    0x2117547: mov    edx,ebx
    0x2117549: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x211754e: mov    rdi,r14
    0x2117551: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2117556: mov    rdi,rax
    0x2117559: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x211755e: lea    rdx,[rsp+0x60]
    0x2117563: lea    rcx,[rsp+0xa8]
    0x211756b: mov    esi,0xa68659ab
    0x2117570: mov    edi,eax
    0x2117572: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x2117577: mov    rdi,r14
    0x211757a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x211757f: mov    rdi,rax
    0x2117582: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2117587: lea    rsi,[rsp+0xa8]
    0x211758f: xor    edx,edx
    0x2117591: xor    ecx,ecx
    0x2117593: mov    edi,eax
    0x2117595: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x211759a: test   al,al
    0x211759c: je     21175df
    0x211759e: mov    rdi,r14
    0x21175a1: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21175a6: mov    rdi,rax
    0x21175a9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21175ae: lea    rdi,[rsp+0xf8]
    0x21175b6: lea    rdx,[rsp+0xa8]
    0x21175be: mov    esi,eax
    0x21175c0: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x21175c5: lea    rdi,[rsp+0xf8]
    0x21175cd: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x21175d2: lea    rdi,[rsp+0xf8]
    0x21175da: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x21175df: lea    rdi,[rsp+0x60]
    0x21175e4: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x21175e9: lea    rdi,[rsp+0xa8]
    0x21175f1: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x21175f6: mov    rdi,r15
    0x21175f9: call   1e552c0 <GameCore::AI::Governors::DoKnapsackAssignments()@plt>
    0x21175fe: add    rsp,0x168
    0x2117605: pop    rbx
    0x2117606: pop    r12
    0x2117608: pop    r13
    0x211760a: pop    r14
    0x211760c: pop    r15
    0x211760e: pop    rbp
    0x211760f: ret
    0x2117610: jmp    2117612
    0x2117612: mov    rbx,rax
    0x2117615: lea    rdi,[rsp+0xf8]
    0x211761d: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2117622: jmp    2117637
    0x2117624: jmp    2117634
    0x2117626: mov    rbx,rax
    0x2117629: jmp    2117641
    0x211762b: jmp    2117634
    0x211762d: mov    rbx,rax
    0x2117630: jmp    2117641
    0x2117632: jmp    2117634
    0x2117634: mov    rbx,rax
    0x2117637: lea    rdi,[rsp+0x60]
    0x211763c: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2117641: lea    rdi,[rsp+0xa8]
    0x2117649: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x211764e: mov    rdi,rbx
    0x2117651: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2117120";
}
// XP2 pending 0x2117eb0
GameCore::FixedPoint GameCore::AI::Governors::BestGovernorValue() const {
    /* XP2 assembly
    0x2117eb0: push   rbp
    0x2117eb1: push   r15
    0x2117eb3: push   r14
    0x2117eb5: push   r13
    0x2117eb7: push   r12
    0x2117eb9: push   rbx
    0x2117eba: sub    rsp,0x38
    0x2117ebe: mov    rbx,rdi
    0x2117ec1: mov    r14,rsi
    0x2117ec4: lea    rdi,[rsi+0xa0]
    0x2117ecb: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x2117ed0: mov    rdi,rax
    0x2117ed3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2117ed8: mov    edi,eax
    0x2117eda: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x2117edf: mov    QWORD PTR [rsp+0x18],rax
    0x2117ee4: xor    ebp,ebp
    0x2117ee6: xor    esi,esi
    0x2117ee8: mov    rdi,rbx
    0x2117eeb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2117ef0: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2117ef5: mov    rdi,rax
    0x2117ef8: call   1e7a190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::GetCount() const@plt>
    0x2117efd: test   eax,eax
    0x2117eff: je     2118010
    0x2117f05: lea    rax,[r14+0x1a8]
    0x2117f0c: mov    QWORD PTR [rsp+0x8],rax
    0x2117f11: add    r14,0x140
    0x2117f18: mov    QWORD PTR [rsp+0x10],r14
    0x2117f1d: lea    r13,[rsp+0x30]
    0x2117f22: lea    r14,[rsp+0x28]
    0x2117f27: nop    WORD PTR [rax+rax*1+0x0]
    0x2117f30: mov    rdi,QWORD PTR [rsp+0x18]
    0x2117f35: mov    esi,ebp
    0x2117f37: call   1efa200 <GameCore::Player::Governors::HasGovernor(GameCore::GovernorTypes) const@plt>
    0x2117f3c: test   al,al
    0x2117f3e: je     2117fc0
    0x2117f44: mov    r12,QWORD PTR [rsp+0x8]
    0x2117f49: mov    rdi,r12
    0x2117f4c: call   1f7a000 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::begin() const@plt>
    0x2117f51: mov    r15,rax
    0x2117f54: mov    rdi,r12
    0x2117f57: call   1efdc90 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::end() const@plt>
    0x2117f5c: mov    r12,rax
    0x2117f5f: cmp    r15,r12
    0x2117f62: je     2117ff8
    0x2117f68: nop    DWORD PTR [rax+rax*1+0x0]
    0x2117f70: mov    rdi,r15
    0x2117f73: mov    esi,ebp
    0x2117f75: call   1e86b50 <GameCore::AI::GovernorPromotionAnalysis::HasGovernor(GameCore::GovernorTypes) const@plt>
    0x2117f7a: test   al,al
    0x2117f7c: je     2117fae
    0x2117f7e: mov    rdi,r13
    0x2117f81: mov    rsi,r15
    0x2117f84: call   1ea4760 <GameCore::AI::GovernorPromotionAnalysis::Value() const@plt>
    0x2117f89: mov    rdi,r13
    0x2117f8c: mov    rsi,rbx
    0x2117f8f: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2117f94: test   al,al
    0x2117f96: je     2117fae
    0x2117f98: mov    rdi,r14
    0x2117f9b: mov    rsi,r15
    0x2117f9e: call   1ea4760 <GameCore::AI::GovernorPromotionAnalysis::Value() const@plt>
    0x2117fa3: mov    rdi,rbx
    0x2117fa6: mov    rsi,r14
    0x2117fa9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2117fae: add    r15,0x38
    0x2117fb2: cmp    r12,r15
    0x2117fb5: jne    2117f70
    0x2117fb7: jmp    2117ff8
    0x2117fb9: nop    DWORD PTR [rax+0x0]
    0x2117fc0: mov    rdi,QWORD PTR [rsp+0x10]
    0x2117fc5: mov    esi,ebp
    0x2117fc7: call   1f4cd70 <GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>::operator[](int) const@plt>
    0x2117fcc: lea    r15,[rsp+0x20]
    0x2117fd1: mov    rdi,r15
    0x2117fd4: mov    rsi,rax
    0x2117fd7: call   1e6bee0 <GameCore::AI::GovernorAnalysis::Value() const@plt>
    0x2117fdc: mov    rdi,rbx
    0x2117fdf: mov    rsi,r15
    0x2117fe2: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2117fe7: test   al,al
    0x2117fe9: mov    rsi,rbx
    0x2117fec: cmovne rsi,r15
    0x2117ff0: mov    rdi,rbx
    0x2117ff3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2117ff8: add    ebp,0x1
    0x2117ffb: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2118000: mov    rdi,rax
    0x2118003: call   1e7a190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::GetCount() const@plt>
    0x2118008: cmp    ebp,eax
    0x211800a: jb     2117f30
    0x2118010: mov    rax,rbx
    0x2118013: add    rsp,0x38
    0x2118017: pop    rbx
    0x2118018: pop    r12
    0x211801a: pop    r13
    0x211801c: pop    r14
    0x211801e: pop    r15
    0x2118020: pop    rbp
    0x2118021: ret
    */
    throw "TODO: reconstruct 0x2117eb0";
}
// XP2 pending 0x2115d40
void GameCore::AI::Governors::InitArchive() {
    /* XP2 assembly
    0x2115d40: push   r14
    0x2115d42: push   rbx
    0x2115d43: push   rax
    0x2115d44: mov    rbx,rdi
    0x2115d47: lea    r14,[rbx+0x8]
    0x2115d4b: add    rbx,0xa0
    0x2115d52: mov    rdi,rbx
    0x2115d55: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2115d5a: mov    rdi,rax
    0x2115d5d: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2115d62: test   al,al
    0x2115d64: je     2115d9a
    0x2115d66: mov    rdi,rbx
    0x2115d69: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2115d6e: mov    rdi,rax
    0x2115d71: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2115d76: mov    rbx,rsp
    0x2115d79: xor    edx,edx
    0x2115d7b: mov    ecx,0x34
    0x2115d80: mov    rdi,rbx
    0x2115d83: mov    esi,eax
    0x2115d85: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2115d8a: mov    rdi,rbx
    0x2115d8d: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2115d92: mov    rdi,r14
    0x2115d95: mov    rsi,rax
    0x2115d98: jmp    2115da2
    0x2115d9a: mov    esi,0xffffffff
    0x2115d9f: mov    rdi,r14
    0x2115da2: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2115da7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2115dac: mov    rbx,QWORD PTR [rax]
    0x2115daf: lea    rdx,[rip+0xd11bc6]        # 2e2797c <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x16c>
    0x2115db6: lea    r8,[rip+0xd11b6a]        # 2e27927 <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x117>
    0x2115dbd: mov    esi,0xc048889e
    0x2115dc2: xor    ecx,ecx
    0x2115dc4: mov    rdi,rax
    0x2115dc7: call   QWORD PTR [rbx+0x40]
    0x2115dca: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2115dcf: mov    rbx,rax
    0x2115dd2: mov    rax,QWORD PTR [rbx]
    0x2115dd5: mov    r14,QWORD PTR [rax+0x28]
    0x2115dd9: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2115dde: mov    rcx,QWORD PTR [rax]
    0x2115de1: mov    esi,0x10b39140
    0x2115de6: mov    rdi,rax
    0x2115de9: call   QWORD PTR [rcx+0x20]
    0x2115dec: movzx  edx,al
    0x2115def: mov    esi,0xc048889e
    0x2115df4: mov    rdi,rbx
    0x2115df7: call   r14
    0x2115dfa: add    rsp,0x8
    0x2115dfe: pop    rbx
    0x2115dff: pop    r14
    0x2115e01: ret
    */
    throw "TODO: reconstruct 0x2115d40";
}
// XP2 pending 0x2115e10
void GameCore::AI::Governors::InitializeLists() {
    /* XP2 assembly
    0x2115e10: push   rbp
    0x2115e11: push   r15
    0x2115e13: push   r14
    0x2115e15: push   r13
    0x2115e17: push   r12
    0x2115e19: push   rbx
    0x2115e1a: sub    rsp,0xa8
    0x2115e21: mov    r14,rdi
    0x2115e24: lea    r15,[r14+0xa0]
    0x2115e2b: mov    rdi,r15
    0x2115e2e: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2115e33: mov    rdi,rax
    0x2115e36: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2115e3b: lea    rbx,[rax+0x258]
    0x2115e42: mov    rdx,QWORD PTR [rip+0x19f9c97]        # 3b0fae0 <GameCore::AI::Governors::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x19f7a60>
    0x2115e49: lea    rbp,[rsp+0x70]
    0x2115e4e: xor    ecx,ecx
    0x2115e50: mov    rdi,rbp
    0x2115e53: mov    rsi,r14
    0x2115e56: call   1f510e0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Governors, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Governors*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Governors::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x2115e5b: mov    rdi,rsp
    0x2115e5e: mov    rsi,rbx
    0x2115e61: mov    rdx,rbp
    0x2115e64: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x2115e69: lea    rdi,[r14+0xa8]
    0x2115e70: mov    rsi,rsp
    0x2115e73: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2115e78: mov    rdi,rsp
    0x2115e7b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2115e80: lea    rdi,[rsp+0x70]
    0x2115e85: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x2115e8a: mov    rdi,r15
    0x2115e8d: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2115e92: mov    rdi,rax
    0x2115e95: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2115e9a: lea    rbx,[rax+0x270]
    0x2115ea1: mov    rdx,QWORD PTR [rip+0x19f13b0]        # 3b07258 <GameCore::AI::Governors::ReceiveContract(GameCore::AI::Control::Handle&)+0x19ef0e8>
    0x2115ea8: lea    rbp,[rsp+0x40]
    0x2115ead: xor    ecx,ecx
    0x2115eaf: mov    rdi,rbp
    0x2115eb2: mov    rsi,r14
    0x2115eb5: call   1eb4210 <std::__1::function<bool (GameCore::AI::Control::Handle&)> GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))@plt>
    0x2115eba: mov    rdi,rsp
    0x2115ebd: mov    rsi,rbx
    0x2115ec0: mov    rdx,rbp
    0x2115ec3: call   1e33b80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x2115ec8: lea    rdi,[r14+0xb8]
    0x2115ecf: mov    rsi,rsp
    0x2115ed2: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2115ed7: mov    rdi,rsp
    0x2115eda: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2115edf: lea    rdi,[rsp+0x40]
    0x2115ee4: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x2115ee9: mov    rdi,r15
    0x2115eec: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2115ef1: mov    rdi,rax
    0x2115ef4: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2115ef9: lea    rbx,[rax+0x1e0]
    0x2115f00: lea    rbp,[rsp+0x10]
    0x2115f05: mov    rdi,rbp
    0x2115f08: mov    rsi,r14
    0x2115f0b: call   2118180 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Governors::InitializeLists()::$_0, void>(GameCore::AI::Governors::InitializeLists()::$_0)>
    0x2115f10: mov    rdi,rsp
    0x2115f13: mov    rsi,rbx
    0x2115f16: mov    rdx,rbp
    0x2115f19: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2115f1e: lea    rdi,[r14+0xc8]
    0x2115f25: mov    rsi,rsp
    0x2115f28: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2115f2d: mov    rdi,rsp
    0x2115f30: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2115f35: lea    rdi,[rsp+0x10]
    0x2115f3a: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2115f3f: lea    r12,[r14+0x130]
    0x2115f46: mov    rdi,r12
    0x2115f49: call   1e05000 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>, GameCore::AI::Governors>::edit()@plt>
    0x2115f4e: mov    rdi,rax
    0x2115f51: call   1edce80 <GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>::Reset()@plt>
    0x2115f56: lea    r13,[r14+0x198]
    0x2115f5d: mov    rdi,r13
    0x2115f60: call   1ee8990 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>, GameCore::AI::Governors>::edit()@plt>
    0x2115f65: mov    rdi,rax
    0x2115f68: call   1f5d320 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::Reset()@plt>
    0x2115f6d: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2115f72: mov    rdi,rax
    0x2115f75: call   1e7a190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::GetCount() const@plt>
    0x2115f7a: test   eax,eax
    0x2115f7c: je     2115fbe
    0x2115f7e: xor    ebp,ebp
    0x2115f80: mov    rdi,r12
    0x2115f83: call   1e05000 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>, GameCore::AI::Governors>::edit()@plt>
    0x2115f88: mov    rdi,rax
    0x2115f8b: mov    esi,ebp
    0x2115f8d: call   1e7bff0 <GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>::operator[](int)@plt>
    0x2115f92: mov    rbx,rax
    0x2115f95: mov    rdi,r15
    0x2115f98: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2115f9d: mov    rdi,rbx
    0x2115fa0: mov    esi,ebp
    0x2115fa2: mov    rdx,rax
    0x2115fa5: call   1e94010 <GameCore::AI::GovernorAnalysis::Initialize(GameCore::GovernorTypes, GameCore::Player::Instance const*)@plt>
    0x2115faa: add    ebp,0x1
    0x2115fad: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2115fb2: mov    rdi,rax
    0x2115fb5: call   1e7a190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::GetCount() const@plt>
    0x2115fba: cmp    ebp,eax
    0x2115fbc: jb     2115f80
    0x2115fbe: call   1e47910 <GameCore::Definitions::GetGovernorPromotionDefinitions()@plt>
    0x2115fc3: mov    rdi,rax
    0x2115fc6: call   1fb5180 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::GetCount() const@plt>
    0x2115fcb: test   eax,eax
    0x2115fcd: je     211601e
    0x2115fcf: xor    ebp,ebp
    0x2115fd1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2115fe0: mov    rdi,r13
    0x2115fe3: call   1ee8990 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>, GameCore::AI::Governors>::edit()@plt>
    0x2115fe8: mov    rdi,rax
    0x2115feb: mov    esi,ebp
    0x2115fed: call   1ecf340 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::operator[](int)@plt>
    0x2115ff2: mov    rbx,rax
    0x2115ff5: mov    rdi,r15
    0x2115ff8: call   1e3da60 <GameCore::ParentPtr<GameCore::Player::Instance>::get() const@plt>
    0x2115ffd: mov    rdi,rbx
    0x2116000: mov    esi,ebp
    0x2116002: mov    rdx,rax
    0x2116005: call   1f876c0 <GameCore::AI::GovernorPromotionAnalysis::Initialize(GameCore::GovernorPromotionTypes, GameCore::Player::Instance const*)@plt>
    0x211600a: add    ebp,0x1
    0x211600d: call   1e47910 <GameCore::Definitions::GetGovernorPromotionDefinitions()@plt>
    0x2116012: mov    rdi,rax
    0x2116015: call   1fb5180 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>::GetCount() const@plt>
    0x211601a: cmp    ebp,eax
    0x211601c: jb     2115fe0
    0x211601e: add    r14,0xd8
    0x2116025: mov    rdi,r12
    0x2116028: call   1e05000 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>, GameCore::AI::Governors>::edit()@plt>
    0x211602d: mov    rbx,rax
    0x2116030: mov    rdi,r13
    0x2116033: call   1ee8990 <FAutoVariable<GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>, GameCore::AI::Governors>::edit()@plt>
    0x2116038: mov    rbp,rax
    0x211603b: mov    rdi,r15
    0x211603e: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2116043: mov    rdi,rax
    0x2116046: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x211604b: movzx  ecx,al
    0x211604e: mov    rdi,r14
    0x2116051: mov    rsi,rbx
    0x2116054: mov    rdx,rbp
    0x2116057: call   1ef1b40 <GameCore::AI::GovernorAnalyzer::Initialize(GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>&, GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>&, bool)@plt>
    0x211605c: add    rsp,0xa8
    0x2116063: pop    rbx
    0x2116064: pop    r12
    0x2116066: pop    r13
    0x2116068: pop    r14
    0x211606a: pop    r15
    0x211606c: pop    rbp
    0x211606d: ret
    0x211606e: mov    rbx,rax
    0x2116071: mov    rdi,rsp
    0x2116074: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2116079: jmp    211607e
    0x211607b: mov    rbx,rax
    0x211607e: lea    rdi,[rsp+0x10]
    0x2116083: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2116088: mov    rdi,rbx
    0x211608b: call   1f76d40 <_Unwind_Resume@plt>
    0x2116090: mov    rbx,rax
    0x2116093: mov    rdi,rsp
    0x2116096: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x211609b: jmp    21160a0
    0x211609d: mov    rbx,rax
    0x21160a0: lea    rdi,[rsp+0x40]
    0x21160a5: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x21160aa: mov    rdi,rbx
    0x21160ad: call   1f76d40 <_Unwind_Resume@plt>
    0x21160b2: mov    rbx,rax
    0x21160b5: mov    rdi,rsp
    0x21160b8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21160bd: jmp    21160c2
    0x21160bf: mov    rbx,rax
    0x21160c2: lea    rdi,[rsp+0x70]
    0x21160c7: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x21160cc: mov    rdi,rbx
    0x21160cf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2115e10";
}
// XP2 pending 0x2117660
void GameCore::AI::Governors::LogGovernorAnalysis() const {
    /* XP2 assembly
    0x2117660: push   rbp
    0x2117661: push   r15
    0x2117663: push   r14
    0x2117665: push   r13
    0x2117667: push   r12
    0x2117669: push   rbx
    0x211766a: sub    rsp,0x48
    0x211766e: mov    r14,rdi
    0x2117671: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2117676: mov    rcx,QWORD PTR [rax]
    0x2117679: mov    esi,0xc048889e
    0x211767e: mov    rdi,rax
    0x2117681: call   QWORD PTR [rcx+0x48]
    0x2117684: mov    r15,rax
    0x2117687: test   r15,r15
    0x211768a: je     211789f
    0x2117690: mov    rax,QWORD PTR [r15]
    0x2117693: mov    rdi,r15
    0x2117696: call   QWORD PTR [rax+0x38]
    0x2117699: test   al,al
    0x211769b: je     211789f
    0x21176a1: lea    rdi,[r14+0xa0]
    0x21176a8: mov    QWORD PTR [rsp+0x40],rdi
    0x21176ad: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x21176b2: mov    rdi,rax
    0x21176b5: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x21176ba: test   al,al
    0x21176bc: je     211789f
    0x21176c2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21176c7: mov    rdi,rax
    0x21176ca: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21176cf: mov    DWORD PTR [rsp+0x2c],eax
    0x21176d3: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x21176d8: mov    rbp,rax
    0x21176db: mov    rdi,rbp
    0x21176de: call   1e22e40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::begin() const@plt>
    0x21176e3: mov    rbx,rax
    0x21176e6: mov    rdi,rbp
    0x21176e9: call   1e50360 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::end() const@plt>
    0x21176ee: mov    r12,rax
    0x21176f1: mov    QWORD PTR [rsp+0x10],rbx
    0x21176f6: cmp    rbx,r12
    0x21176f9: je     211789f
    0x21176ff: lea    rax,[r14+0x140]
    0x2117706: mov    QWORD PTR [rsp+0x38],rax
    0x211770b: add    r14,0x1a8
    0x2117712: lea    rbx,[rip+0xce5639]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2117719: lea    rbp,[rsp+0x18]
    0x211771e: lea    r13,[rsp+0x20]
    0x2117723: mov    QWORD PTR [rsp+0x30],r12
    0x2117728: mov    rdi,rbp
    0x211772b: mov    rsi,rbx
    0x211772e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2117733: mov    rdi,r13
    0x2117736: mov    rsi,rbx
    0x2117739: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x211773e: mov    rdi,QWORD PTR [rsp+0x40]
    0x2117743: call   1f00a90 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->() const@plt>
    0x2117748: mov    rdi,rax
    0x211774b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2117750: mov    r12d,eax
    0x2117753: mov    rax,QWORD PTR [rsp+0x10]
    0x2117758: mov    rdi,QWORD PTR [rax]
    0x211775b: call   1f694b0 <GameCore::Definition::Governor::GetGovernorType() const@plt>
    0x2117760: mov    rbp,rax
    0x2117763: mov    rax,QWORD PTR [rsp+0x10]
    0x2117768: mov    rdi,QWORD PTR [rax]
    0x211776b: call   1f3e4f0 <GameCore::Definition::Governor::GetCollectionIndex() const@plt>
    0x2117770: mov    rdi,QWORD PTR [rsp+0x38]
    0x2117775: mov    esi,eax
    0x2117777: call   1f4cd70 <GameCore::IndexList<GameCore::AI::GovernorAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>, &GameCore::Definitions::GetGovernorDefinitions, void>::operator[](int) const@plt>
    0x211777c: lea    rdi,[rsp+0x8]
    0x2117781: mov    rsi,rax
    0x2117784: call   1e6bee0 <GameCore::AI::GovernorAnalysis::Value() const@plt>
    0x2117789: lea    rdi,[rsp+0x8]
    0x211778e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2117793: mov    r9d,eax
    0x2117796: xor    eax,eax
    0x2117798: lea    rdi,[rsp+0x18]
    0x211779d: lea    rsi,[rip+0xd101b7]        # 2e2795b <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x14b>
    0x21177a4: mov    edx,DWORD PTR [rsp+0x2c]
    0x21177a8: mov    ecx,r12d
    0x21177ab: mov    r8,rbp
    0x21177ae: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x21177b3: mov    rax,QWORD PTR [rsp+0x10]
    0x21177b8: mov    rdi,QWORD PTR [rax]
    0x21177bb: call   1f18320 <GameCore::Definition::Governor::GetPromotionCollection() const@plt>
    0x21177c0: mov    rbp,rax
    0x21177c3: mov    rdi,rbp
    0x21177c6: call   1e992a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::begin() const@plt>
    0x21177cb: mov    r13,rax
    0x21177ce: mov    rdi,rbp
    0x21177d1: call   1efe5c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GovernorPromotion>::end() const@plt>
    0x21177d6: mov    r12,rax
    0x21177d9: cmp    r13,r12
    0x21177dc: je     211784a
    0x21177de: xchg   ax,ax
    0x21177e0: mov    rdi,QWORD PTR [r13+0x0]
    0x21177e4: test   rdi,rdi
    0x21177e7: je     2117841
    0x21177e9: call   1f9a420 <GameCore::Definition::GovernorPromotion::GetCollectionIndex() const@plt>
    0x21177ee: mov    rdi,r14
    0x21177f1: mov    esi,eax
    0x21177f3: call   1f924e0 <GameCore::IndexList<GameCore::AI::GovernorPromotionAnalysis, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GovernorPromotion>, &GameCore::Definitions::GetGovernorPromotionDefinitions, void>::operator[](int) const@plt>
    0x21177f8: lea    rdi,[rsp+0x8]
    0x21177fd: mov    rsi,rax
    0x2117800: call   1ea4760 <GameCore::AI::GovernorPromotionAnalysis::Value() const@plt>
    0x2117805: lea    rdi,[rsp+0x8]
    0x211780a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x211780f: mov    ebp,eax
    0x2117811: mov    rdi,QWORD PTR [r13+0x0]
    0x2117815: call   1ed1700 <GameCore::Definition::GovernorPromotion::GetGovernorPromotionType() const@plt>
    0x211781a: mov    rcx,rax
    0x211781d: xor    eax,eax
    0x211781f: lea    rdi,[rsp+0x20]
    0x2117824: lea    rsi,[rip+0xcec93e]        # 2e04169 <typeinfo name for GameCore::AI::Diplomatic::InitializeLists(GameCore::Player::Instance const*)::$_7+0x5c9>
    0x211782b: mov    edx,ebp
    0x211782d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2117832: lea    rdi,[rsp+0x18]
    0x2117837: lea    rsi,[rsp+0x20]
    0x211783c: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2117841: add    r13,0x8
    0x2117845: cmp    r12,r13
    0x2117848: jne    21177e0
    0x211784a: mov    rax,QWORD PTR [r15]
    0x211784d: mov    r12,QWORD PTR [rax+0x10]
    0x2117851: lea    rdi,[rsp+0x18]
    0x2117856: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x211785b: mov    rcx,rax
    0x211785e: xor    eax,eax
    0x2117860: mov    rdi,r15
    0x2117863: mov    rsi,rcx
    0x2117866: call   r12
    0x2117869: lea    r13,[rsp+0x20]
    0x211786e: mov    rdi,r13
    0x2117871: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2117876: lea    rbp,[rsp+0x18]
    0x211787b: mov    rdi,rbp
    0x211787e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2117883: mov    rax,QWORD PTR [rsp+0x10]
    0x2117888: add    rax,0x8
    0x211788c: mov    r12,QWORD PTR [rsp+0x30]
    0x2117891: mov    QWORD PTR [rsp+0x10],rax
    0x2117896: cmp    rax,r12
    0x2117899: jne    2117728
    0x211789f: add    rsp,0x48
    0x21178a3: pop    rbx
    0x21178a4: pop    r12
    0x21178a6: pop    r13
    0x21178a8: pop    r14
    0x21178aa: pop    r15
    0x21178ac: pop    rbp
    0x21178ad: ret
    0x21178ae: mov    rbx,rax
    0x21178b1: jmp    21178c6
    0x21178b3: jmp    21178b9
    0x21178b5: jmp    21178b9
    0x21178b7: jmp    21178b9
    0x21178b9: mov    rbx,rax
    0x21178bc: lea    rdi,[rsp+0x20]
    0x21178c1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21178c6: lea    rdi,[rsp+0x18]
    0x21178cb: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21178d0: mov    rdi,rbx
    0x21178d3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2117660";
}
// XP2 pending 0x2118080
GameCore::AI::OffTurnProcessingStatus GameCore::AI::Governors::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    /* XP2 assembly
    0x2118080: push   rbp
    0x2118081: push   r15
    0x2118083: push   r14
    0x2118085: push   rbx
    0x2118086: push   rax
    0x2118087: mov    r14,rsi
    0x211808a: mov    rbx,rdi
    0x211808d: xor    ebp,ebp
    0x211808f: cmp    BYTE PTR [rbx+0x128],0x0
    0x2118096: jne    2118157
    0x211809c: lea    r15,[rbx+0xa0]
    0x21180a3: mov    rdi,r15
    0x21180a6: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21180ab: mov    rdi,rax
    0x21180ae: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x21180b3: mov    rdi,rax
    0x21180b6: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x21180bb: mov    rdi,rax
    0x21180be: call   1e12130 <GameCore::AI::UnitProduction::IsReady() const@plt>
    0x21180c3: test   al,al
    0x21180c5: je     2118157
    0x21180cb: mov    rdi,r15
    0x21180ce: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21180d3: mov    rdi,rax
    0x21180d6: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x21180db: mov    rdi,rax
    0x21180de: call   1e22ff0 <GameCore::AI::CultureAi::HasAnalyzedPolicyTree() const@plt>
    0x21180e3: test   al,al
    0x21180e5: je     2118157
    0x21180e7: mov    rdi,r15
    0x21180ea: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x21180ef: mov    rdi,rax
    0x21180f2: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x21180f7: mov    rdi,rax
    0x21180fa: call   1f66310 <GameCore::AI::Diplomatic::HasAnalyzedDiplomaticRelations() const@plt>
    0x21180ff: test   al,al
    0x2118101: je     2118157
    0x2118103: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2118108: mov    rdi,rax
    0x211810b: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2118110: mov    rbp,rax
    0x2118113: lea    r15,[rbx+0x118]
    0x211811a: add    rbx,0xd8
    0x2118121: lea    rdx,[rip+0xd0f842]        # 2e2796a <typeinfo name for GameCore::AI::Governors::DoKnapsackAssignments()::$_6+0x15a>
    0x2118128: mov    rdi,rbp
    0x211812b: mov    rsi,rbx
    0x211812e: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2118133: mov    rdi,rbp
    0x2118136: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x211813b: mov    BYTE PTR [rsp+0x7],0x1
    0x2118140: lea    rsi,[rsp+0x7]
    0x2118145: mov    rdi,r15
    0x2118148: call   1e98f20 <FAutoVariable<bool, GameCore::AI::Governors>::operator=(bool&&)@plt>
    0x211814d: mov    rdi,r14
    0x2118150: call   1ec3120 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::operator()() const@plt>
    0x2118155: mov    ebp,eax
    0x2118157: mov    eax,ebp
    0x2118159: add    rsp,0x8
    0x211815d: pop    rbx
    0x211815e: pop    r14
    0x2118160: pop    r15
    0x2118162: pop    rbp
    0x2118163: ret
    */
    throw "TODO: reconstruct 0x2118080";
}
// XP2 pending 0x2118170
bool GameCore::AI::Governors::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x2118170: xor    eax,eax
    0x2118172: ret
    */
    throw "TODO: reconstruct 0x2118170";
}
// XP2 pending 0x21178e0
void GameCore::AI::Governors::DoKnapsackAssignments() {
    /* XP2 assembly
    0x21178e0: push   rbp
    0x21178e1: push   r15
    0x21178e3: push   r14
    0x21178e5: push   r13
    0x21178e7: push   r12
    0x21178e9: push   rbx
    0x21178ea: sub    rsp,0x2e8
    0x21178f1: mov    r12,rdi
    0x21178f4: lea    rdi,[rsp+0x38]
    0x21178f9: call   1e0b7e0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21178fe: lea    rdi,[r12+0xa0]
    0x2117906: mov    QWORD PTR [rsp+0x30],rdi
    0x211790b: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2117910: mov    rdi,rax
    0x2117913: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2117918: mov    rbx,rax
    0x211791b: mov    rdi,rbx
    0x211791e: call   1eed140 <GameCore::Player::Cities::GetCount() const@plt>
    0x2117923: mov    r14d,eax
    0x2117926: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x211792b: mov    rdi,rax
    0x211792e: call   1fb8b70 <GameCore::Player::Manager::GetAliveMinorsCount() const@plt>
    0x2117933: mov    ebp,eax
    0x2117935: lea    rdi,[rsp+0xc0]
    0x211793d: mov    esi,0xffffffff
    0x2117942: mov    edx,0xffffffff
    0x2117947: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x211794c: lea    esi,[r14+rbp*1]
    0x2117950: add    esi,0x1
    0x2117953: lea    rdi,[rsp+0x38]
    0x2117958: lea    rdx,[rsp+0xc0]
    0x2117960: call   1ea21d0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::Player::CityID const&)@plt>
    0x2117965: mov    rdi,rbx
    0x2117968: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x211796d: mov    QWORD PTR [rsp+0xc0],rax
    0x2117975: mov    rdi,rbx
    0x2117978: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x211797d: mov    QWORD PTR [rsp+0x250],rax
    0x2117985: lea    rdi,[rsp+0xc0]
    0x211798d: lea    rsi,[rsp+0x250]
    0x2117995: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x211799a: mov    ebp,0x1
    0x211799f: test   al,al
    0x21179a1: je     2117a04
    0x21179a3: lea    rbx,[rsp+0xc0]
    0x21179ab: lea    r14,[rsp+0x2a0]
    0x21179b3: lea    r15,[rsp+0x38]
    0x21179b8: lea    r13,[rsp+0x250]
    0x21179c0: mov    rdi,rbx
    0x21179c3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21179c8: mov    rdi,r14
    0x21179cb: mov    rsi,rax
    0x21179ce: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x21179d3: mov    rdi,r15
    0x21179d6: mov    rsi,rbp
    0x21179d9: call   1f3c550 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21179de: mov    rdi,rax
    0x21179e1: mov    rsi,r14
    0x21179e4: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x21179e9: add    rbp,0x1
    0x21179ed: mov    rdi,rbx
    0x21179f0: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21179f5: mov    rdi,rbx
    0x21179f8: mov    rsi,r13
    0x21179fb: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2117a00: test   al,al
    0x2117a02: jne    21179c0
    0x2117a04: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2117a09: mov    rdi,rax
    0x2117a0c: call   1f089d0 <GameCore::Player::Manager::GetAliveMinors() const@plt>
    0x2117a11: mov    r14,rax
    0x2117a14: mov    rdi,r14
    0x2117a17: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2117a1c: mov    rbx,rax
    0x2117a1f: mov    rdi,r14
    0x2117a22: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2117a27: mov    r15,rax
    0x2117a2a: cmp    rbx,r15
    0x2117a2d: je     2117a83
    0x2117a2f: mov    ebp,ebp
    0x2117a31: lea    r13,[rsp+0xc0]
    0x2117a39: lea    r14,[rsp+0x38]
    0x2117a3e: xchg   ax,ax
    0x2117a40: mov    rdi,QWORD PTR [rbx]
    0x2117a43: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2117a48: mov    rdi,rax
    0x2117a4b: call   1f14b80 <GameCore::Player::Cities::GetCapitalCity() const@plt>
    0x2117a50: test   rax,rax
    0x2117a53: je     2117a76
    0x2117a55: mov    rdi,r13
    0x2117a58: mov    rsi,rax
    0x2117a5b: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x2117a60: mov    rdi,r14
    0x2117a63: mov    rsi,rbp
    0x2117a66: call   1f3c550 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2117a6b: mov    rdi,rax
    0x2117a6e: mov    rsi,r13
    0x2117a71: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2117a76: add    rbp,0x1
    0x2117a7a: add    rbx,0x8
    0x2117a7e: cmp    r15,rbx
    0x2117a81: jne    2117a40
    0x2117a83: lea    rdi,[rsp+0x80]
    0x2117a8b: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2117a90: lea    rbp,[rsp+0x38]
    0x2117a95: mov    rdi,rbp
    0x2117a98: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2117a9d: mov    DWORD PTR [rsp+0xc0],0xffffffff
    0x2117aa8: lea    r14,[rsp+0x80]
    0x2117ab0: lea    rdx,[rsp+0xc0]
    0x2117ab8: mov    rdi,r14
    0x2117abb: mov    esi,eax
    0x2117abd: call   1ec9630 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, int const&)@plt>
    0x2117ac2: mov    rdi,QWORD PTR [rsp+0x30]
    0x2117ac7: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2117acc: mov    rdi,rax
    0x2117acf: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2117ad4: mov    edi,eax
    0x2117ad6: call   1fa9db0 <GameCore::Player::Governors::Get(GameCore::PlayerTypes)@plt>
    0x2117adb: mov    r15,rax
    0x2117ade: mov    rbx,r12
    0x2117ae1: call   1f56560 <GameCore::Definitions::GetGovernorDefinitions()@plt>
    0x2117ae6: mov    rdi,rax
    0x2117ae9: call   1e7a190 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Governor>::GetCount() const@plt>
    0x2117aee: mov    DWORD PTR [rsp+0x2c],eax
    0x2117af2: mov    rdi,rbp
    0x2117af5: call   1e740c0 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2117afa: mov    r12d,eax
    0x2117afd: mov    QWORD PTR [rsp+0x68],r15
    0x2117b02: mov    QWORD PTR [rsp+0x70],rbp
    0x2117b07: mov    QWORD PTR [rsp+0x78],r14
    0x2117b0c: mov    rax,QWORD PTR [rsp+0x78]
    0x2117b11: mov    QWORD PTR [rsp+0x10],rax
    0x2117b16: movups xmm0,XMMWORD PTR [rsp+0x68]
    0x2117b1b: movups XMMWORD PTR [rsp],xmm0
    0x2117b1f: lea    rdi,[rsp+0x130]
    0x2117b27: call   21181a0 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::function<GameCore::AI::Governors::DoKnapsackAssignments()::$_1, void>(GameCore::AI::Governors::DoKnapsackAssignments()::$_1)>
    0x2117b2c: mov    QWORD PTR [rsp+0x50],rbx
    0x2117b31: mov    QWORD PTR [rsp+0x58],r15
    0x2117b36: mov    QWORD PTR [rsp+0x60],rbp
    0x2117b3b: mov    rax,QWORD PTR [rsp+0x60]
    0x2117b40: mov    QWORD PTR [rsp+0x10],rax
    0x2117b45: movups xmm0,XMMWORD PTR [rsp+0x50]
    0x2117b4a: movups XMMWORD PTR [rsp],xmm0
    0x2117b4e: lea    r15,[rsp+0x220]
    0x2117b56: mov    rdi,r15
    0x2117b59: call   21181d0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::function<GameCore::AI::Governors::DoKnapsackAssignments()::$_2, void>(GameCore::AI::Governors::DoKnapsackAssignments()::$_2)>
    0x2117b5e: lea    rbx,[rsp+0x1f0]
    0x2117b66: mov    rdi,rbx
    0x2117b69: call   2118200 <std::__1::function<unsigned int (unsigned int, unsigned int)>::function<GameCore::AI::Governors::DoKnapsackAssignments()::$_3, void>(GameCore::AI::Governors::DoKnapsackAssignments()::$_3)>
    0x2117b6e: lea    rbp,[rsp+0x1c0]
    0x2117b76: mov    rdi,rbp
    0x2117b79: call   2118210 <std::__1::function<unsigned int (unsigned int)>::function<GameCore::AI::Governors::DoKnapsackAssignments()::$_4, void>(GameCore::AI::Governors::DoKnapsackAssignments()::$_4)>
    0x2117b7e: lea    r13,[rsp+0x190]
    0x2117b86: mov    rdi,r13
    0x2117b89: mov    rsi,r14
    0x2117b8c: call   2118220 <std::__1::function<int (unsigned int, int, int, int)>::function<GameCore::AI::Governors::DoKnapsackAssignments()::$_5, void>(GameCore::AI::Governors::DoKnapsackAssignments()::$_5)>
    0x2117b91: lea    r14,[rsp+0x160]
    0x2117b99: mov    rdi,r14
    0x2117b9c: call   2118240 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::function<GameCore::AI::Governors::DoKnapsackAssignments()::$_6, void>(GameCore::AI::Governors::DoKnapsackAssignments()::$_6)>
    0x2117ba1: mov    QWORD PTR [rsp+0x10],r14
    0x2117ba6: mov    QWORD PTR [rsp+0x8],r13
    0x2117bab: mov    QWORD PTR [rsp],rbp
    0x2117baf: mov    DWORD PTR [rsp+0x18],0x1
    0x2117bb7: lea    rdi,[rsp+0x98]
    0x2117bbf: mov    esi,DWORD PTR [rsp+0x2c]
    0x2117bc3: mov    edx,r12d
    0x2117bc6: lea    rcx,[rsp+0x130]
    0x2117bce: mov    r8,r15
    0x2117bd1: mov    r9,rbx
    0x2117bd4: call   1e75030 <GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(unsigned int, unsigned int, std::__1::function<void (eastl::vector<int, eastl::allocator>&)>, std::__1::function<unsigned int (unsigned int, unsigned int, int)>, std::__1::function<unsigned int (unsigned int, unsigned int)>, std::__1::function<unsigned int (unsigned int)>, std::__1::function<int (unsigned int, int, int, int)>, std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>, unsigned int)@plt>
    0x2117bd9: lea    rdi,[rsp+0x160]
    0x2117be1: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x2117be6: lea    rdi,[rsp+0x190]
    0x2117bee: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x2117bf3: lea    rdi,[rsp+0x1c0]
    0x2117bfb: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x2117c00: lea    rdi,[rsp+0x1f0]
    0x2117c08: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x2117c0d: lea    rdi,[rsp+0x220]
    0x2117c15: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x2117c1a: lea    rdi,[rsp+0x130]
    0x2117c22: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x2117c27: lea    rdi,[rsp+0x98]
    0x2117c2f: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2117c34: test   eax,eax
    0x2117c36: mov    r12,QWORD PTR [rsp+0x30]
    0x2117c3b: je     2117d8f
    0x2117c41: xor    ebx,ebx
    0x2117c43: lea    r14,[rsp+0x98]
    0x2117c4b: lea    r13,[rsp+0xb8]
    0x2117c53: lea    r15,[rsp+0x250]
    0x2117c5b: lea    rbp,[rsp+0x2a0]
    0x2117c63: mov    rdi,r14
    0x2117c66: mov    esi,ebx
    0x2117c68: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2117c6d: cmp    DWORD PTR [rax],0x0
    0x2117c70: js     2117d7c
    0x2117c76: mov    rdi,r14
    0x2117c79: mov    esi,ebx
    0x2117c7b: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2117c80: movsxd rsi,DWORD PTR [rax]
    0x2117c83: lea    rdi,[rsp+0x38]
    0x2117c88: call   1f3c550 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2117c8d: mov    rdi,r13
    0x2117c90: mov    rsi,rax
    0x2117c93: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x2117c98: mov    rdi,r15
    0x2117c9b: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x2117ca0: mov    rdi,rbp
    0x2117ca3: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2117ca8: mov    rdi,r13
    0x2117cab: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x2117cb0: mov    esi,0x483191c
    0x2117cb5: mov    rdi,rbp
    0x2117cb8: mov    edx,eax
    0x2117cba: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x2117cbf: mov    esi,0xaf5e1625
    0x2117cc4: mov    rdi,rbp
    0x2117cc7: mov    edx,ebx
    0x2117cc9: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x2117cce: mov    rdi,r13
    0x2117cd1: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2117cd6: mov    esi,0xe5f2cf9b
    0x2117cdb: mov    rdi,rbp
    0x2117cde: mov    edx,eax
    0x2117ce0: call   1e01df0 <Data::TypedVariantVectorMap::SetVariant(unsigned int, unsigned int)@plt>
    0x2117ce5: mov    rdi,r12
    0x2117ce8: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2117ced: mov    rdi,rax
    0x2117cf0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2117cf5: mov    esi,0xf97c278b
    0x2117cfa: mov    edi,eax
    0x2117cfc: mov    rdx,rbp
    0x2117cff: mov    rcx,r15
    0x2117d02: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x2117d07: mov    rdi,r12
    0x2117d0a: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2117d0f: mov    rdi,rax
    0x2117d12: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2117d17: xor    edx,edx
    0x2117d19: xor    ecx,ecx
    0x2117d1b: mov    edi,eax
    0x2117d1d: mov    rsi,r15
    0x2117d20: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x2117d25: test   al,al
    0x2117d27: je     2117d6c
    0x2117d29: mov    rdi,r12
    0x2117d2c: mov    rbp,r13
    0x2117d2f: call   1ea31f0 <GameCore::ParentPtr<GameCore::Player::Instance>::operator->()@plt>
    0x2117d34: mov    rdi,rax
    0x2117d37: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2117d3c: lea    r13,[rsp+0xc0]
    0x2117d44: mov    rdi,r13
    0x2117d47: mov    esi,eax
    0x2117d49: mov    rdx,r15
    0x2117d4c: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x2117d51: mov    rdi,r13
    0x2117d54: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x2117d59: mov    rdi,r13
    0x2117d5c: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2117d61: mov    r13,rbp
    0x2117d64: lea    rbp,[rsp+0x2a0]
    0x2117d6c: mov    rdi,rbp
    0x2117d6f: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2117d74: mov    rdi,r15
    0x2117d77: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x2117d7c: add    ebx,0x1
    0x2117d7f: mov    rdi,r14
    0x2117d82: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2117d87: cmp    ebx,eax
    0x2117d89: jb     2117c63
    0x2117d8f: lea    rdi,[rsp+0x98]
    0x2117d97: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2117d9c: lea    rdi,[rsp+0x80]
    0x2117da4: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2117da9: lea    rdi,[rsp+0x38]
    0x2117dae: call   1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2117db3: add    rsp,0x2e8
    0x2117dba: pop    rbx
    0x2117dbb: pop    r12
    0x2117dbd: pop    r13
    0x2117dbf: pop    r14
    0x2117dc1: pop    r15
    0x2117dc3: pop    rbp
    0x2117dc4: ret
    0x2117dc5: mov    rbx,rax
    0x2117dc8: lea    rdi,[rsp+0x160]
    0x2117dd0: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x2117dd5: lea    rdi,[rsp+0x190]
    0x2117ddd: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x2117de2: lea    rdi,[rsp+0x1c0]
    0x2117dea: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x2117def: lea    rdi,[rsp+0x1f0]
    0x2117df7: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x2117dfc: lea    rdi,[rsp+0x220]
    0x2117e04: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x2117e09: lea    rdi,[rsp+0x130]
    0x2117e11: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x2117e16: jmp    2117e7c
    0x2117e18: jmp    2117e20
    0x2117e1a: jmp    2117e8f
    0x2117e1c: jmp    2117e8f
    0x2117e1e: jmp    2117e20
    0x2117e20: mov    rbx,rax
    0x2117e23: jmp    2117e7c
    0x2117e25: jmp    2117e8f
    0x2117e27: jmp    2117e8f
    0x2117e29: jmp    2117e8f
    0x2117e2b: jmp    2117e8f
    0x2117e2d: jmp    2117e8f
    0x2117e2f: mov    rbx,rax
    0x2117e32: lea    rdi,[rsp+0xc0]
    0x2117e3a: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2117e3f: jmp    2117e55
    0x2117e41: jmp    2117e52
    0x2117e43: mov    rbx,rax
    0x2117e46: jmp    2117e62
    0x2117e48: mov    rbx,rax
    0x2117e4b: jmp    2117e6f
    0x2117e4d: mov    rbx,rax
    0x2117e50: jmp    2117e6f
    0x2117e52: mov    rbx,rax
    0x2117e55: lea    rdi,[rsp+0x2a0]
    0x2117e5d: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2117e62: lea    rdi,[rsp+0x250]
    0x2117e6a: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x2117e6f: lea    rdi,[rsp+0x98]
    0x2117e77: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2117e7c: lea    rdi,[rsp+0x80]
    0x2117e84: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2117e89: jmp    2117e92
    0x2117e8b: jmp    2117e8f
    0x2117e8d: jmp    2117e8f
    0x2117e8f: mov    rbx,rax
    0x2117e92: lea    rdi,[rsp+0x38]
    0x2117e97: call   1f6ae50 <Types::Vector<GameCore::Player::CityID, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2117e9c: mov    rdi,rbx
    0x2117e9f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21178e0";
}
#endif // XP2 scaffold
