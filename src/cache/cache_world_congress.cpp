
#if 0 // XP2 scaffold
// GameCore::Cache::Congress::Manager
// XP2 pending 0x280b650
const GameCore::Cache::Congress::Manager & GameCore::Cache::Congress::Manager::Get() {
    /* XP2 assembly
    0x280b650: push   rax
    0x280b651: call   1e35440 <GameCore::Cache::Game::GetInstance()@plt>
    0x280b656: lea    rdi,[rax+0x8]
    0x280b65a: mov    rax,QWORD PTR [rip+0x130ac1f]        # 3b16280 <GameCore::Cache::Congress::Manager::ms_uiComponentIndex-0xe9af8>
    0x280b661: mov    esi,DWORD PTR [rax]
    0x280b663: call   1f74b70 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x280b668: pop    rcx
    0x280b669: ret
    */
    throw "TODO: reconstruct 0x280b650";
}
// XP2 pending 0x280b670
GameCore::Cache::Congress::Manager & GameCore::Cache::Congress::Manager::Edit() {
    /* XP2 assembly
    0x280b670: push   rax
    0x280b671: call   1ef1470 <GameCore::Cache::Game::EditInstance()@plt>
    0x280b676: lea    rdi,[rax+0x8]
    0x280b67a: mov    rax,QWORD PTR [rip+0x130abff]        # 3b16280 <GameCore::Cache::Congress::Manager::ms_uiComponentIndex-0xe9af8>
    0x280b681: mov    esi,DWORD PTR [rax]
    0x280b683: call   1e0d9b0 <CoreComponentContainer<GameCore::Game::Component::IInstance>::EditComponentByIndex(unsigned int)@plt>
    0x280b688: pop    rcx
    0x280b689: ret
    */
    throw "TODO: reconstruct 0x280b670";
}
// XP2 pending 0x280b690
void GameCore::Cache::Congress::Manager::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    /* XP2 assembly
    0x280b690: push   r15
    0x280b692: push   r14
    0x280b694: push   r12
    0x280b696: push   rbx
    0x280b697: sub    rsp,0x38
    0x280b69b: mov    rbx,rsi
    0x280b69e: mov    r14,rdi
    0x280b6a1: call   1ef1470 <GameCore::Cache::Game::EditInstance()@plt>
    0x280b6a6: mov    r15,rax
    0x280b6a9: mov    r12,rsp
    0x280b6ac: mov    rdi,r12
    0x280b6af: mov    rsi,rbx
    0x280b6b2: call   1efb520 <std::__1::function<GameCore::Game::Component::IInstance* ()>::function(std::__1::function<GameCore::Game::Component::IInstance* ()> const&)@plt>
    0x280b6b7: mov    rdi,r15
    0x280b6ba: mov    rsi,r14
    0x280b6bd: mov    rdx,r12
    0x280b6c0: call   1e067b0 <GameCore::Cache::Game::Instance::RegisterComponent(char const*, std::__1::function<GameCore::Game::Component::IInstance* ()>)@plt>
    0x280b6c5: mov    rcx,QWORD PTR [rip+0x130abb4]        # 3b16280 <GameCore::Cache::Congress::Manager::ms_uiComponentIndex-0xe9af8>
    0x280b6cc: mov    DWORD PTR [rcx],eax
    0x280b6ce: mov    rdi,rsp
    0x280b6d1: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x280b6d6: mov    rdi,r14
    0x280b6d9: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x280b6de: mov    rcx,QWORD PTR [rip+0x130ff33]        # 3b1b618 <GameCore::Cache::Congress::Manager::ms_uiComponentID-0xe83d0>
    0x280b6e5: mov    DWORD PTR [rcx],eax
    0x280b6e7: add    rsp,0x38
    0x280b6eb: pop    rbx
    0x280b6ec: pop    r12
    0x280b6ee: pop    r14
    0x280b6f0: pop    r15
    0x280b6f2: ret
    0x280b6f3: mov    rbx,rax
    0x280b6f6: mov    rdi,rsp
    0x280b6f9: call   1ebae00 <std::__1::function<GameCore::Game::Component::IInstance* ()>::~function()@plt>
    0x280b6fe: mov    rdi,rbx
    0x280b701: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280b690";
}
// XP2 pending 0x280b710
GameCore::Cache::Congress::Manager * GameCore::Cache::Congress::Manager::CreateComponent() {
    /* XP2 assembly
    0x280b710: push   rbp
    0x280b711: push   r14
    0x280b713: push   rbx
    0x280b714: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x280b719: mov    ebp,eax
    0x280b71b: lea    rdx,[rip+0x70a7df]        # 2f15f01 <typeinfo name for GameCore::Cache::UnitTrade::EventStream::Manager+0x31>
    0x280b722: mov    edi,0x38
    0x280b727: mov    ecx,0x23
    0x280b72c: mov    r8d,0x33
    0x280b732: xor    r9d,r9d
    0x280b735: mov    esi,ebp
    0x280b737: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x280b73c: mov    rbx,rax
    0x280b73f: mov    rdi,rbx
    0x280b742: call   1f2c110 <GameCore::Cache::Congress::Manager::Manager()@plt>
    0x280b747: mov    rax,rbx
    0x280b74a: pop    rbx
    0x280b74b: pop    r14
    0x280b74d: pop    rbp
    0x280b74e: ret
    0x280b74f: mov    r14,rax
    0x280b752: lea    rdx,[rip+0x70a7a8]        # 2f15f01 <typeinfo name for GameCore::Cache::UnitTrade::EventStream::Manager+0x31>
    0x280b759: mov    ecx,0x23
    0x280b75e: mov    r8d,0x33
    0x280b764: xor    r9d,r9d
    0x280b767: mov    rdi,rbx
    0x280b76a: mov    esi,ebp
    0x280b76c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x280b771: mov    rdi,r14
    0x280b774: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280b710";
}
// XP2 pending 0x280b780
GameCore::Cache::Congress::Manager::Manager() {
    /* XP2 assembly
    0x280b780: push   r14
    0x280b782: push   rbx
    0x280b783: push   rax
    0x280b784: mov    rbx,rdi
    0x280b787: call   1e56f70 <GameCore::Cache::Game::Component::IInstance::IInstance()@plt>
    0x280b78c: mov    rax,QWORD PTR [rip+0x1313e45]        # 3b1f5d8 <vtable for GameCore::Cache::Congress::Manager+0x66d78>
    0x280b793: add    rax,0x10
    0x280b797: mov    QWORD PTR [rbx],rax
    0x280b79a: lea    rdi,[rbx+0x18]
    0x280b79e: call   1ec32b0 <GameCore::Cache::Congress::Manager::Values::Values()@plt>
    0x280b7a3: add    rsp,0x8
    0x280b7a7: pop    rbx
    0x280b7a8: pop    r14
    0x280b7aa: ret
    0x280b7ab: mov    r14,rax
    0x280b7ae: mov    rdi,rbx
    0x280b7b1: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x280b7b6: mov    rdi,r14
    0x280b7b9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280b780";
}
// XP2 pending 0x280b7c0
GameCore::Cache::Congress::Manager::~Manager() {
    /* XP2 assembly
    0x280b7c0: push   rbx
    0x280b7c1: mov    rbx,rdi
    0x280b7c4: mov    rax,QWORD PTR [rip+0x1313e0d]        # 3b1f5d8 <vtable for GameCore::Cache::Congress::Manager+0x66d78>
    0x280b7cb: add    rax,0x10
    0x280b7cf: mov    QWORD PTR [rbx],rax
    0x280b7d2: lea    rdi,[rbx+0x18]
    0x280b7d6: call   1ecab50 <GameCore::Cache::Congress::Manager::Values::~Values()@plt>
    0x280b7db: mov    rdi,rbx
    0x280b7de: pop    rbx
    0x280b7df: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x280b7c0";
}
// XP2 pending 0x280b7f0
GameCore::Cache::Congress::Manager::~Manager() {
    /* XP2 assembly
    0x280b7f0: push   rbx
    0x280b7f1: mov    rbx,rdi
    0x280b7f4: call   1fb2b30 <GameCore::Cache::Congress::Manager::~Manager()@plt>
    0x280b7f9: mov    rdi,rbx
    0x280b7fc: pop    rbx
    0x280b7fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x280b7f0";
}
// XP2 pending 0x280b810
void GameCore::Cache::Congress::Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    /* XP2 assembly
    0x280b810: mov    QWORD PTR [rdi+0x8],rsi
    0x280b814: ret
    */
    throw "TODO: reconstruct 0x280b810";
}
// XP2 pending 0x280b820
void GameCore::Cache::Congress::Manager::Uninitialize() {
    /* XP2 assembly
    0x280b820: ret
    */
    throw "TODO: reconstruct 0x280b820";
}
// XP2 pending 0x280b830
void GameCore::Cache::Congress::Manager::Reset() {
    /* XP2 assembly
    0x280b830: ret
    */
    throw "TODO: reconstruct 0x280b830";
}
// XP2 pending 0x280b840
void GameCore::Cache::Congress::Manager::InitializeCache(bool bInitailizeChildObjects) {
    /* XP2 assembly
    0x280b840: ret
    */
    throw "TODO: reconstruct 0x280b840";
}
// XP2 pending 0x280b860
void GameCore::Cache::Congress::Manager::UpdateCache(bool bUpdateChildObjects, bool bSyncCheck) {
    /* XP2 assembly
    0x280b860: test   edx,edx
    0x280b862: je     280b869
    0x280b864: jmp    1f3f250 <GameCore::Cache::Congress::Manager::Check(GameCore::Cache::Congress::Manager::Values const&)@plt>
    0x280b869: ret
    */
    throw "TODO: reconstruct 0x280b860";
}
// XP2 pending 0x280b890
const GameCore::Cache::Congress::Manager::Values & GameCore::Cache::Congress::Manager::GetCacheValues() const {
    /* XP2 assembly
    0x280b890: lea    rax,[rdi+0x18]
    0x280b894: ret
    */
    throw "TODO: reconstruct 0x280b890";
}
// XP2 pending 0x280b850
void GameCore::Cache::Congress::Manager::Fill(GameCore::Cache::Congress::Manager::Values & kValues, bool bUpdateChildObjects) {
    /* XP2 assembly
    0x280b850: ret
    */
    throw "TODO: reconstruct 0x280b850";
}
// XP2 pending 0x280b870
void GameCore::Cache::Congress::Manager::Check(const GameCore::Cache::Congress::Manager::Values & kValues) {
    /* XP2 assembly
    0x280b870: push   rbx
    0x280b871: sub    rsp,0x20
    0x280b875: mov    rbx,rsp
    0x280b878: mov    rdi,rbx
    0x280b87b: call   1ec32b0 <GameCore::Cache::Congress::Manager::Values::Values()@plt>
    0x280b880: mov    rdi,rbx
    0x280b883: call   1ecab50 <GameCore::Cache::Congress::Manager::Values::~Values()@plt>
    0x280b888: add    rsp,0x20
    0x280b88c: pop    rbx
    0x280b88d: ret
    */
    throw "TODO: reconstruct 0x280b870";
}
// XP2 pending 0x280c290
bool GameCore::Cache::Congress::Manager::AreResolutionsNew() const {
    /* XP2 assembly
    0x280c290: push   rbx
    0x280c291: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280c296: mov    rdi,rax
    0x280c299: call   1ef33e0 <GameCore::Congress::Manager::GetLastCongressTurn() const@plt>
    0x280c29e: mov    ebx,eax
    0x280c2a0: add    ebx,0x1
    0x280c2a3: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x280c2a8: mov    rdi,rax
    0x280c2ab: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x280c2b0: cmp    ebx,eax
    0x280c2b2: sete   al
    0x280c2b5: pop    rbx
    0x280c2b6: ret
    */
    throw "TODO: reconstruct 0x280c290";
}
// XP2 pending 0x280b8a0
GameCore::TurnSegmentTypes GameCore::Cache::Congress::Manager::GetResolutions(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1, 0> > & outputGuys, GameCore::PlayerTypes whichPlayer) const {
    /* XP2 assembly
    0x280b8a0: push   rbp
    0x280b8a1: push   r15
    0x280b8a3: push   r14
    0x280b8a5: push   r13
    0x280b8a7: push   r12
    0x280b8a9: push   rbx
    0x280b8aa: sub    rsp,0x28
    0x280b8ae: mov    ebp,edx
    0x280b8b0: mov    r15,rsi
    0x280b8b3: mov    rdi,r15
    0x280b8b6: call   1f02240 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x280b8bb: lea    rdi,[rsp+0x10]
    0x280b8c0: call   1e61100 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280b8c5: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280b8ca: lea    rsi,[rsp+0x10]
    0x280b8cf: mov    rdi,rax
    0x280b8d2: mov    edx,ebp
    0x280b8d4: call   1edb960 <GameCore::Congress::Manager::GetResolutionsToDecideOn(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x280b8d9: mov    r14d,0xd74f83e5
    0x280b8df: test   al,al
    0x280b8e1: jne    280b919
    0x280b8e3: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280b8e8: lea    rsi,[rsp+0x10]
    0x280b8ed: mov    rdi,rax
    0x280b8f0: mov    edx,ebp
    0x280b8f2: call   1e07730 <GameCore::Congress::Manager::GetResolutionsToVoteOn(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x280b8f7: mov    r14d,0xb52a667b
    0x280b8fd: test   al,al
    0x280b8ff: jne    280b919
    0x280b901: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280b906: mov    r14d,0xffffffff
    0x280b90c: lea    rsi,[rsp+0x10]
    0x280b911: mov    rdi,rax
    0x280b914: call   1efdcc0 <GameCore::Congress::Manager::GetActiveResolutions(Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x280b919: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x280b91e: mov    r12,rax
    0x280b921: lea    rbp,[rsp+0x10]
    0x280b926: mov    rdi,rbp
    0x280b929: call   1f6d6f0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x280b92e: mov    rbx,rax
    0x280b931: mov    rdi,rbp
    0x280b934: call   1ee5170 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x280b939: mov    rbp,rax
    0x280b93c: cmp    rbx,rbp
    0x280b93f: je     280b97a
    0x280b941: lea    r13,[rsp+0xc]
    0x280b946: cs nop WORD PTR [rax+rax*1+0x0]
    0x280b950: mov    esi,DWORD PTR [rbx]
    0x280b952: mov    rdi,r12
    0x280b955: call   1ef09f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::At(unsigned int) const@plt>
    0x280b95a: mov    rdi,rax
    0x280b95d: call   1e3ef20 <GameCore::Definition::Resolution::GetResolutionTypeHash() const@plt>
    0x280b962: mov    DWORD PTR [rsp+0xc],eax
    0x280b966: mov    rdi,r15
    0x280b969: mov    rsi,r13
    0x280b96c: call   1f5b690 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::ResolutionTypes&&)@plt>
    0x280b971: add    rbx,0x4
    0x280b975: cmp    rbp,rbx
    0x280b978: jne    280b950
    0x280b97a: lea    rdi,[rsp+0x10]
    0x280b97f: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280b984: mov    eax,r14d
    0x280b987: add    rsp,0x28
    0x280b98b: pop    rbx
    0x280b98c: pop    r12
    0x280b98e: pop    r13
    0x280b990: pop    r14
    0x280b992: pop    r15
    0x280b994: pop    rbp
    0x280b995: ret
    0x280b996: jmp    280b99a
    0x280b998: jmp    280b99a
    0x280b99a: mov    rbx,rax
    0x280b99d: lea    rdi,[rsp+0x10]
    0x280b9a2: call   1ed71a0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280b9a7: mov    rdi,rbx
    0x280b9aa: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280b8a0";
}
// XP2 pending 0x280be10
GameCore::TurnSegmentTypes GameCore::Cache::Congress::Manager::GetDiscussions(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1, 0> > & outputGuys, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & outputSenders, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & outputTargets, GameCore::PlayerTypes whichPlayer, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & iExtraInfo, bool bWantToPropose) const {
    /* XP2 assembly
    0x280be10: push   rbp
    0x280be11: push   r15
    0x280be13: push   r14
    0x280be15: push   r13
    0x280be17: push   r12
    0x280be19: push   rbx
    0x280be1a: sub    rsp,0xa8
    0x280be21: mov    r14,r9
    0x280be24: mov    rbx,rcx
    0x280be27: mov    rbp,rsi
    0x280be2a: mov    DWORD PTR [rsp+0xc],r8d
    0x280be2f: mov    QWORD PTR [rsp+0x20],rdx
    0x280be34: mov    rdi,rdx
    0x280be37: call   1ebef80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x280be3c: mov    QWORD PTR [rsp+0x18],rbp
    0x280be41: mov    rdi,rbp
    0x280be44: call   1eacc00 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x280be49: mov    QWORD PTR [rsp+0x10],rbx
    0x280be4e: mov    rdi,rbx
    0x280be51: call   1ebef80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x280be56: lea    rdi,[rsp+0x28]
    0x280be5b: call   1ea01e0 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280be60: lea    rdi,[rsp+0x48]
    0x280be65: call   1ec2210 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280be6a: lea    rdi,[rsp+0x90]
    0x280be72: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280be77: lea    rdi,[rsp+0x78]
    0x280be7c: call   1e0e210 <Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280be81: lea    rdi,[rsp+0x60]
    0x280be86: call   1e98340 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280be8b: mov    al,BYTE PTR [rsp+0xe0]
    0x280be92: test   al,al
    0x280be94: je     280beb6
    0x280be96: mov    edi,0xb52a667b
    0x280be9b: call   1f8ca50 <GameCore::Phase::Processor::IsCurrentTurnSegment(GameCore::TurnSegmentTypes)@plt>
    0x280bea0: test   al,al
    0x280bea2: jne    280beb6
    0x280bea4: mov    edi,0x2c2337c1
    0x280bea9: call   1f8ca50 <GameCore::Phase::Processor::IsCurrentTurnSegment(GameCore::TurnSegmentTypes)@plt>
    0x280beae: test   al,al
    0x280beb0: je     280c088
    0x280beb6: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280bebb: mov    ecx,DWORD PTR [rsp+0xc]
    0x280bebf: lea    rsi,[rsp+0x28]
    0x280bec4: lea    rdx,[rsp+0x60]
    0x280bec9: mov    rdi,rax
    0x280becc: call   1f20d50 <GameCore::Congress::Manager::GetDiscussionsToVoteOn(Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x280bed1: test   al,al
    0x280bed3: je     280bf93
    0x280bed9: lea    rbx,[rsp+0x28]
    0x280bede: mov    rdi,rbx
    0x280bee1: call   1f2eb90 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x280bee6: mov    r13,rax
    0x280bee9: mov    rdi,rbx
    0x280beec: call   1f489c0 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x280bef1: mov    rbx,rax
    0x280bef4: mov    r15d,0xb52a667b
    0x280befa: cmp    r13,rbx
    0x280befd: je     280c154
    0x280bf03: sub    rbx,r13
    0x280bf06: xor    ebp,ebp
    0x280bf08: lea    r12,[rsp+0x8]
    0x280bf0d: nop    DWORD PTR [rax]
    0x280bf10: mov    r15,QWORD PTR [r13+rbp*8+0x0]
    0x280bf15: mov    rdi,r15
    0x280bf18: call   1f573d0 <GameCore::Congress::Discussion::GetRequestingPlayer() const@plt>
    0x280bf1d: mov    DWORD PTR [rsp+0x8],eax
    0x280bf21: mov    rdi,QWORD PTR [rsp+0x20]
    0x280bf26: mov    rsi,r12
    0x280bf29: call   1e11d20 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes&&)@plt>
    0x280bf2e: mov    rdi,r15
    0x280bf31: call   1e696f0 <GameCore::Congress::Discussion::GetDiscussionType() const@plt>
    0x280bf36: mov    DWORD PTR [rsp+0x8],eax
    0x280bf3a: mov    rdi,QWORD PTR [rsp+0x18]
    0x280bf3f: mov    rsi,r12
    0x280bf42: call   1f19b60 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::DiscussionTypes&&)@plt>
    0x280bf47: mov    rdi,r15
    0x280bf4a: call   1e70310 <GameCore::Congress::Policy::GetTarget() const@plt>
    0x280bf4f: mov    DWORD PTR [rsp+0x8],eax
    0x280bf53: mov    rdi,QWORD PTR [rsp+0x10]
    0x280bf58: mov    rsi,r12
    0x280bf5b: call   1e11d20 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes&&)@plt>
    0x280bf60: lea    rdi,[rsp+0x60]
    0x280bf65: mov    rsi,rbp
    0x280bf68: call   1ee1a40 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x280bf6d: mov    eax,DWORD PTR [rax]
    0x280bf6f: mov    DWORD PTR [rsp+0x8],eax
    0x280bf73: mov    rdi,r14
    0x280bf76: mov    rsi,r12
    0x280bf79: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x280bf7e: add    rbp,0x1
    0x280bf82: add    rbx,0xfffffffffffffff8
    0x280bf86: jne    280bf10
    0x280bf88: mov    r15d,0xb52a667b
    0x280bf8e: jmp    280c154
    0x280bf93: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280bf98: lea    rsi,[rsp+0x28]
    0x280bf9d: mov    rdi,rax
    0x280bfa0: call   1e41de0 <GameCore::Congress::Manager::GetActiveDiscussions(Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x280bfa5: mov    r15d,0xffffffff
    0x280bfab: test   al,al
    0x280bfad: je     280c154
    0x280bfb3: lea    rbx,[rsp+0x28]
    0x280bfb8: mov    rdi,rbx
    0x280bfbb: call   1f2eb90 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x280bfc0: mov    r12,rax
    0x280bfc3: mov    rdi,rbx
    0x280bfc6: call   1f489c0 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x280bfcb: mov    rbx,rax
    0x280bfce: cmp    r12,rbx
    0x280bfd1: je     280c154
    0x280bfd7: lea    r13,[rsp+0x8]
    0x280bfdc: mov    QWORD PTR [rsp+0x40],rbx
    0x280bfe1: mov    rbp,QWORD PTR [r12]
    0x280bfe5: mov    rdi,rbp
    0x280bfe8: call   1f573d0 <GameCore::Congress::Discussion::GetRequestingPlayer() const@plt>
    0x280bfed: mov    DWORD PTR [rsp+0x8],eax
    0x280bff1: mov    rdi,QWORD PTR [rsp+0x20]
    0x280bff6: mov    rsi,r13
    0x280bff9: call   1e11d20 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes&&)@plt>
    0x280bffe: mov    rdi,rbp
    0x280c001: call   1e696f0 <GameCore::Congress::Discussion::GetDiscussionType() const@plt>
    0x280c006: mov    DWORD PTR [rsp+0x8],eax
    0x280c00a: mov    rdi,QWORD PTR [rsp+0x18]
    0x280c00f: mov    rsi,r13
    0x280c012: call   1f19b60 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::DiscussionTypes&&)@plt>
    0x280c017: mov    rdi,rbp
    0x280c01a: call   1e70310 <GameCore::Congress::Policy::GetTarget() const@plt>
    0x280c01f: mov    DWORD PTR [rsp+0x8],eax
    0x280c023: mov    rdi,QWORD PTR [rsp+0x10]
    0x280c028: mov    rsi,r13
    0x280c02b: call   1e11d20 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes&&)@plt>
    0x280c030: mov    rax,QWORD PTR [rbp+0x0]
    0x280c034: mov    rdi,rbp
    0x280c037: call   QWORD PTR [rax+0x8]
    0x280c03a: movzx  eax,al
    0x280c03d: mov    DWORD PTR [rsp+0x8],eax
    0x280c041: mov    rdi,r14
    0x280c044: mov    rsi,r13
    0x280c047: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x280c04c: xor    ebx,ebx
    0x280c04e: xchg   ax,ax
    0x280c050: mov    rdi,rbp
    0x280c053: mov    esi,ebx
    0x280c055: call   1e914e0 <GameCore::Congress::Policy::GetPlayerVotes(GameCore::PlayerTypes) const@plt>
    0x280c05a: mov    DWORD PTR [rsp+0x8],eax
    0x280c05e: mov    rdi,r14
    0x280c061: mov    rsi,r13
    0x280c064: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x280c069: add    ebx,0x1
    0x280c06c: cmp    ebx,0x40
    0x280c06f: jb     280c050
    0x280c071: add    r12,0x8
    0x280c075: mov    rbx,QWORD PTR [rsp+0x40]
    0x280c07a: cmp    r12,rbx
    0x280c07d: jne    280bfe1
    0x280c083: jmp    280c154
    0x280c088: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280c08d: mov    r8d,DWORD PTR [rsp+0xc]
    0x280c092: lea    rsi,[rsp+0x48]
    0x280c097: lea    rdx,[rsp+0x90]
    0x280c09f: lea    rcx,[rsp+0x78]
    0x280c0a4: mov    rdi,rax
    0x280c0a7: call   1ec6ba0 <GameCore::Congress::Manager::GetDiscussionsToDecideOn(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >&, GameCore::PlayerTypes) const@plt>
    0x280c0ac: lea    rdi,[rsp+0x48]
    0x280c0b1: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x280c0b6: mov    r15d,0x2c2337c1
    0x280c0bc: test   eax,eax
    0x280c0be: je     280c154
    0x280c0c4: xor    ebx,ebx
    0x280c0c6: lea    rbp,[rsp+0xc]
    0x280c0cb: lea    r12,[rsp+0x90]
    0x280c0d3: lea    r13,[rsp+0x8]
    0x280c0d8: lea    r15,[rsp+0x48]
    0x280c0dd: nop    DWORD PTR [rax]
    0x280c0e0: mov    rdi,QWORD PTR [rsp+0x20]
    0x280c0e5: mov    rsi,rbp
    0x280c0e8: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x280c0ed: mov    rdi,r12
    0x280c0f0: mov    rsi,rbx
    0x280c0f3: call   1eda1f0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x280c0f8: mov    rdi,QWORD PTR [rsp+0x10]
    0x280c0fd: mov    rsi,rax
    0x280c100: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x280c105: lea    rdi,[rsp+0x78]
    0x280c10a: mov    rsi,rbx
    0x280c10d: call   1ebd5a0 <Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x280c112: mov    eax,DWORD PTR [rax]
    0x280c114: mov    DWORD PTR [rsp+0x8],eax
    0x280c118: mov    rdi,r14
    0x280c11b: mov    rsi,r13
    0x280c11e: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x280c123: mov    rdi,r15
    0x280c126: mov    rsi,rbx
    0x280c129: call   1e485a0 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x280c12e: mov    rdi,QWORD PTR [rsp+0x18]
    0x280c133: mov    rsi,rax
    0x280c136: call   1f25c80 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::DiscussionTypes const&)@plt>
    0x280c13b: add    rbx,0x1
    0x280c13f: mov    rdi,r15
    0x280c142: call   1efdd50 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x280c147: mov    eax,eax
    0x280c149: cmp    rbx,rax
    0x280c14c: jb     280c0e0
    0x280c14e: mov    r15d,0x2c2337c1
    0x280c154: lea    rdi,[rsp+0x60]
    0x280c159: call   1e4b9e0 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c15e: lea    rdi,[rsp+0x78]
    0x280c163: call   1f0e9c0 <Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c168: lea    rdi,[rsp+0x90]
    0x280c170: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c175: lea    rdi,[rsp+0x48]
    0x280c17a: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c17f: lea    rdi,[rsp+0x28]
    0x280c184: call   1f0a860 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c189: mov    eax,r15d
    0x280c18c: add    rsp,0xa8
    0x280c193: pop    rbx
    0x280c194: pop    r12
    0x280c196: pop    r13
    0x280c198: pop    r14
    0x280c19a: pop    r15
    0x280c19c: pop    rbp
    0x280c19d: ret
    0x280c19e: jmp    280c1ca
    0x280c1a0: mov    rbx,rax
    0x280c1a3: jmp    280c1d7
    0x280c1a5: mov    rbx,rax
    0x280c1a8: jmp    280c1e1
    0x280c1aa: mov    rbx,rax
    0x280c1ad: jmp    280c1ee
    0x280c1af: mov    rbx,rax
    0x280c1b2: jmp    280c1f8
    0x280c1b4: jmp    280c1ca
    0x280c1b6: jmp    280c1ca
    0x280c1b8: jmp    280c1ca
    0x280c1ba: jmp    280c1ca
    0x280c1bc: jmp    280c1ca
    0x280c1be: jmp    280c1ca
    0x280c1c0: jmp    280c1ca
    0x280c1c2: jmp    280c1ca
    0x280c1c4: jmp    280c1ca
    0x280c1c6: jmp    280c1ca
    0x280c1c8: jmp    280c1ca
    0x280c1ca: mov    rbx,rax
    0x280c1cd: lea    rdi,[rsp+0x60]
    0x280c1d2: call   1e4b9e0 <Types::Vector<GameCore::VotingRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c1d7: lea    rdi,[rsp+0x78]
    0x280c1dc: call   1f0e9c0 <Types::Vector<GameCore::ProposalRestrictionReasons, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c1e1: lea    rdi,[rsp+0x90]
    0x280c1e9: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c1ee: lea    rdi,[rsp+0x48]
    0x280c1f3: call   1e02e40 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c1f8: lea    rdi,[rsp+0x28]
    0x280c1fd: call   1f0a860 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c202: mov    rdi,rbx
    0x280c205: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280be10";
}
// XP2 pending 0x280ba50
Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > GameCore::Cache::Congress::Manager::GetPossibleResolutionTargets(GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const {
    /* XP2 assembly
    0x280ba50: push   rbp
    0x280ba51: push   r14
    0x280ba53: push   rbx
    0x280ba54: mov    r14d,ecx
    0x280ba57: mov    ebp,edx
    0x280ba59: mov    rbx,rdi
    0x280ba5c: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280ba61: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280ba66: mov    rdi,rax
    0x280ba69: mov    esi,ebp
    0x280ba6b: mov    edx,r14d
    0x280ba6e: mov    rcx,rbx
    0x280ba71: call   1e58950 <void GameCore::Congress::Manager::GetPossibleResolutionTargets<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x280ba76: mov    rax,rbx
    0x280ba79: pop    rbx
    0x280ba7a: pop    r14
    0x280ba7c: pop    rbp
    0x280ba7d: ret
    0x280ba7e: mov    rbp,rax
    0x280ba81: mov    rdi,rbx
    0x280ba84: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280ba89: mov    rdi,rbp
    0x280ba8c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280ba50";
}
// XP2 pending 0x280baa0
Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > GameCore::Cache::Congress::Manager::GetPossibleResolutionTargetsForUI(GameCore::PlayerTypes ePlayer, GameCore::ResolutionTypes eRes) const {
    /* XP2 assembly
    0x280baa0: push   rbp
    0x280baa1: push   r14
    0x280baa3: push   rbx
    0x280baa4: mov    r14d,ecx
    0x280baa7: mov    ebp,edx
    0x280baa9: mov    rbx,rdi
    0x280baac: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280bab1: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280bab6: mov    rdi,rax
    0x280bab9: mov    esi,ebp
    0x280babb: mov    edx,r14d
    0x280babe: mov    rcx,rbx
    0x280bac1: call   1e84d80 <void GameCore::Congress::Manager::GetPossibleResolutionTargetsForUI<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >(GameCore::PlayerTypes, GameCore::ResolutionTypes, Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x280bac6: mov    rax,rbx
    0x280bac9: pop    rbx
    0x280baca: pop    r14
    0x280bacc: pop    rbp
    0x280bacd: ret
    0x280bace: mov    rbp,rax
    0x280bad1: mov    rdi,rbx
    0x280bad4: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280bad9: mov    rdi,rbp
    0x280badc: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280baa0";
}
// XP2 pending 0x280baf0
Types::Vector<String::BasicT<String::BasicStringAlloc, ASCII>, Types::LinearAlloc::Default<1, 0> > GameCore::Cache::Congress::Manager::GetResolutionSummary(GameCore::ResolutionTypes inputType, bool bOld) const {
    /* XP2 assembly
    0x280baf0: push   rbp
    0x280baf1: push   r15
    0x280baf3: push   r14
    0x280baf5: push   rbx
    0x280baf6: sub    rsp,0x88
    0x280bafd: mov    ebp,ecx
    0x280baff: mov    ebx,edx
    0x280bb01: mov    r14,rdi
    0x280bb04: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280bb09: test   ebp,ebp
    0x280bb0b: je     280bc2b
    0x280bb11: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280bb16: mov    rdi,rax
    0x280bb19: mov    esi,ebx
    0x280bb1b: call   1eee790 <GameCore::Congress::Manager::FindOldResolution(GameCore::ResolutionTypes) const@plt>
    0x280bb20: mov    r15,rax
    0x280bb23: test   r15,r15
    0x280bb26: je     280bd44
    0x280bb2c: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x280bb31: mov    rbx,rax
    0x280bb34: mov    rdi,r15
    0x280bb37: call   1f71ec0 <GameCore::Congress::Resolution::GetResolutionType() const@plt>
    0x280bb3c: mov    rdi,rbx
    0x280bb3f: mov    esi,eax
    0x280bb41: call   1f47b40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::Find(unsigned int) const@plt>
    0x280bb46: mov    rbx,rax
    0x280bb49: mov    rdi,r15
    0x280bb4c: call   1e131b0 <GameCore::Congress::Resolution::GetSelectedOption() const@plt>
    0x280bb51: cmp    eax,0x1
    0x280bb54: jne    280bc42
    0x280bb5a: mov    rdi,rbx
    0x280bb5d: call   1e29200 <GameCore::Definition::Resolution::GetEffect1Description() const@plt>
    0x280bb62: lea    rdi,[rsp+0x8]
    0x280bb67: mov    rsi,rax
    0x280bb6a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280bb6f: lea    rsi,[rsp+0x8]
    0x280bb74: mov    rdi,r14
    0x280bb77: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280bb7c: lea    rdi,[rsp+0x8]
    0x280bb81: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280bb86: mov    rdi,rbx
    0x280bb89: call   1f49c10 <GameCore::Definition::Resolution::GetEffect2Description() const@plt>
    0x280bb8e: lea    rdi,[rsp+0x8]
    0x280bb93: mov    rsi,rax
    0x280bb96: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280bb9b: lea    rsi,[rsp+0x8]
    0x280bba0: mov    rdi,r14
    0x280bba3: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280bba8: lea    rdi,[rsp+0x8]
    0x280bbad: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280bbb2: lea    rsi,[rip+0x70a397]        # 2f15f50 <typeinfo name for GameCore::Cache::UnitTrade::EventStream::Manager+0x80>
    0x280bbb9: lea    rdi,[rsp+0x8]
    0x280bbbe: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x280bbc3: lea    rdi,[rsp+0x8]
    0x280bbc8: call   1e68110 <Localization::String::toUTF8()@plt>
    0x280bbcd: mov    rdi,rsp
    0x280bbd0: mov    rsi,rax
    0x280bbd3: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280bbd8: mov    rsi,rsp
    0x280bbdb: mov    rdi,r14
    0x280bbde: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280bbe3: mov    rdi,rsp
    0x280bbe6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280bbeb: lea    rdi,[rsp+0x8]
    0x280bbf0: call   1e2f960 <Localization::String::~String()@plt>
    0x280bbf5: lea    rsi,[rip+0x70a370]        # 2f15f6c <typeinfo name for GameCore::Cache::UnitTrade::EventStream::Manager+0x9c>
    0x280bbfc: lea    rdi,[rsp+0x8]
    0x280bc01: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x280bc06: lea    rdi,[rsp+0x8]
    0x280bc0b: call   1e68110 <Localization::String::toUTF8()@plt>
    0x280bc10: mov    rdi,rsp
    0x280bc13: mov    rsi,rax
    0x280bc16: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280bc1b: mov    rsi,rsp
    0x280bc1e: mov    rdi,r14
    0x280bc21: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280bc26: jmp    280bd0e
    0x280bc2b: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280bc30: mov    rdi,rax
    0x280bc33: mov    esi,ebx
    0x280bc35: call   1f00490 <GameCore::Congress::Manager::FindResolution(GameCore::ResolutionTypes) const@plt>
    0x280bc3a: mov    r15,rax
    0x280bc3d: jmp    280bb23
    0x280bc42: mov    rdi,rbx
    0x280bc45: call   1f49c10 <GameCore::Definition::Resolution::GetEffect2Description() const@plt>
    0x280bc4a: lea    rdi,[rsp+0x8]
    0x280bc4f: mov    rsi,rax
    0x280bc52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280bc57: lea    rsi,[rsp+0x8]
    0x280bc5c: mov    rdi,r14
    0x280bc5f: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280bc64: lea    rdi,[rsp+0x8]
    0x280bc69: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280bc6e: mov    rdi,rbx
    0x280bc71: call   1e29200 <GameCore::Definition::Resolution::GetEffect1Description() const@plt>
    0x280bc76: lea    rdi,[rsp+0x8]
    0x280bc7b: mov    rsi,rax
    0x280bc7e: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280bc83: lea    rsi,[rsp+0x8]
    0x280bc88: mov    rdi,r14
    0x280bc8b: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280bc90: lea    rdi,[rsp+0x8]
    0x280bc95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280bc9a: lea    rsi,[rip+0x70a2cb]        # 2f15f6c <typeinfo name for GameCore::Cache::UnitTrade::EventStream::Manager+0x9c>
    0x280bca1: lea    rdi,[rsp+0x8]
    0x280bca6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x280bcab: lea    rdi,[rsp+0x8]
    0x280bcb0: call   1e68110 <Localization::String::toUTF8()@plt>
    0x280bcb5: mov    rdi,rsp
    0x280bcb8: mov    rsi,rax
    0x280bcbb: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280bcc0: mov    rsi,rsp
    0x280bcc3: mov    rdi,r14
    0x280bcc6: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280bccb: mov    rdi,rsp
    0x280bcce: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280bcd3: lea    rdi,[rsp+0x8]
    0x280bcd8: call   1e2f960 <Localization::String::~String()@plt>
    0x280bcdd: lea    rsi,[rip+0x70a26c]        # 2f15f50 <typeinfo name for GameCore::Cache::UnitTrade::EventStream::Manager+0x80>
    0x280bce4: lea    rdi,[rsp+0x8]
    0x280bce9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x280bcee: lea    rdi,[rsp+0x8]
    0x280bcf3: call   1e68110 <Localization::String::toUTF8()@plt>
    0x280bcf8: mov    rdi,rsp
    0x280bcfb: mov    rsi,rax
    0x280bcfe: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280bd03: mov    rsi,rsp
    0x280bd06: mov    rdi,r14
    0x280bd09: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280bd0e: mov    rdi,rsp
    0x280bd11: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280bd16: lea    rdi,[rsp+0x8]
    0x280bd1b: call   1e2f960 <Localization::String::~String()@plt>
    0x280bd20: lea    rdi,[rsp+0x8]
    0x280bd25: mov    rsi,r15
    0x280bd28: call   1f84ec0 <GameCore::Congress::Resolution::GetTargetStringForUI() const@plt>
    0x280bd2d: lea    rsi,[rsp+0x8]
    0x280bd32: mov    rdi,r14
    0x280bd35: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280bd3a: lea    rdi,[rsp+0x8]
    0x280bd3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280bd44: mov    rax,r14
    0x280bd47: add    rsp,0x88
    0x280bd4e: pop    rbx
    0x280bd4f: pop    r14
    0x280bd51: pop    r15
    0x280bd53: pop    rbp
    0x280bd54: ret
    0x280bd55: jmp    280bd65
    0x280bd57: jmp    280bdaa
    0x280bd59: jmp    280bd65
    0x280bd5b: jmp    280bdaa
    0x280bd5d: jmp    280bd78
    0x280bd5f: jmp    280bd78
    0x280bd61: jmp    280bd65
    0x280bd63: jmp    280bdaa
    0x280bd65: mov    rbx,rax
    0x280bd68: mov    rdi,rsp
    0x280bd6b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280bd70: jmp    280bd96
    0x280bd72: jmp    280bdaa
    0x280bd74: jmp    280bd78
    0x280bd76: jmp    280bd78
    0x280bd78: mov    rbx,rax
    0x280bd7b: lea    rdi,[rsp+0x8]
    0x280bd80: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280bd85: jmp    280bdad
    0x280bd87: jmp    280bdaa
    0x280bd89: jmp    280bd93
    0x280bd8b: jmp    280bd93
    0x280bd8d: jmp    280bdaa
    0x280bd8f: jmp    280bdaa
    0x280bd91: jmp    280bd93
    0x280bd93: mov    rbx,rax
    0x280bd96: lea    rdi,[rsp+0x8]
    0x280bd9b: call   1e2f960 <Localization::String::~String()@plt>
    0x280bda0: jmp    280bdad
    0x280bda2: jmp    280bdaa
    0x280bda4: jmp    280bdaa
    0x280bda6: jmp    280bdaa
    0x280bda8: jmp    280bdaa
    0x280bdaa: mov    rbx,rax
    0x280bdad: mov    rdi,r14
    0x280bdb0: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280bdb5: mov    rdi,rbx
    0x280bdb8: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280baf0";
}
// XP2 pending 0x280cba0
void GameCore::Cache::Congress::Manager::GetResolutionFavored(GameCore::ResolutionTypes eRes, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & vFavoredPlayers, Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1, 0> > & vDisfavoredPlayers) const {
    /* XP2 assembly
    0x280cba0: push   rbp
    0x280cba1: push   r15
    0x280cba3: push   r14
    0x280cba5: push   r13
    0x280cba7: push   r12
    0x280cba9: push   rbx
    0x280cbaa: sub    rsp,0x18
    0x280cbae: mov    rbx,rcx
    0x280cbb1: mov    r15,rdx
    0x280cbb4: mov    r12d,esi
    0x280cbb7: mov    rdi,r15
    0x280cbba: call   1ebef80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x280cbbf: mov    QWORD PTR [rsp+0x10],rbx
    0x280cbc4: mov    rdi,rbx
    0x280cbc7: call   1ebef80 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x280cbcc: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x280cbd1: mov    rdi,rax
    0x280cbd4: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x280cbd9: mov    rbp,rax
    0x280cbdc: mov    rdi,rbp
    0x280cbdf: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x280cbe4: mov    rbx,rax
    0x280cbe7: mov    rdi,rbp
    0x280cbea: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x280cbef: mov    rbp,rax
    0x280cbf2: cmp    rbx,rbp
    0x280cbf5: je     280cc8c
    0x280cbfb: nop    DWORD PTR [rax+rax*1+0x0]
    0x280cc00: mov    r13,QWORD PTR [rbx]
    0x280cc03: mov    rdi,r13
    0x280cc06: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x280cc0b: test   al,al
    0x280cc0d: je     280cc7f
    0x280cc0f: mov    edi,r12d
    0x280cc12: call   1f00a60 <GameCore::Types::GetIndex(GameCore::ResolutionTypes)@plt>
    0x280cc17: mov    r14d,eax
    0x280cc1a: cmp    r14d,0xffffffff
    0x280cc1e: je     280cc7f
    0x280cc20: mov    rdi,r13
    0x280cc23: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x280cc28: mov    rdi,rax
    0x280cc2b: mov    esi,r14d
    0x280cc2e: call   1e93260 <GameCore::AI::CultureAi::IsResolutionFavored(GameCore::ResolutionTypes) const@plt>
    0x280cc33: test   al,al
    0x280cc35: je     280cc4d
    0x280cc37: mov    rdi,r13
    0x280cc3a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x280cc3f: mov    DWORD PTR [rsp+0xc],eax
    0x280cc43: mov    rdi,r15
    0x280cc46: lea    rsi,[rsp+0xc]
    0x280cc4b: jmp    280cc7a
    0x280cc4d: mov    rdi,r13
    0x280cc50: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x280cc55: mov    rdi,rax
    0x280cc58: mov    esi,r14d
    0x280cc5b: call   1ec4640 <GameCore::AI::CultureAi::IsResolutionDisfavored(GameCore::ResolutionTypes) const@plt>
    0x280cc60: test   al,al
    0x280cc62: je     280cc7f
    0x280cc64: mov    rdi,r13
    0x280cc67: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x280cc6c: mov    DWORD PTR [rsp+0x8],eax
    0x280cc70: mov    rdi,QWORD PTR [rsp+0x10]
    0x280cc75: lea    rsi,[rsp+0x8]
    0x280cc7a: call   1e11d20 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes&&)@plt>
    0x280cc7f: add    rbx,0x8
    0x280cc83: cmp    rbp,rbx
    0x280cc86: jne    280cc00
    0x280cc8c: add    rsp,0x18
    0x280cc90: pop    rbx
    0x280cc91: pop    r12
    0x280cc93: pop    r13
    0x280cc95: pop    r14
    0x280cc97: pop    r15
    0x280cc99: pop    rbp
    0x280cc9a: ret
    */
    throw "TODO: reconstruct 0x280cba0";
}
// XP2 pending 0x280c2c0
void GameCore::Cache::Congress::Manager::GetReviewItems(Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1, 0> > & vOutputDiscussions, Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1, 0> > & vDiscussionData, Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1, 0> > & vOutputResolutions, Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1, 0> > & vResolutionsData) const {
    /* XP2 assembly
    0x280c2c0: push   rbp
    0x280c2c1: push   r15
    0x280c2c3: push   r14
    0x280c2c5: push   r13
    0x280c2c7: push   r12
    0x280c2c9: push   rbx
    0x280c2ca: sub    rsp,0x378
    0x280c2d1: mov    r12,r8
    0x280c2d4: mov    rbp,rcx
    0x280c2d7: mov    QWORD PTR [rsp+0x28],rdx
    0x280c2dc: mov    QWORD PTR [rsp+0x30],rsi
    0x280c2e1: lea    rdi,[rsp+0x38]
    0x280c2e6: call   1ea01e0 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280c2eb: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280c2f0: lea    rsi,[rsp+0x38]
    0x280c2f5: mov    rdi,rax
    0x280c2f8: mov    rdx,rbp
    0x280c2fb: call   1f36030 <GameCore::Congress::Manager::GetItemsFromLastSession(Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >&, Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x280c300: mov    rdi,rbp
    0x280c303: call   1f6d6f0 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x280c308: mov    r15,rax
    0x280c30b: mov    rdi,rbp
    0x280c30e: call   1ee5170 <Types::Vector<GameCore::ResolutionTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x280c313: mov    rbx,rax
    0x280c316: cmp    r15,rbx
    0x280c319: je     280c5f4
    0x280c31f: lea    r13,[rsp+0x160]
    0x280c327: mov    QWORD PTR [rsp+0x20],rbx
    0x280c32c: mov    QWORD PTR [rsp+0x8],r12
    0x280c331: mov    ebp,DWORD PTR [r15]
    0x280c334: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280c339: mov    rdi,rax
    0x280c33c: mov    esi,ebp
    0x280c33e: call   1f00490 <GameCore::Congress::Manager::FindResolution(GameCore::ResolutionTypes) const@plt>
    0x280c343: mov    r14,rax
    0x280c346: test   r14,r14
    0x280c349: je     280c5e7
    0x280c34f: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x280c354: mov    rbp,rax
    0x280c357: mov    rdi,r14
    0x280c35a: call   1f71ec0 <GameCore::Congress::Resolution::GetResolutionType() const@plt>
    0x280c35f: mov    rdi,rbp
    0x280c362: mov    esi,eax
    0x280c364: call   1f47b40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::Find(unsigned int) const@plt>
    0x280c369: mov    r12,rax
    0x280c36c: lea    rbx,[rsp+0x178]
    0x280c374: mov    rdi,rbx
    0x280c377: call   1f8d880 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::StaticArray()@plt>
    0x280c37c: mov    rdi,r14
    0x280c37f: mov    rsi,rbx
    0x280c382: call   1f98110 <GameCore::Congress::Resolution::GetChosenTargetsForUI(Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>&) const@plt>
    0x280c387: lea    rdi,[rsp+0xd0]
    0x280c38f: call   1f63280 <GameCore::Cache::Congress::Manager::ReviewItemReturn::ReviewItemReturn()@plt>
    0x280c394: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x280c399: mov    rdi,rax
    0x280c39c: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x280c3a1: mov    rbx,r13
    0x280c3a4: mov    r13,rax
    0x280c3a7: mov    rdi,r13
    0x280c3aa: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x280c3af: mov    rbp,rax
    0x280c3b2: mov    rdi,r13
    0x280c3b5: mov    r13,rbx
    0x280c3b8: lea    rbx,[rsp+0x178]
    0x280c3c0: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x280c3c5: mov    QWORD PTR [rsp+0x10],rax
    0x280c3ca: cmp    rbp,rax
    0x280c3cd: je     280c5ba
    0x280c3d3: mov    eax,DWORD PTR [rbp+0x0]
    0x280c3d6: mov    DWORD PTR [rsp],eax
    0x280c3d9: lea    rdi,[rsp+0xd0]
    0x280c3e1: mov    rsi,rsp
    0x280c3e4: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x280c3e9: mov    esi,DWORD PTR [rsp]
    0x280c3ec: mov    rdi,r14
    0x280c3ef: call   1f539d0 <GameCore::Congress::Resolution::GetPlayerVotes(GameCore::PlayerTypes) const@plt>
    0x280c3f4: mov    DWORD PTR [rsp+0x50],eax
    0x280c3f8: mov    rdi,r13
    0x280c3fb: lea    rsi,[rsp+0x50]
    0x280c400: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x280c405: mov    esi,DWORD PTR [rsp]
    0x280c408: mov    rdi,r14
    0x280c40b: call   1f02200 <GameCore::Congress::Resolution::GetSelectedOption(GameCore::PlayerTypes) const@plt>
    0x280c410: mov    DWORD PTR [rsp+0x4],eax
    0x280c414: lea    rdi,[rsp+0x148]
    0x280c41c: lea    rsi,[rsp+0x4]
    0x280c421: call   1e1bfd0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int const&)@plt>
    0x280c426: cmp    DWORD PTR [rsp+0x4],0x1
    0x280c42b: jne    280c4e0
    0x280c431: lea    rbx,[rsp+0x50]
    0x280c436: mov    rdi,rbx
    0x280c439: lea    rsi,[rip+0x709b10]        # 2f15f50 <typeinfo name for GameCore::Cache::UnitTrade::EventStream::Manager+0x80>
    0x280c440: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x280c445: mov    rdi,rbx
    0x280c448: call   1e68110 <Localization::String::toUTF8()@plt>
    0x280c44d: lea    rbx,[rsp+0x18]
    0x280c452: mov    rdi,rbx
    0x280c455: mov    rsi,rax
    0x280c458: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280c45d: lea    rdi,[rsp+0x100]
    0x280c465: mov    rsi,rbx
    0x280c468: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280c46d: mov    rdi,rbx
    0x280c470: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280c475: lea    rbx,[rsp+0x50]
    0x280c47a: mov    rdi,rbx
    0x280c47d: call   1e2f960 <Localization::String::~String()@plt>
    0x280c482: mov    rdi,r12
    0x280c485: call   1e29200 <GameCore::Definition::Resolution::GetEffect1Description() const@plt>
    0x280c48a: mov    rdi,rbx
    0x280c48d: mov    rsi,rax
    0x280c490: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280c495: lea    rdi,[rsp+0x118]
    0x280c49d: mov    rsi,rbx
    0x280c4a0: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280c4a5: mov    rdi,rbx
    0x280c4a8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280c4ad: mov    rdi,r12
    0x280c4b0: call   1f49c10 <GameCore::Definition::Resolution::GetEffect2Description() const@plt>
    0x280c4b5: mov    rdi,rbx
    0x280c4b8: mov    rsi,rax
    0x280c4bb: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280c4c0: lea    rdi,[rsp+0x130]
    0x280c4c8: mov    rsi,rbx
    0x280c4cb: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280c4d0: jmp    280c57f
    0x280c4d5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x280c4e0: lea    rbx,[rsp+0x50]
    0x280c4e5: mov    rdi,rbx
    0x280c4e8: lea    rsi,[rip+0x709a7d]        # 2f15f6c <typeinfo name for GameCore::Cache::UnitTrade::EventStream::Manager+0x9c>
    0x280c4ef: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x280c4f4: mov    rdi,rbx
    0x280c4f7: call   1e68110 <Localization::String::toUTF8()@plt>
    0x280c4fc: lea    rbx,[rsp+0x18]
    0x280c501: mov    rdi,rbx
    0x280c504: mov    rsi,rax
    0x280c507: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280c50c: lea    rdi,[rsp+0x100]
    0x280c514: mov    rsi,rbx
    0x280c517: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280c51c: mov    rdi,rbx
    0x280c51f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280c524: lea    rbx,[rsp+0x50]
    0x280c529: mov    rdi,rbx
    0x280c52c: call   1e2f960 <Localization::String::~String()@plt>
    0x280c531: mov    rdi,r12
    0x280c534: call   1f49c10 <GameCore::Definition::Resolution::GetEffect2Description() const@plt>
    0x280c539: mov    rdi,rbx
    0x280c53c: mov    rsi,rax
    0x280c53f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280c544: lea    rdi,[rsp+0x118]
    0x280c54c: mov    rsi,rbx
    0x280c54f: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280c554: mov    rdi,rbx
    0x280c557: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280c55c: mov    rdi,r12
    0x280c55f: call   1e29200 <GameCore::Definition::Resolution::GetEffect1Description() const@plt>
    0x280c564: mov    rdi,rbx
    0x280c567: mov    rsi,rax
    0x280c56a: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280c56f: lea    rdi,[rsp+0x130]
    0x280c577: mov    rsi,rbx
    0x280c57a: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280c57f: mov    rdi,rbx
    0x280c582: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280c587: movsxd rsi,DWORD PTR [rsp]
    0x280c58b: lea    rbx,[rsp+0x178]
    0x280c593: mov    rdi,rbx
    0x280c596: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x280c59b: lea    rdi,[rsp+0xe8]
    0x280c5a3: mov    rsi,rax
    0x280c5a6: call   1f928b0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x280c5ab: add    rbp,0x4
    0x280c5af: cmp    QWORD PTR [rsp+0x10],rbp
    0x280c5b4: jne    280c3d3
    0x280c5ba: mov    r12,QWORD PTR [rsp+0x8]
    0x280c5bf: mov    rdi,r12
    0x280c5c2: lea    rbp,[rsp+0xd0]
    0x280c5ca: mov    rsi,rbp
    0x280c5cd: call   1ed1dd0 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Cache::Congress::Manager::ReviewItemReturn const&)@plt>
    0x280c5d2: mov    rdi,rbp
    0x280c5d5: call   1ef66d0 <GameCore::Cache::Congress::Manager::ReviewItemReturn::~ReviewItemReturn()@plt>
    0x280c5da: mov    rdi,rbx
    0x280c5dd: call   1efb060 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::~StaticArray()@plt>
    0x280c5e2: mov    rbx,QWORD PTR [rsp+0x20]
    0x280c5e7: add    r15,0x4
    0x280c5eb: cmp    r15,rbx
    0x280c5ee: jne    280c331
    0x280c5f4: lea    rbx,[rsp+0x38]
    0x280c5f9: mov    rdi,rbx
    0x280c5fc: call   1f2eb90 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x280c601: mov    rbp,rax
    0x280c604: mov    rdi,rbx
    0x280c607: call   1f489c0 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x280c60c: mov    r12,rax
    0x280c60f: cmp    rbp,r12
    0x280c612: je     280c719
    0x280c618: lea    r15,[rsp+0x178]
    0x280c620: mov    QWORD PTR [rsp+0x8],r12
    0x280c625: mov    r14,QWORD PTR [rbp+0x0]
    0x280c629: mov    rdi,r14
    0x280c62c: call   1e696f0 <GameCore::Congress::Discussion::GetDiscussionType() const@plt>
    0x280c631: mov    DWORD PTR [rsp+0x178],eax
    0x280c638: mov    rdi,QWORD PTR [rsp+0x30]
    0x280c63d: mov    rsi,r15
    0x280c640: call   1f19b60 <Types::Vector<GameCore::DiscussionTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::DiscussionTypes&&)@plt>
    0x280c645: mov    rdi,r15
    0x280c648: call   1f63280 <GameCore::Cache::Congress::Manager::ReviewItemReturn::ReviewItemReturn()@plt>
    0x280c64d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x280c652: mov    QWORD PTR [rsp+0x10],rbp
    0x280c657: mov    rdi,rax
    0x280c65a: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x280c65f: mov    rbp,rax
    0x280c662: mov    rdi,rbp
    0x280c665: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x280c66a: mov    r12,rax
    0x280c66d: mov    rdi,rbp
    0x280c670: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x280c675: mov    r13,rax
    0x280c678: cmp    r12,r13
    0x280c67b: lea    rbp,[rsp+0x1f0]
    0x280c683: lea    rbx,[rsp+0xd0]
    0x280c68b: je     280c6ed
    0x280c68d: nop    DWORD PTR [rax]
    0x280c690: mov    eax,DWORD PTR [r12]
    0x280c694: mov    DWORD PTR [rsp+0xd0],eax
    0x280c69b: mov    rdi,r15
    0x280c69e: mov    rsi,rbx
    0x280c6a1: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x280c6a6: mov    rdi,r14
    0x280c6a9: call   1e70310 <GameCore::Congress::Policy::GetTarget() const@plt>
    0x280c6ae: mov    DWORD PTR [rsp+0x50],eax
    0x280c6b2: mov    rdi,rbp
    0x280c6b5: lea    rsi,[rsp+0x50]
    0x280c6ba: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x280c6bf: mov    esi,DWORD PTR [rsp+0xd0]
    0x280c6c6: mov    rdi,r14
    0x280c6c9: call   1e914e0 <GameCore::Congress::Policy::GetPlayerVotes(GameCore::PlayerTypes) const@plt>
    0x280c6ce: mov    DWORD PTR [rsp+0x50],eax
    0x280c6d2: lea    rdi,[rsp+0x208]
    0x280c6da: lea    rsi,[rsp+0x50]
    0x280c6df: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x280c6e4: add    r12,0x4
    0x280c6e8: cmp    r13,r12
    0x280c6eb: jne    280c690
    0x280c6ed: mov    rdi,QWORD PTR [rsp+0x28]
    0x280c6f2: mov    rsi,r15
    0x280c6f5: call   1ed1dd0 <Types::Vector<GameCore::Cache::Congress::Manager::ReviewItemReturn, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Cache::Congress::Manager::ReviewItemReturn const&)@plt>
    0x280c6fa: mov    rdi,r15
    0x280c6fd: call   1ef66d0 <GameCore::Cache::Congress::Manager::ReviewItemReturn::~ReviewItemReturn()@plt>
    0x280c702: mov    rbp,QWORD PTR [rsp+0x10]
    0x280c707: add    rbp,0x8
    0x280c70b: mov    r12,QWORD PTR [rsp+0x8]
    0x280c710: cmp    rbp,r12
    0x280c713: jne    280c625
    0x280c719: lea    rdi,[rsp+0x38]
    0x280c71e: call   1f0a860 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c723: add    rsp,0x378
    0x280c72a: pop    rbx
    0x280c72b: pop    r12
    0x280c72d: pop    r13
    0x280c72f: pop    r14
    0x280c731: pop    r15
    0x280c733: pop    rbp
    0x280c734: ret
    0x280c735: mov    rbx,rax
    0x280c738: jmp    280c7e5
    0x280c73d: jmp    280c7d5
    0x280c742: jmp    280c7b6
    0x280c744: jmp    280c74a
    0x280c746: jmp    280c74a
    0x280c748: jmp    280c74a
    0x280c74a: mov    rbx,rax
    0x280c74d: lea    rdi,[rsp+0x50]
    0x280c752: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280c757: jmp    280c7b9
    0x280c759: jmp    280c75b
    0x280c75b: mov    rbx,rax
    0x280c75e: lea    rdi,[rsp+0x18]
    0x280c763: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280c768: jmp    280c798
    0x280c76a: jmp    280c7b6
    0x280c76c: jmp    280c7b6
    0x280c76e: jmp    280c7d5
    0x280c770: mov    rbx,rax
    0x280c773: jmp    280c7e5
    0x280c775: mov    rbx,rax
    0x280c778: jmp    280c7e5
    0x280c77a: jmp    280c7b6
    0x280c77c: jmp    280c7b6
    0x280c77e: jmp    280c7b6
    0x280c780: jmp    280c7b6
    0x280c782: jmp    280c7b6
    0x280c784: mov    rbx,rax
    0x280c787: jmp    280c7c6
    0x280c789: mov    rbx,rax
    0x280c78c: jmp    280c7c6
    0x280c78e: mov    rbx,rax
    0x280c791: jmp    280c7e5
    0x280c793: jmp    280c795
    0x280c795: mov    rbx,rax
    0x280c798: lea    rdi,[rsp+0x50]
    0x280c79d: call   1e2f960 <Localization::String::~String()@plt>
    0x280c7a2: jmp    280c7b9
    0x280c7a4: jmp    280c7b6
    0x280c7a6: mov    rbx,rax
    0x280c7a9: jmp    280c7e5
    0x280c7ab: jmp    280c7d5
    0x280c7ad: jmp    280c7d5
    0x280c7af: jmp    280c7b6
    0x280c7b1: mov    rbx,rax
    0x280c7b4: jmp    280c7e5
    0x280c7b6: mov    rbx,rax
    0x280c7b9: lea    rdi,[rsp+0xd0]
    0x280c7c1: call   1ef66d0 <GameCore::Cache::Congress::Manager::ReviewItemReturn::~ReviewItemReturn()@plt>
    0x280c7c6: lea    rdi,[rsp+0x178]
    0x280c7ce: call   1efb060 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::~StaticArray()@plt>
    0x280c7d3: jmp    280c7e5
    0x280c7d5: mov    rbx,rax
    0x280c7d8: lea    rdi,[rsp+0x178]
    0x280c7e0: call   1ef66d0 <GameCore::Cache::Congress::Manager::ReviewItemReturn::~ReviewItemReturn()@plt>
    0x280c7e5: lea    rdi,[rsp+0x38]
    0x280c7ea: call   1f0a860 <Types::Vector<GameCore::Congress::Discussion const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280c7ef: mov    rdi,rbx
    0x280c7f2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280c2c0";
}
// XP2 pending 0x280c800
GameCore::Cache::Congress::Manager::ReviewItemReturn GameCore::Cache::Congress::Manager::GetSingleReviewItem(GameCore::ResolutionTypes eRes) const {
    /* XP2 assembly
    0x280c800: push   rbp
    0x280c801: push   r15
    0x280c803: push   r14
    0x280c805: push   r13
    0x280c807: push   r12
    0x280c809: push   rbx
    0x280c80a: sub    rsp,0x2d8
    0x280c811: mov    ebp,edx
    0x280c813: mov    r14,rdi
    0x280c816: call   1e62050 <GameCore::Definitions::GetResolutionDefinitions()@plt>
    0x280c81b: mov    rdi,rax
    0x280c81e: mov    esi,ebp
    0x280c820: call   1f47b40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resolution>::Find(unsigned int) const@plt>
    0x280c825: mov    r13,rax
    0x280c828: mov    rdi,r14
    0x280c82b: call   1f63280 <GameCore::Cache::Congress::Manager::ReviewItemReturn::ReviewItemReturn()@plt>
    0x280c830: test   r13,r13
    0x280c833: je     280cad3
    0x280c839: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280c83e: mov    rdi,rax
    0x280c841: mov    esi,ebp
    0x280c843: call   1eee790 <GameCore::Congress::Manager::FindOldResolution(GameCore::ResolutionTypes) const@plt>
    0x280c848: mov    r15,rax
    0x280c84b: test   r15,r15
    0x280c84e: je     280cad3
    0x280c854: mov    rdi,r15
    0x280c857: call   1f71ec0 <GameCore::Congress::Resolution::GetResolutionType() const@plt>
    0x280c85c: cmp    eax,0xffffffff
    0x280c85f: je     280cad3
    0x280c865: lea    rdi,[rsp+0xd8]
    0x280c86d: call   1f8d880 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::StaticArray()@plt>
    0x280c872: lea    rsi,[rsp+0xd8]
    0x280c87a: mov    rdi,r15
    0x280c87d: call   1f98110 <GameCore::Congress::Resolution::GetChosenTargetsForUI(Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>&) const@plt>
    0x280c882: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x280c887: mov    rdi,rax
    0x280c88a: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x280c88f: mov    rbp,rax
    0x280c892: mov    rdi,rbp
    0x280c895: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x280c89a: mov    r12,rax
    0x280c89d: mov    rdi,rbp
    0x280c8a0: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x280c8a5: mov    QWORD PTR [rsp+0x40],rax
    0x280c8aa: cmp    r12,rax
    0x280c8ad: je     280cac6
    0x280c8b3: lea    rax,[r14+0x90]
    0x280c8ba: mov    QWORD PTR [rsp+0x50],rax
    0x280c8bf: lea    rax,[r14+0x78]
    0x280c8c3: mov    QWORD PTR [rsp+0x48],rax
    0x280c8c8: lea    rax,[r14+0x30]
    0x280c8cc: mov    QWORD PTR [rsp+0x28],rax
    0x280c8d1: lea    rax,[r14+0x18]
    0x280c8d5: mov    QWORD PTR [rsp+0x38],rax
    0x280c8da: lea    rax,[r14+0x48]
    0x280c8de: mov    QWORD PTR [rsp+0x20],rax
    0x280c8e3: lea    rax,[r14+0x60]
    0x280c8e7: mov    QWORD PTR [rsp+0x18],rax
    0x280c8ec: lea    rcx,[rsp+0x8]
    0x280c8f1: lea    rbx,[rsp+0x58]
    0x280c8f6: mov    eax,DWORD PTR [r12]
    0x280c8fa: mov    DWORD PTR [rsp+0x8],eax
    0x280c8fe: mov    rdi,r14
    0x280c901: mov    rsi,rcx
    0x280c904: call   1f99500 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PlayerTypes const&)@plt>
    0x280c909: mov    esi,DWORD PTR [rsp+0x8]
    0x280c90d: mov    rdi,r15
    0x280c910: call   1f539d0 <GameCore::Congress::Resolution::GetPlayerVotes(GameCore::PlayerTypes) const@plt>
    0x280c915: mov    DWORD PTR [rsp+0x58],eax
    0x280c919: mov    rdi,QWORD PTR [rsp+0x50]
    0x280c91e: mov    rsi,rbx
    0x280c921: call   1e4e1f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int&&)@plt>
    0x280c926: mov    esi,DWORD PTR [rsp+0x8]
    0x280c92a: mov    rdi,r15
    0x280c92d: call   1f02200 <GameCore::Congress::Resolution::GetSelectedOption(GameCore::PlayerTypes) const@plt>
    0x280c932: mov    DWORD PTR [rsp+0xc],eax
    0x280c936: mov    rdi,QWORD PTR [rsp+0x48]
    0x280c93b: lea    rsi,[rsp+0xc]
    0x280c940: call   1e1bfd0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int const&)@plt>
    0x280c945: cmp    DWORD PTR [rsp+0xc],0x1
    0x280c94a: jne    280c9ff
    0x280c950: mov    rdi,rbx
    0x280c953: lea    rsi,[rip+0x7095f6]        # 2f15f50 <typeinfo name for GameCore::Cache::UnitTrade::EventStream::Manager+0x80>
    0x280c95a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x280c95f: mov    QWORD PTR [rsp+0x30],r15
    0x280c964: mov    r15,r13
    0x280c967: mov    rbp,rbx
    0x280c96a: mov    rdi,rbx
    0x280c96d: call   1e68110 <Localization::String::toUTF8()@plt>
    0x280c972: lea    r13,[rsp+0x10]
    0x280c977: mov    rdi,r13
    0x280c97a: mov    rsi,rax
    0x280c97d: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280c982: mov    rdi,QWORD PTR [rsp+0x28]
    0x280c987: mov    rsi,r13
    0x280c98a: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280c98f: mov    rdi,r13
    0x280c992: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280c997: mov    rbx,rbp
    0x280c99a: mov    rdi,rbx
    0x280c99d: call   1e2f960 <Localization::String::~String()@plt>
    0x280c9a2: mov    r13,r15
    0x280c9a5: mov    rdi,r13
    0x280c9a8: call   1e29200 <GameCore::Definition::Resolution::GetEffect1Description() const@plt>
    0x280c9ad: mov    rdi,rbx
    0x280c9b0: mov    rsi,rax
    0x280c9b3: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280c9b8: mov    rdi,QWORD PTR [rsp+0x20]
    0x280c9bd: mov    rsi,rbx
    0x280c9c0: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280c9c5: mov    rdi,rbx
    0x280c9c8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280c9cd: mov    rdi,r13
    0x280c9d0: call   1f49c10 <GameCore::Definition::Resolution::GetEffect2Description() const@plt>
    0x280c9d5: mov    rdi,rbx
    0x280c9d8: mov    rsi,rax
    0x280c9db: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280c9e0: mov    rdi,QWORD PTR [rsp+0x18]
    0x280c9e5: mov    rsi,rbx
    0x280c9e8: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280c9ed: mov    rdi,rbx
    0x280c9f0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280c9f5: mov    r15,QWORD PTR [rsp+0x30]
    0x280c9fa: jmp    280ca93
    0x280c9ff: mov    rdi,rbx
    0x280ca02: lea    rsi,[rip+0x709563]        # 2f15f6c <typeinfo name for GameCore::Cache::UnitTrade::EventStream::Manager+0x9c>
    0x280ca09: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x280ca0e: mov    rdi,rbx
    0x280ca11: call   1e68110 <Localization::String::toUTF8()@plt>
    0x280ca16: lea    rbp,[rsp+0x10]
    0x280ca1b: mov    rdi,rbp
    0x280ca1e: mov    rsi,rax
    0x280ca21: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280ca26: mov    rdi,QWORD PTR [rsp+0x28]
    0x280ca2b: mov    rsi,rbp
    0x280ca2e: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280ca33: mov    rdi,rbp
    0x280ca36: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280ca3b: mov    rdi,rbx
    0x280ca3e: call   1e2f960 <Localization::String::~String()@plt>
    0x280ca43: mov    rdi,r13
    0x280ca46: call   1f49c10 <GameCore::Definition::Resolution::GetEffect2Description() const@plt>
    0x280ca4b: mov    rdi,rbx
    0x280ca4e: mov    rsi,rax
    0x280ca51: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280ca56: mov    rdi,QWORD PTR [rsp+0x20]
    0x280ca5b: mov    rsi,rbx
    0x280ca5e: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280ca63: mov    rdi,rbx
    0x280ca66: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280ca6b: mov    rdi,r13
    0x280ca6e: call   1e29200 <GameCore::Definition::Resolution::GetEffect1Description() const@plt>
    0x280ca73: mov    rdi,rbx
    0x280ca76: mov    rsi,rax
    0x280ca79: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x280ca7e: mov    rdi,QWORD PTR [rsp+0x18]
    0x280ca83: mov    rsi,rbx
    0x280ca86: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x280ca8b: mov    rdi,rbx
    0x280ca8e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280ca93: movsxd rsi,DWORD PTR [rsp+0x8]
    0x280ca98: lea    rdi,[rsp+0xd8]
    0x280caa0: call   1fa0890 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::operator[](unsigned long)@plt>
    0x280caa5: mov    rdi,QWORD PTR [rsp+0x38]
    0x280caaa: mov    rsi,rax
    0x280caad: call   1f928b0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x280cab2: add    r12,0x4
    0x280cab6: cmp    QWORD PTR [rsp+0x40],r12
    0x280cabb: lea    rcx,[rsp+0x8]
    0x280cac0: jne    280c8f6
    0x280cac6: lea    rdi,[rsp+0xd8]
    0x280cace: call   1efb060 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::~StaticArray()@plt>
    0x280cad3: mov    rax,r14
    0x280cad6: add    rsp,0x2d8
    0x280cadd: pop    rbx
    0x280cade: pop    r12
    0x280cae0: pop    r13
    0x280cae2: pop    r14
    0x280cae4: pop    r15
    0x280cae6: pop    rbp
    0x280cae7: ret
    0x280cae8: jmp    280cb3d
    0x280caea: jmp    280cb3d
    0x280caec: mov    rbp,rax
    0x280caef: jmp    280cb4d
    0x280caf1: mov    rbp,rax
    0x280caf4: jmp    280cb4d
    0x280caf6: jmp    280cafc
    0x280caf8: jmp    280cafc
    0x280cafa: jmp    280cafc
    0x280cafc: mov    rbp,rax
    0x280caff: lea    rdi,[rsp+0x58]
    0x280cb04: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280cb09: jmp    280cb40
    0x280cb0b: jmp    280cb0d
    0x280cb0d: mov    rbp,rax
    0x280cb10: lea    rdi,[rsp+0x10]
    0x280cb15: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x280cb1a: jmp    280cb2d
    0x280cb1c: jmp    280cb3d
    0x280cb1e: jmp    280cb3d
    0x280cb20: jmp    280cb3d
    0x280cb22: jmp    280cb3d
    0x280cb24: jmp    280cb3d
    0x280cb26: jmp    280cb3d
    0x280cb28: jmp    280cb2a
    0x280cb2a: mov    rbp,rax
    0x280cb2d: lea    rdi,[rsp+0x58]
    0x280cb32: call   1e2f960 <Localization::String::~String()@plt>
    0x280cb37: jmp    280cb40
    0x280cb39: jmp    280cb3d
    0x280cb3b: jmp    280cb3d
    0x280cb3d: mov    rbp,rax
    0x280cb40: lea    rdi,[rsp+0xd8]
    0x280cb48: call   1efb060 <Types::StaticArray<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, 64ul>::~StaticArray()@plt>
    0x280cb4d: mov    rdi,r14
    0x280cb50: call   1ef66d0 <GameCore::Cache::Congress::Manager::ReviewItemReturn::~ReviewItemReturn()@plt>
    0x280cb55: mov    rdi,rbp
    0x280cb58: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x280c800";
}
// XP2 pending 0x280bdc0
const char * GameCore::Cache::Congress::Manager::GetResolutionTypeString(GameCore::ResolutionTypes eRes) const {
    /* XP2 assembly
    0x280bdc0: push   rbx
    0x280bdc1: mov    ebx,esi
    0x280bdc3: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280bdc8: mov    rdi,rax
    0x280bdcb: mov    esi,ebx
    0x280bdcd: pop    rbx
    0x280bdce: jmp    1f271d0 <GameCore::Congress::Manager::GetResolutionTypeString(GameCore::ResolutionTypes) const@plt>
    */
    throw "TODO: reconstruct 0x280bdc0";
}
// XP2 pending 0x280bde0
GameCore::PlayerTypes GameCore::Cache::Congress::Manager::GetResolutionWinningPlayer(GameCore::ResolutionTypes inputType) const {
    /* XP2 assembly
    0x280bde0: push   rbx
    0x280bde1: mov    ebx,esi
    0x280bde3: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280bde8: mov    rdi,rax
    0x280bdeb: mov    esi,ebx
    0x280bded: call   1f00490 <GameCore::Congress::Manager::FindResolution(GameCore::ResolutionTypes) const@plt>
    0x280bdf2: test   rax,rax
    0x280bdf5: je     280be00
    0x280bdf7: mov    rdi,rax
    0x280bdfa: pop    rbx
    0x280bdfb: jmp    1e1be20 <GameCore::Congress::Resolution::GetWinningPlayer() const@plt>
    0x280be00: mov    eax,0xffffffff
    0x280be05: pop    rbx
    0x280be06: ret
    */
    throw "TODO: reconstruct 0x280bde0";
}
// XP2 pending 0x280b9b0
int GameCore::Cache::Congress::Manager::GetMaxVotesandFavorArray(GameCore::PlayerTypes tPlayer, Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & outputCosts) const {
    /* XP2 assembly
    0x280b9b0: push   rbp
    0x280b9b1: push   r15
    0x280b9b3: push   r14
    0x280b9b5: push   r12
    0x280b9b7: push   rbx
    0x280b9b8: sub    rsp,0x10
    0x280b9bc: mov    r14,rdx
    0x280b9bf: mov    r15d,esi
    0x280b9c2: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x280b9c7: mov    rbp,rax
    0x280b9ca: mov    rdi,r14
    0x280b9cd: call   1e730f0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x280b9d2: xor    ebx,ebx
    0x280b9d4: call   1f32080 <GameCore::Player::Manager::HasInstance()@plt>
    0x280b9d9: test   al,al
    0x280b9db: je     280ba3b
    0x280b9dd: mov    rdi,rbp
    0x280b9e0: mov    esi,r15d
    0x280b9e3: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x280b9e8: test   al,al
    0x280b9ea: je     280ba3b
    0x280b9ec: mov    edi,r15d
    0x280b9ef: call   1f57ce0 <GameCore::Player::Congress::Get(GameCore::PlayerTypes)@plt>
    0x280b9f4: mov    rdi,rax
    0x280b9f7: call   1f83fa0 <GameCore::Player::Congress::GetDiplomaticFavor() const@plt>
    0x280b9fc: mov    r12d,eax
    0x280b9ff: mov    ebx,0xffffffff
    0x280ba04: lea    r15,[rsp+0xc]
    0x280ba09: nop    DWORD PTR [rax+0x0]
    0x280ba10: lea    ebp,[rbx+0x2]
    0x280ba13: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x280ba18: mov    rdi,rax
    0x280ba1b: mov    esi,ebp
    0x280ba1d: call   1e23e30 <GameCore::Rules::Economic::Instance::GetFavorCostOfVotes(int)@plt>
    0x280ba22: mov    DWORD PTR [rsp+0xc],eax
    0x280ba26: mov    rdi,r14
    0x280ba29: mov    rsi,r15
    0x280ba2c: call   1e1bfd0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::push_back(int const&)@plt>
    0x280ba31: add    ebx,0x1
    0x280ba34: cmp    DWORD PTR [rsp+0xc],r12d
    0x280ba39: jle    280ba10
    0x280ba3b: mov    eax,ebx
    0x280ba3d: add    rsp,0x10
    0x280ba41: pop    rbx
    0x280ba42: pop    r12
    0x280ba44: pop    r14
    0x280ba46: pop    r15
    0x280ba48: pop    rbp
    0x280ba49: ret
    */
    throw "TODO: reconstruct 0x280b9b0";
}
// XP2 pending 0x280cb60
int GameCore::Cache::Congress::Manager::GetTurnsUntilSpecialMeeting() const {
    /* XP2 assembly
    0x280cb60: push   rbp
    0x280cb61: push   rbx
    0x280cb62: push   rax
    0x280cb63: call   1e685a0 <GameCore::Rules::Diplomacy::Get()@plt>
    0x280cb68: mov    rdi,rax
    0x280cb6b: call   1fb1130 <GameCore::Rules::Diplomacy::Instance::GetWorldCongressTurnsBetweenSpecialSessions()@plt>
    0x280cb70: mov    ebx,eax
    0x280cb72: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280cb77: mov    rdi,rax
    0x280cb7a: call   1e4ae60 <GameCore::Congress::Manager::GetLastSpecialCongressTurn() const@plt>
    0x280cb7f: mov    ebp,eax
    0x280cb81: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x280cb86: mov    rdi,rax
    0x280cb89: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x280cb8e: sub    ebp,eax
    0x280cb90: xor    eax,eax
    0x280cb92: add    ebp,ebx
    0x280cb94: cmovs  ebp,eax
    0x280cb97: mov    eax,ebp
    0x280cb99: add    rsp,0x8
    0x280cb9d: pop    rbx
    0x280cb9e: pop    rbp
    0x280cb9f: ret
    */
    throw "TODO: reconstruct 0x280cb60";
}
// XP2 pending 0x280c210
int GameCore::Cache::Congress::Manager::GetTurnsUntilMeeting() const {
    /* XP2 assembly
    0x280c210: push   rax
    0x280c211: call   1e31b50 <GameCore::Congress::Manager::Get()@plt>
    0x280c216: mov    rdi,rax
    0x280c219: pop    rax
    0x280c21a: jmp    1e1a400 <GameCore::Congress::Manager::GetTurnsUntilNextNormalSession() const@plt>
    */
    throw "TODO: reconstruct 0x280c210";
}
// XP2 pending 0x280c220
GameCore::FixedPoint GameCore::Cache::Congress::Manager::GetTurnPercentage() const {
    /* XP2 assembly
    0x280c220: push   rbp
    0x280c221: push   rbx
    0x280c222: push   rax
    0x280c223: mov    rbx,rdi
    0x280c226: call   1e685a0 <GameCore::Rules::Diplomacy::Get()@plt>
    0x280c22b: mov    rdi,rax
    0x280c22e: call   1eecae0 <GameCore::Rules::Diplomacy::Instance::GetWorldCongressTurnsBetweenSessions()@plt>
    0x280c233: mov    ebp,eax
    0x280c235: call   1e6aba0 <GameCore::Cache::Congress::Manager::GetTurnsUntilMeeting() const@plt>
    0x280c23a: cvtsi2ss xmm1,ebp
    0x280c23e: sub    ebp,eax
    0x280c240: cvtsi2ss xmm0,ebp
    0x280c244: mulss  xmm0,DWORD PTR [rip+0x626330]        # 2e3257c <typeinfo name for GameCore::Message::Slot<GameCore::AI::Planning::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::Planning::Manager*, void (GameCore::AI::Planning::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x8c>
    0x280c24c: divss  xmm0,xmm1
    0x280c250: mov    rdi,rbx
    0x280c253: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x280c258: mov    rax,rbx
    0x280c25b: add    rsp,0x8
    0x280c25f: pop    rbx
    0x280c260: pop    rbp
    0x280c261: ret
    */
    throw "TODO: reconstruct 0x280c220";
}
// XP2 pending 0x280c270
bool GameCore::Cache::Congress::Manager::IsInSession() const {
    /* XP2 assembly
    0x280c270: push   rax
    0x280c271: mov    edi,0xb52a667b
    0x280c276: call   1f8ca50 <GameCore::Phase::Processor::IsCurrentTurnSegment(GameCore::TurnSegmentTypes)@plt>
    0x280c27b: test   al,al
    0x280c27d: je     280c283
    0x280c27f: mov    al,0x1
    0x280c281: pop    rcx
    0x280c282: ret
    0x280c283: mov    edi,0x2c2337c1
    0x280c288: pop    rax
    0x280c289: jmp    1f8ca50 <GameCore::Phase::Processor::IsCurrentTurnSegment(GameCore::TurnSegmentTypes)@plt>
    */
    throw "TODO: reconstruct 0x280c270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Congress::Manager::ReviewItemReturn
// XP2 pending 0x27ba980
GameCore::Cache::Congress::Manager::ReviewItemReturn::~ReviewItemReturn() {
    /* XP2 assembly
    0x27ba980: push   rbx
    0x27ba981: mov    rbx,rdi
    0x27ba984: lea    rdi,[rbx+0x90]
    0x27ba98b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ba990: lea    rdi,[rbx+0x78]
    0x27ba994: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ba999: lea    rdi,[rbx+0x60]
    0x27ba99d: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ba9a2: lea    rdi,[rbx+0x48]
    0x27ba9a6: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ba9ab: lea    rdi,[rbx+0x30]
    0x27ba9af: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ba9b4: lea    rdi,[rbx+0x18]
    0x27ba9b8: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27ba9bd: mov    rdi,rbx
    0x27ba9c0: pop    rbx
    0x27ba9c1: jmp    1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x27ba980";
}
// XP2 pending 0x280cf70
GameCore::Cache::Congress::Manager::ReviewItemReturn::ReviewItemReturn() {
    /* XP2 assembly
    0x280cf70: push   rbp
    0x280cf71: push   r15
    0x280cf73: push   r14
    0x280cf75: push   r13
    0x280cf77: push   r12
    0x280cf79: push   rbx
    0x280cf7a: push   rax
    0x280cf7b: mov    rbx,rdi
    0x280cf7e: call   1e99540 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280cf83: lea    r14,[rbx+0x18]
    0x280cf87: mov    rdi,r14
    0x280cf8a: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280cf8f: lea    r15,[rbx+0x30]
    0x280cf93: mov    rdi,r15
    0x280cf96: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280cf9b: lea    r12,[rbx+0x48]
    0x280cf9f: mov    rdi,r12
    0x280cfa2: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280cfa7: lea    rbp,[rbx+0x60]
    0x280cfab: mov    rdi,rbp
    0x280cfae: call   1e5d3f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280cfb3: lea    r13,[rbx+0x78]
    0x280cfb7: mov    rdi,r13
    0x280cfba: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280cfbf: lea    rdi,[rbx+0x90]
    0x280cfc6: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x280cfcb: add    rsp,0x8
    0x280cfcf: pop    rbx
    0x280cfd0: pop    r12
    0x280cfd2: pop    r13
    0x280cfd4: pop    r14
    0x280cfd6: pop    r15
    0x280cfd8: pop    rbp
    0x280cfd9: ret
    0x280cfda: mov    QWORD PTR [rsp],rax
    0x280cfde: mov    rdi,r13
    0x280cfe1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280cfe6: jmp    280cfec
    0x280cfe8: mov    QWORD PTR [rsp],rax
    0x280cfec: mov    rdi,rbp
    0x280cfef: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280cff4: jmp    280cffa
    0x280cff6: mov    QWORD PTR [rsp],rax
    0x280cffa: mov    rdi,r12
    0x280cffd: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d002: jmp    280d008
    0x280d004: mov    QWORD PTR [rsp],rax
    0x280d008: mov    rdi,r15
    0x280d00b: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d010: jmp    280d016
    0x280d012: mov    QWORD PTR [rsp],rax
    0x280d016: mov    rdi,r14
    0x280d019: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d01e: mov    rdi,rbx
    0x280d021: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d026: mov    rdi,QWORD PTR [rsp]
    0x280d02a: call   1f76d40 <_Unwind_Resume@plt>
    0x280d02f: mov    QWORD PTR [rsp],rax
    0x280d033: jmp    280d01e
    */
    throw "TODO: reconstruct 0x280cf70";
}
// XP2 pending 0x280d5b0
GameCore::Cache::Congress::Manager::ReviewItemReturn::ReviewItemReturn(const GameCore::Cache::Congress::Manager::ReviewItemReturn &) {
    /* XP2 assembly
    0x280d5b0: push   rbp
    0x280d5b1: push   r15
    0x280d5b3: push   r14
    0x280d5b5: push   r13
    0x280d5b7: push   r12
    0x280d5b9: push   rbx
    0x280d5ba: push   rax
    0x280d5bb: mov    rbx,rsi
    0x280d5be: mov    r13,rdi
    0x280d5c1: call   1fb6890 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x280d5c6: lea    rbp,[r13+0x18]
    0x280d5ca: lea    rsi,[rbx+0x18]
    0x280d5ce: mov    rdi,rbp
    0x280d5d1: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x280d5d6: lea    r15,[r13+0x30]
    0x280d5da: lea    rsi,[rbx+0x30]
    0x280d5de: mov    rdi,r15
    0x280d5e1: mov    QWORD PTR [rsp],rbp
    0x280d5e5: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x280d5ea: lea    r12,[r13+0x48]
    0x280d5ee: lea    rsi,[rbx+0x48]
    0x280d5f2: mov    rdi,r12
    0x280d5f5: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x280d5fa: lea    rbp,[r13+0x60]
    0x280d5fe: lea    rsi,[rbx+0x60]
    0x280d602: mov    rdi,rbp
    0x280d605: call   1f7f740 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x280d60a: lea    r14,[r13+0x78]
    0x280d60e: lea    rsi,[rbx+0x78]
    0x280d612: mov    rdi,r14
    0x280d615: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x280d61a: lea    rdi,[r13+0x90]
    0x280d621: add    rbx,0x90
    0x280d628: mov    rsi,rbx
    0x280d62b: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x280d630: add    rsp,0x8
    0x280d634: pop    rbx
    0x280d635: pop    r12
    0x280d637: pop    r13
    0x280d639: pop    r14
    0x280d63b: pop    r15
    0x280d63d: pop    rbp
    0x280d63e: ret
    0x280d63f: mov    rbx,rax
    0x280d642: mov    rdi,r14
    0x280d645: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d64a: jmp    280d64f
    0x280d64c: mov    rbx,rax
    0x280d64f: mov    rdi,rbp
    0x280d652: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d657: jmp    280d65c
    0x280d659: mov    rbx,rax
    0x280d65c: mov    rdi,r12
    0x280d65f: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d664: jmp    280d669
    0x280d666: mov    rbx,rax
    0x280d669: mov    rdi,r15
    0x280d66c: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d671: jmp    280d676
    0x280d673: mov    rbx,rax
    0x280d676: mov    rdi,QWORD PTR [rsp]
    0x280d67a: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d67f: mov    rdi,r13
    0x280d682: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d687: mov    rdi,rbx
    0x280d68a: call   1f76d40 <_Unwind_Resume@plt>
    0x280d68f: mov    rbx,rax
    0x280d692: jmp    280d67f
    */
    throw "TODO: reconstruct 0x280d5b0";
}
// XP2 pending 0x280d710
GameCore::Cache::Congress::Manager::ReviewItemReturn::ReviewItemReturn(GameCore::Cache::Congress::Manager::ReviewItemReturn &&) {
    /* XP2 assembly
    0x280d710: push   rbp
    0x280d711: push   r15
    0x280d713: push   r14
    0x280d715: push   r13
    0x280d717: push   r12
    0x280d719: push   rbx
    0x280d71a: push   rax
    0x280d71b: mov    rbx,rsi
    0x280d71e: mov    r13,rdi
    0x280d721: call   1f56ea0 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x280d726: lea    rbp,[r13+0x18]
    0x280d72a: lea    rsi,[rbx+0x18]
    0x280d72e: mov    rdi,rbp
    0x280d731: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x280d736: lea    r15,[r13+0x30]
    0x280d73a: lea    rsi,[rbx+0x30]
    0x280d73e: mov    rdi,r15
    0x280d741: mov    QWORD PTR [rsp],rbp
    0x280d745: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x280d74a: lea    r12,[r13+0x48]
    0x280d74e: lea    rsi,[rbx+0x48]
    0x280d752: mov    rdi,r12
    0x280d755: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x280d75a: lea    rbp,[r13+0x60]
    0x280d75e: lea    rsi,[rbx+0x60]
    0x280d762: mov    rdi,rbp
    0x280d765: call   1e354c0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x280d76a: lea    r14,[r13+0x78]
    0x280d76e: lea    rsi,[rbx+0x78]
    0x280d772: mov    rdi,r14
    0x280d775: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x280d77a: lea    rdi,[r13+0x90]
    0x280d781: add    rbx,0x90
    0x280d788: mov    rsi,rbx
    0x280d78b: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x280d790: add    rsp,0x8
    0x280d794: pop    rbx
    0x280d795: pop    r12
    0x280d797: pop    r13
    0x280d799: pop    r14
    0x280d79b: pop    r15
    0x280d79d: pop    rbp
    0x280d79e: ret
    0x280d79f: mov    rbx,rax
    0x280d7a2: mov    rdi,r14
    0x280d7a5: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d7aa: jmp    280d7af
    0x280d7ac: mov    rbx,rax
    0x280d7af: mov    rdi,rbp
    0x280d7b2: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d7b7: jmp    280d7bc
    0x280d7b9: mov    rbx,rax
    0x280d7bc: mov    rdi,r12
    0x280d7bf: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d7c4: jmp    280d7c9
    0x280d7c6: mov    rbx,rax
    0x280d7c9: mov    rdi,r15
    0x280d7cc: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d7d1: jmp    280d7d6
    0x280d7d3: mov    rbx,rax
    0x280d7d6: mov    rdi,QWORD PTR [rsp]
    0x280d7da: call   1f4f2f0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d7df: mov    rdi,r13
    0x280d7e2: call   1fb9248 <Types::Vector<GameCore::PlayerTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x280d7e7: mov    rdi,rbx
    0x280d7ea: call   1f76d40 <_Unwind_Resume@plt>
    0x280d7ef: mov    rbx,rax
    0x280d7f2: jmp    280d7df
    */
    throw "TODO: reconstruct 0x280d710";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Congress::Manager::Values
// XP2 pending 0x280cca0
GameCore::Cache::Congress::Manager::Values::Values() {
    /* XP2 assembly
    0x280cca0: jmp    1f9f600 <GameCore::Cache::Congress::Manager::WorldCongressInfoCache::WorldCongressInfoCache()@plt>
    */
    throw "TODO: reconstruct 0x280cca0";
}
// XP2 pending 0x280ccb0
GameCore::Cache::Congress::Manager::Values::~Values() {
    /* XP2 assembly
    0x280ccb0: jmp    1e08520 <GameCore::Cache::Congress::Manager::WorldCongressInfoCache::~WorldCongressInfoCache()@plt>
    */
    throw "TODO: reconstruct 0x280ccb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Cache::Congress::Manager::WorldCongressInfoCache
// XP2 pending 0x280d0d0
GameCore::Cache::Congress::Manager::WorldCongressInfoCache::WorldCongressInfoCache() {
    /* XP2 assembly
    0x280d0d0: jmp    1e9c170 <GameCore::Congress::Reflection::Constants1::Constants1()@plt>
    */
    throw "TODO: reconstruct 0x280d0d0";
}
// XP2 pending 0x280d0f0
GameCore::Cache::Congress::Manager::WorldCongressInfoCache::~WorldCongressInfoCache() {
    /* XP2 assembly
    0x280d0f0: jmp    1e1c000 <GameCore::Congress::Reflection::Constants1::~Constants1()@plt>
    */
    throw "TODO: reconstruct 0x280d0f0";
}
#endif // XP2 scaffold
