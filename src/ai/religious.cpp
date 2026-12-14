
#if 0 // XP2 scaffold
// GameCore::AI::BeliefAnalysis
// XP2 pending 0x2179550
GameCore::AI::BeliefAnalysis::~BeliefAnalysis() {
    /* XP2 assembly
    0x2179550: add    rdi,0x18
    0x2179554: jmp    1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2179550";
}
// XP2 pending 0x2172130
GameCore::AI::BeliefAnalysis::BeliefAnalysis() {
    /* XP2 assembly
    0x2172130: push   rbx
    0x2172131: mov    rbx,rdi
    0x2172134: mov    QWORD PTR [rbx],0x0
    0x217213b: mov    QWORD PTR [rbx+0x8],0xffffffffffffffff
    0x2172143: mov    BYTE PTR [rbx+0x10],0x0
    0x2172147: lea    rdi,[rbx+0x14]
    0x217214b: mov    esi,0xffffffff
    0x2172150: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2172155: add    rbx,0x18
    0x2172159: mov    rdi,rbx
    0x217215c: pop    rbx
    0x217215d: jmp    1f8eb50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x2172130";
}
// XP2 pending 0x2172170
GameCore::AI::BeliefAnalysis::BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs) {
    /* XP2 assembly
    0x2172170: push   r15
    0x2172172: push   r14
    0x2172174: push   r12
    0x2172176: push   rbx
    0x2172177: sub    rsp,0x18
    0x217217b: mov    r12,rsi
    0x217217e: mov    rbx,rdi
    0x2172181: mov    QWORD PTR [rbx],0x0
    0x2172188: mov    QWORD PTR [rbx+0x8],0xffffffffffffffff
    0x2172190: mov    BYTE PTR [rbx+0x10],0x0
    0x2172194: lea    r15,[rbx+0x14]
    0x2172198: mov    esi,0xffffffff
    0x217219d: mov    rdi,r15
    0x21721a0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21721a5: lea    r14,[rbx+0x18]
    0x21721a9: mov    rdi,r14
    0x21721ac: call   1f8eb50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21721b1: mov    rax,QWORD PTR [rbx]
    0x21721b4: mov    rcx,QWORD PTR [r12]
    0x21721b8: mov    QWORD PTR [rbx],rcx
    0x21721bb: mov    QWORD PTR [r12],rax
    0x21721bf: mov    eax,DWORD PTR [rbx+0x8]
    0x21721c2: mov    ecx,DWORD PTR [r12+0x8]
    0x21721c7: mov    DWORD PTR [rbx+0x8],ecx
    0x21721ca: mov    DWORD PTR [r12+0x8],eax
    0x21721cf: mov    eax,DWORD PTR [rbx+0xc]
    0x21721d2: mov    ecx,DWORD PTR [r12+0xc]
    0x21721d7: mov    DWORD PTR [rbx+0xc],ecx
    0x21721da: mov    DWORD PTR [r12+0xc],eax
    0x21721df: mov    al,BYTE PTR [rbx+0x10]
    0x21721e2: mov    cl,BYTE PTR [r12+0x10]
    0x21721e7: mov    BYTE PTR [rbx+0x10],cl
    0x21721ea: mov    BYTE PTR [r12+0x10],al
    0x21721ef: mov    rdi,rsp
    0x21721f2: mov    rsi,r15
    0x21721f5: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21721fa: lea    rbx,[r12+0x14]
    0x21721ff: mov    rdi,r15
    0x2172202: mov    rsi,rbx
    0x2172205: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x217220a: mov    rsi,rsp
    0x217220d: mov    rdi,rbx
    0x2172210: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2172215: mov    rdi,rsp
    0x2172218: mov    rsi,r14
    0x217221b: call   1e22fc0 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x2172220: add    r12,0x18
    0x2172224: mov    rdi,r14
    0x2172227: mov    rsi,r12
    0x217222a: call   1ee6fb0 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x217222f: mov    rsi,rsp
    0x2172232: mov    rdi,r12
    0x2172235: call   1ee6fb0 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x217223a: mov    rdi,rsp
    0x217223d: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2172242: add    rsp,0x18
    0x2172246: pop    rbx
    0x2172247: pop    r12
    0x2172249: pop    r14
    0x217224b: pop    r15
    0x217224d: ret
    0x217224e: mov    rbx,rax
    0x2172251: mov    rdi,rsp
    0x2172254: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2172259: jmp    217225e
    0x217225b: mov    rbx,rax
    0x217225e: mov    rdi,r14
    0x2172261: call   1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2172266: mov    rdi,rbx
    0x2172269: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2172170";
}
// XP2 pending 0x217a9e0
GameCore::AI::BeliefAnalysis & GameCore::AI::BeliefAnalysis::operator=(const GameCore::AI::BeliefAnalysis & rhs) {
    /* XP2 assembly
    0x217a9e0: push   r14
    0x217a9e2: push   rbx
    0x217a9e3: push   rax
    0x217a9e4: mov    rbx,rsi
    0x217a9e7: mov    r14,rdi
    0x217a9ea: mov    al,BYTE PTR [rbx+0x10]
    0x217a9ed: mov    BYTE PTR [r14+0x10],al
    0x217a9f1: movups xmm0,XMMWORD PTR [rbx]
    0x217a9f4: movups XMMWORD PTR [r14],xmm0
    0x217a9f8: lea    rdi,[r14+0x14]
    0x217a9fc: lea    rsi,[rbx+0x14]
    0x217aa00: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x217aa05: lea    rdi,[r14+0x18]
    0x217aa09: add    rbx,0x18
    0x217aa0d: mov    rsi,rbx
    0x217aa10: call   1eab8b0 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x217aa15: mov    rax,r14
    0x217aa18: add    rsp,0x8
    0x217aa1c: pop    rbx
    0x217aa1d: pop    r14
    0x217aa1f: ret
    */
    throw "TODO: reconstruct 0x217a9e0";
}
// XP2 pending 0x2171790
void GameCore::AI::BeliefAnalysis::Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2171790: push   r15
    0x2171792: push   r14
    0x2171794: push   r12
    0x2171796: push   rbx
    0x2171797: sub    rsp,0x18
    0x217179b: mov    r14,rdi
    0x217179e: mov    DWORD PTR [r14+0x8],esi
    0x21717a2: mov    QWORD PTR [r14],rdx
    0x21717a5: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x21717aa: mov    esi,DWORD PTR [r14+0x8]
    0x21717ae: mov    rdi,rax
    0x21717b1: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x21717b6: mov    rbx,rax
    0x21717b9: test   rbx,rbx
    0x21717bc: je     2171897
    0x21717c2: mov    rdi,rbx
    0x21717c5: call   1f16030 <GameCore::Definition::Belief::GetBeliefClassTypeReference() const@plt>
    0x21717ca: mov    rdi,rax
    0x21717cd: call   1e347d0 <GameCore::Definition::BeliefClass::GetCollectionIndex() const@plt>
    0x21717d2: mov    DWORD PTR [r14+0xc],eax
    0x21717d6: add    r14,0x18
    0x21717da: mov    rdi,r14
    0x21717dd: call   1e9db50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21717e2: test   eax,eax
    0x21717e4: jne    2171897
    0x21717ea: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21717ef: mov    rdi,rax
    0x21717f2: call   1e51650 <GameCore::Game::Instance::GetGameEffects()@plt>
    0x21717f7: mov    rdi,rax
    0x21717fa: call   1e02540 <GameEffects::Instance::GetDatabaseUtility()@plt>
    0x21717ff: mov    r15,rax
    0x2171802: call   1e64050 <GameEffects::DatabaseUtility::GetBeliefModifiersSql()@plt>
    0x2171807: mov    r12,rax
    0x217180a: mov    rdi,rbx
    0x217180d: call   1ea0e60 <GameCore::Definition::Belief::GetBeliefType() const@plt>
    0x2171812: mov    rdi,rsp
    0x2171815: mov    rsi,r15
    0x2171818: mov    rdx,r12
    0x217181b: mov    rcx,rax
    0x217181e: call   1f18110 <GameEffects::DatabaseUtility::GetModifierDefinitions(char const*, char const*) const@plt>
    0x2171823: mov    rax,QWORD PTR [rsp+0x8]
    0x2171828: sub    rax,QWORD PTR [rsp]
    0x217182c: shr    rax,0x4
    0x2171830: mov    esi,eax
    0x2171832: mov    rdi,r14
    0x2171835: call   1e45170 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x217183a: mov    rbx,QWORD PTR [rsp]
    0x217183e: mov    r12,QWORD PTR [rsp+0x8]
    0x2171843: cmp    rbx,r12
    0x2171846: je     217188f
    0x2171848: nop    DWORD PTR [rax+rax*1+0x0]
    0x2171850: mov    rdi,r14
    0x2171853: call   1e02d50 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::push_back()@plt>
    0x2171858: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x217185d: mov    rdi,rax
    0x2171860: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2171865: mov    rdi,rax
    0x2171868: call   1f8b130 <GameCore::AI::GlobalAi::GetEffectAnalyzer()@plt>
    0x217186d: mov    r15,rax
    0x2171870: mov    rdi,r14
    0x2171873: call   1f2fe20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2171878: mov    rdi,r15
    0x217187b: mov    rsi,rbx
    0x217187e: mov    rdx,rax
    0x2171881: call   1ed4e70 <GameCore::AI::GameEffectAnalyzer::InitializeModifierAnalysis(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, GameCore::AI::ModifierAnalyzer&)@plt>
    0x2171886: add    rbx,0x10
    0x217188a: cmp    r12,rbx
    0x217188d: jne    2171850
    0x217188f: mov    rdi,rsp
    0x2171892: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x2171897: add    rsp,0x18
    0x217189b: pop    rbx
    0x217189c: pop    r12
    0x217189e: pop    r14
    0x21718a0: pop    r15
    0x21718a2: ret
    0x21718a3: jmp    21718a5
    0x21718a5: mov    rbx,rax
    0x21718a8: mov    rdi,rsp
    0x21718ab: call   1fb3e20 <std::__1::__vector_base<std::__1::shared_ptr<GameEffects::IModifierDefinition>, GameEffects::Memory::Allocator<std::__1::shared_ptr<GameEffects::IModifierDefinition> > >::~__vector_base()@plt>
    0x21718b0: mov    rdi,rbx
    0x21718b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2171790";
}
// XP2 pending 0x2172270
void GameCore::AI::BeliefAnalysis::Execute(const uint32 threadId) {
    /* XP2 assembly
    0x2172270: push   rbp
    0x2172271: push   r15
    0x2172273: push   r14
    0x2172275: push   r12
    0x2172277: push   rbx
    0x2172278: sub    rsp,0x20
    0x217227c: mov    r15,rdi
    0x217227f: cmp    QWORD PTR [r15],0x0
    0x2172283: je     21722cf
    0x2172285: cmp    DWORD PTR [r15+0x8],0xffffffff
    0x217228a: je     21722cf
    0x217228c: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2172291: mov    rbx,rax
    0x2172294: mov    BYTE PTR [r15+0x10],0x0
    0x2172299: mov    esi,DWORD PTR [r15+0x8]
    0x217229d: mov    rdi,rbx
    0x21722a0: call   1fb91f0 <GameCore::Game::Religion::IsInSomePantheon(GameCore::BeliefTypes) const@plt>
    0x21722a5: test   al,al
    0x21722a7: jne    21722b9
    0x21722a9: mov    esi,DWORD PTR [r15+0x8]
    0x21722ad: mov    rdi,rbx
    0x21722b0: call   1fb92d0 <GameCore::Game::Religion::IsInSomeReligion(GameCore::BeliefTypes) const@plt>
    0x21722b5: test   al,al
    0x21722b7: je     21722dc
    0x21722b9: mov    BYTE PTR [r15+0x10],0x1
    0x21722be: add    r15,0x14
    0x21722c2: mov    esi,0xffffffff
    0x21722c7: mov    rdi,r15
    0x21722ca: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21722cf: add    rsp,0x20
    0x21722d3: pop    rbx
    0x21722d4: pop    r12
    0x21722d6: pop    r14
    0x21722d8: pop    r15
    0x21722da: pop    rbp
    0x21722db: ret
    0x21722dc: mov    rdi,QWORD PTR [r15]
    0x21722df: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21722e4: mov    rdi,rbx
    0x21722e7: mov    esi,eax
    0x21722e9: call   1f7d6e0 <GameCore::Game::Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes) const@plt>
    0x21722ee: mov    r14,rax
    0x21722f1: test   r14,r14
    0x21722f4: je     2172357
    0x21722f6: add    r14,0x20
    0x21722fa: mov    rdi,r14
    0x21722fd: call   1fa3350 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::begin() const@plt>
    0x2172302: mov    rbx,rax
    0x2172305: mov    rdi,r14
    0x2172308: call   1eafc00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::end() const@plt>
    0x217230d: mov    r14,rax
    0x2172310: cmp    rbx,r14
    0x2172313: je     2172357
    0x2172315: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2172320: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2172325: mov    esi,DWORD PTR [rbx]
    0x2172327: mov    rdi,rax
    0x217232a: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x217232f: test   rax,rax
    0x2172332: je     217234e
    0x2172334: mov    rdi,rax
    0x2172337: call   1f16030 <GameCore::Definition::Belief::GetBeliefClassTypeReference() const@plt>
    0x217233c: mov    rdi,rax
    0x217233f: call   1e347d0 <GameCore::Definition::BeliefClass::GetCollectionIndex() const@plt>
    0x2172344: cmp    eax,DWORD PTR [r15+0xc]
    0x2172348: je     21722b9
    0x217234e: add    rbx,0x4
    0x2172352: cmp    r14,rbx
    0x2172355: jne    2172320
    0x2172357: lea    r14,[r15+0x14]
    0x217235b: xor    esi,esi
    0x217235d: mov    rdi,r14
    0x2172360: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2172365: mov    rdi,QWORD PTR [r15]
    0x2172368: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x217236d: lea    rbx,[rsp+0x18]
    0x2172372: mov    rdi,rbx
    0x2172375: mov    rsi,rax
    0x2172378: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x217237d: mov    ebp,DWORD PTR [r15+0x8]
    0x2172381: lea    r12,[rsp+0x8]
    0x2172386: mov    rdi,r12
    0x2172389: mov    rsi,rbx
    0x217238c: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2172391: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2172396: mov    rdi,rax
    0x2172399: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x217239e: mov    esi,0x2
    0x21723a3: mov    rdi,rax
    0x21723a6: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x21723ab: mov    r9,QWORD PTR [r15]
    0x21723ae: add    r15,0x18
    0x21723b2: mov    QWORD PTR [rsp],r15
    0x21723b6: lea    rbx,[rsp+0x10]
    0x21723bb: xor    ecx,ecx
    0x21723bd: mov    esi,ebp
    0x21723bf: mov    rdi,rbx
    0x21723c2: mov    rdx,r12
    0x21723c5: mov    r8d,eax
    0x21723c8: call   1e1e800 <GameCore::AI::ValueManager::Value(GameCore::BeliefTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x21723cd: mov    rdi,r14
    0x21723d0: mov    rsi,rbx
    0x21723d3: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21723d8: jmp    21722cf
    */
    throw "TODO: reconstruct 0x2172270";
}
// XP2 pending 0x2179f00
GameCore::BeliefTypes GameCore::AI::BeliefAnalysis::GetBelief() const {
    /* XP2 assembly
    0x2179f00: mov    eax,DWORD PTR [rdi+0x8]
    0x2179f03: ret
    */
    throw "TODO: reconstruct 0x2179f00";
}
// XP2 pending 0x217a5b0
GameCore::BeliefClassTypes GameCore::AI::BeliefAnalysis::GetBeliefClass() const {
    /* XP2 assembly
    0x217a5b0: mov    eax,DWORD PTR [rdi+0xc]
    0x217a5b3: ret
    */
    throw "TODO: reconstruct 0x217a5b0";
}
// XP2 pending 0x2179f20
GameCore::FixedPoint GameCore::AI::BeliefAnalysis::GetBonus() const {
    /* XP2 assembly
    0x2179f20: push   rbx
    0x2179f21: mov    rbx,rdi
    0x2179f24: add    rsi,0x14
    0x2179f28: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2179f2d: mov    rax,rbx
    0x2179f30: pop    rbx
    0x2179f31: ret
    */
    throw "TODO: reconstruct 0x2179f20";
}
// XP2 pending 0x2179f10
bool GameCore::AI::BeliefAnalysis::IsTaken() const {
    /* XP2 assembly
    0x2179f10: mov    al,BYTE PTR [rdi+0x10]
    0x2179f13: ret
    */
    throw "TODO: reconstruct 0x2179f10";
}
// XP2 pending 0x2171f70
AutoVariableString GameCore::AI::BeliefAnalysis::toString() const {
    /* XP2 assembly
    0x2171f70: push   rbp
    0x2171f71: push   r15
    0x2171f73: push   r14
    0x2171f75: push   r12
    0x2171f77: push   rbx
    0x2171f78: mov    rbx,rsi
    0x2171f7b: mov    r14,rdi
    0x2171f7e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2171f83: mov    esi,0x40
    0x2171f88: mov    rdi,r14
    0x2171f8b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2171f90: mov    r15d,DWORD PTR [rbx+0x8]
    0x2171f94: mov    r12,QWORD PTR [rbx]
    0x2171f97: movzx  ebp,BYTE PTR [rbx+0x10]
    0x2171f9b: add    rbx,0x14
    0x2171f9f: mov    rdi,rbx
    0x2171fa2: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2171fa7: cvtss2sd xmm0,xmm0
    0x2171fab: lea    rsi,[rip+0xcbb412]        # 2e2d3c4 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x74>
    0x2171fb2: mov    al,0x1
    0x2171fb4: mov    rdi,r14
    0x2171fb7: mov    edx,r15d
    0x2171fba: mov    rcx,r12
    0x2171fbd: mov    r8d,ebp
    0x2171fc0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2171fc5: mov    rax,r14
    0x2171fc8: pop    rbx
    0x2171fc9: pop    r12
    0x2171fcb: pop    r14
    0x2171fcd: pop    r15
    0x2171fcf: pop    rbp
    0x2171fd0: ret
    0x2171fd1: mov    rbx,rax
    0x2171fd4: mov    rdi,r14
    0x2171fd7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2171fdc: mov    rdi,rbx
    0x2171fdf: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2171f70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BeliefAnalysisJob
// XP2 pending 0x217a5d0
GameCore::AI::BeliefAnalysisJob::~BeliefAnalysisJob() {
    /* XP2 assembly
    0x217a5d0: push   rbx
    0x217a5d1: mov    rbx,rdi
    0x217a5d4: call   1e147b0 <Platform::Job::~Job()@plt>
    0x217a5d9: mov    rdi,rbx
    0x217a5dc: pop    rbx
    0x217a5dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x217a5d0";
}
// XP2 pending 0x21723e0
GameCore::AI::BeliefAnalysisJob::BeliefAnalysisJob() {
    /* XP2 assembly
    0x21723e0: push   rbx
    0x21723e1: mov    rbx,rdi
    0x21723e4: call   1f4b010 <Platform::Job::Job()@plt>
    0x21723e9: mov    rax,QWORD PTR [rip+0x19a8ad0]        # 3b1aec0 <vtable for GameCore::AI::BeliefAnalysisJob+0xfbfd0>
    0x21723f0: add    rax,0x10
    0x21723f4: mov    QWORD PTR [rbx],rax
    0x21723f7: mov    QWORD PTR [rbx+0x28],0x0
    0x21723ff: mov    BYTE PTR [rbx+0x30],0x0
    0x2172403: pop    rbx
    0x2172404: ret
    */
    throw "TODO: reconstruct 0x21723e0";
}
// XP2 pending 0x2172410
void GameCore::AI::BeliefAnalysisJob::Initialize(Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1, 0> > & evaluations) {
    /* XP2 assembly
    0x2172410: mov    QWORD PTR [rdi+0x28],rsi
    0x2172414: ret
    */
    throw "TODO: reconstruct 0x2172410";
}
// XP2 pending 0x2172420
void GameCore::AI::BeliefAnalysisJob::Execute(const uint32 threadId) {
    /* XP2 assembly
    0x2172420: push   r15
    0x2172422: push   r14
    0x2172424: push   rbx
    0x2172425: mov    r14,rdi
    0x2172428: mov    r15,QWORD PTR [r14+0x28]
    0x217242c: test   r15,r15
    0x217242f: je     2172461
    0x2172431: mov    rdi,r15
    0x2172434: call   1f80260 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2172439: mov    rbx,rax
    0x217243c: mov    rdi,r15
    0x217243f: call   1ea8890 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2172444: mov    r15,rax
    0x2172447: cmp    rbx,r15
    0x217244a: je     2172461
    0x217244c: nop    DWORD PTR [rax+0x0]
    0x2172450: mov    rdi,rbx
    0x2172453: call   1e66e10 <GameCore::AI::BeliefAnalysis::Execute(unsigned int)@plt>
    0x2172458: add    rbx,0x30
    0x217245c: cmp    r15,rbx
    0x217245f: jne    2172450
    0x2172461: mov    BYTE PTR [r14+0x30],0x1
    0x2172466: pop    rbx
    0x2172467: pop    r14
    0x2172469: pop    r15
    0x217246b: ret
    */
    throw "TODO: reconstruct 0x2172420";
}
// XP2 pending 0x21813e0
void GameCore::AI::BeliefAnalysisJob::ResetTurn() {
    /* XP2 assembly
    0x21813e0: mov    BYTE PTR [rdi+0x30],0x0
    0x21813e4: ret
    */
    throw "TODO: reconstruct 0x21813e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityReligionAnalysis
// XP2 pending 0x217a2b0
GameCore::AI::CityReligionAnalysis::CityReligionAnalysis() {
    /* XP2 assembly
    0x217a2b0: push   rbx
    0x217a2b1: mov    rbx,rdi
    0x217a2b4: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x217a2b9: lea    rdi,[rbx+0x8]
    0x217a2bd: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x217a2c2: lea    rdi,[rbx+0x10]
    0x217a2c6: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x217a2cb: lea    rdi,[rbx+0x18]
    0x217a2cf: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x217a2d4: lea    rdi,[rbx+0x1c]
    0x217a2d8: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x217a2dd: lea    rdi,[rbx+0x24]
    0x217a2e1: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x217a2e6: add    rbx,0x28
    0x217a2ea: mov    rdi,rbx
    0x217a2ed: pop    rbx
    0x217a2ee: jmp    1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    */
    throw "TODO: reconstruct 0x217a2b0";
}
// XP2 pending 0x217a410
GameCore::AI::CityReligionAnalysis::~CityReligionAnalysis() {
    /* XP2 assembly
    0x217a410: add    rdi,0x28
    0x217a414: jmp    1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x217a410";
}
// XP2 pending 0x217ae50
GameCore::AI::CityReligionAnalysis::CityReligionAnalysis(const GameCore::AI::CityReligionAnalysis &) {
    /* XP2 assembly
    0x217ae50: push   r14
    0x217ae52: push   rbx
    0x217ae53: push   rax
    0x217ae54: mov    r14,rsi
    0x217ae57: mov    rbx,rdi
    0x217ae5a: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x217ae5f: lea    rdi,[rbx+0x8]
    0x217ae63: lea    rsi,[r14+0x8]
    0x217ae67: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x217ae6c: lea    rdi,[rbx+0x10]
    0x217ae70: lea    rsi,[r14+0x10]
    0x217ae74: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x217ae79: lea    rdi,[rbx+0x18]
    0x217ae7d: lea    rsi,[r14+0x18]
    0x217ae81: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x217ae86: lea    rdi,[rbx+0x1c]
    0x217ae8a: lea    rsi,[r14+0x1c]
    0x217ae8e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x217ae93: mov    al,BYTE PTR [r14+0x20]
    0x217ae97: mov    BYTE PTR [rbx+0x20],al
    0x217ae9a: lea    rdi,[rbx+0x24]
    0x217ae9e: lea    rsi,[r14+0x24]
    0x217aea2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x217aea7: add    rbx,0x28
    0x217aeab: add    r14,0x28
    0x217aeaf: mov    rdi,rbx
    0x217aeb2: mov    rsi,r14
    0x217aeb5: add    rsp,0x8
    0x217aeb9: pop    rbx
    0x217aeba: pop    r14
    0x217aebc: jmp    1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    */
    throw "TODO: reconstruct 0x217ae50";
}
// XP2 pending 0x217af50
GameCore::AI::CityReligionAnalysis::CityReligionAnalysis(GameCore::AI::CityReligionAnalysis &&) {
    /* XP2 assembly
    0x217af50: push   r14
    0x217af52: push   rbx
    0x217af53: push   rax
    0x217af54: mov    r14,rsi
    0x217af57: mov    rbx,rdi
    0x217af5a: call   1edb740 <GameCore::Player::CityID::CityID(GameCore::Player::CityID&&)@plt>
    0x217af5f: lea    rdi,[rbx+0x8]
    0x217af63: lea    rsi,[r14+0x8]
    0x217af67: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x217af6c: lea    rdi,[rbx+0x10]
    0x217af70: lea    rsi,[r14+0x10]
    0x217af74: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x217af79: lea    rdi,[rbx+0x18]
    0x217af7d: lea    rsi,[r14+0x18]
    0x217af81: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x217af86: lea    rdi,[rbx+0x1c]
    0x217af8a: lea    rsi,[r14+0x1c]
    0x217af8e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x217af93: mov    al,BYTE PTR [r14+0x20]
    0x217af97: mov    BYTE PTR [rbx+0x20],al
    0x217af9a: lea    rdi,[rbx+0x24]
    0x217af9e: lea    rsi,[r14+0x24]
    0x217afa2: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x217afa7: add    rbx,0x28
    0x217afab: add    r14,0x28
    0x217afaf: mov    rdi,rbx
    0x217afb2: mov    rsi,r14
    0x217afb5: add    rsp,0x8
    0x217afb9: pop    rbx
    0x217afba: pop    r14
    0x217afbc: jmp    1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    */
    throw "TODO: reconstruct 0x217af50";
}
// XP2 pending 0x2172040
AutoVariableString GameCore::AI::CityReligionAnalysis::toString() const {
    /* XP2 assembly
    0x2172040: push   rbp
    0x2172041: push   r15
    0x2172043: push   r14
    0x2172045: push   r13
    0x2172047: push   r12
    0x2172049: push   rbx
    0x217204a: sub    rsp,0x28
    0x217204e: mov    rbx,rsi
    0x2172051: mov    r14,rdi
    0x2172054: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2172059: mov    esi,0x40
    0x217205e: mov    rdi,r14
    0x2172061: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2172066: mov    rdi,rbx
    0x2172069: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x217206e: mov    DWORD PTR [rsp+0xc],eax
    0x2172072: mov    rdi,rbx
    0x2172075: call   1f53740 <GameCore::Player::ComponentID::GetType() const@plt>
    0x217207a: mov    DWORD PTR [rsp+0x8],eax
    0x217207e: mov    rdi,rbx
    0x2172081: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x2172086: mov    r13d,eax
    0x2172089: mov    r12d,DWORD PTR [rbx+0x8]
    0x217208d: mov    eax,DWORD PTR [rbx+0xc]
    0x2172090: mov    QWORD PTR [rsp+0x20],rax
    0x2172095: mov    eax,DWORD PTR [rbx+0x10]
    0x2172098: mov    QWORD PTR [rsp+0x18],rax
    0x217209d: mov    eax,DWORD PTR [rbx+0x14]
    0x21720a0: mov    QWORD PTR [rsp+0x10],rax
    0x21720a5: lea    rdi,[rbx+0x18]
    0x21720a9: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21720ae: mov    r15d,eax
    0x21720b1: lea    rdi,[rbx+0x1c]
    0x21720b5: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21720ba: mov    ebp,eax
    0x21720bc: cmp    BYTE PTR [rbx+0x20],0x0
    0x21720c0: lea    rax,[rip+0xc8bbf1]        # 2dfdcb8 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x188>
    0x21720c7: lea    rbx,[rip+0xc8bb12]        # 2dfdbe0 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xb0>
    0x21720ce: cmove  rbx,rax
    0x21720d2: lea    rsi,[rip+0xcbb318]        # 2e2d3f1 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0xa1>
    0x21720d9: mov    eax,0x0
    0x21720de: mov    rdi,r14
    0x21720e1: mov    edx,DWORD PTR [rsp+0xc]
    0x21720e5: mov    ecx,DWORD PTR [rsp+0x8]
    0x21720e9: mov    r8d,r13d
    0x21720ec: mov    r9d,r12d
    0x21720ef: push   rbx
    0x21720f0: push   rbp
    0x21720f1: push   r15
    0x21720f3: push   QWORD PTR [rsp+0x28]
    0x21720f7: push   QWORD PTR [rsp+0x38]
    0x21720fb: push   QWORD PTR [rsp+0x48]
    0x21720ff: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2172104: add    rsp,0x30
    0x2172108: mov    rax,r14
    0x217210b: add    rsp,0x28
    0x217210f: pop    rbx
    0x2172110: pop    r12
    0x2172112: pop    r13
    0x2172114: pop    r14
    0x2172116: pop    r15
    0x2172118: pop    rbp
    0x2172119: ret
    0x217211a: mov    rbx,rax
    0x217211d: mov    rdi,r14
    0x2172120: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172125: mov    rdi,rbx
    0x2172128: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2172040";
}
#endif // XP2 scaffold
