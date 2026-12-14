#include "xp2/GameCore/AI/BeliefAnalysis.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x2171790
void BeliefAnalysis::Initialize(GameCore::BeliefTypes belief, const GameCore::Player::Instance * player) {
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
    xp2::unimplemented(0x2171790);
}

// XP2 pending 0x2171f70
xp2::Type<"AutoVariableString"> BeliefAnalysis::toString() const {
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
    xp2::unimplemented(0x2171f70);
}

// XP2 pending 0x2172130
BeliefAnalysis::BeliefAnalysis() {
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
    xp2::unimplemented(0x2172130);
}

// XP2 pending 0x2172170
BeliefAnalysis::BeliefAnalysis(GameCore::AI::BeliefAnalysis && rhs) {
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
    xp2::unimplemented(0x2172170);
}

// XP2 pending 0x2172270
void BeliefAnalysis::Execute(const uint32_t threadId) {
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
    xp2::unimplemented(0x2172270);
}

// XP2 pending 0x2179550
BeliefAnalysis::~BeliefAnalysis() {
    /* XP2 assembly
    0x2179550: add    rdi,0x18
    0x2179554: jmp    1e20e20 <Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x2179550);
}

// XP2 pending 0x2179f00
GameCore::BeliefTypes BeliefAnalysis::GetBelief() const {
    /* XP2 assembly
    0x2179f00: mov    eax,DWORD PTR [rdi+0x8]
    0x2179f03: ret
    */
    xp2::unimplemented(0x2179f00);
}

// XP2 pending 0x2179f10
bool BeliefAnalysis::IsTaken() const {
    /* XP2 assembly
    0x2179f10: mov    al,BYTE PTR [rdi+0x10]
    0x2179f13: ret
    */
    xp2::unimplemented(0x2179f10);
}

// XP2 pending 0x2179f20
GameCore::FixedPoint BeliefAnalysis::GetBonus() const {
    /* XP2 assembly
    0x2179f20: push   rbx
    0x2179f21: mov    rbx,rdi
    0x2179f24: add    rsi,0x14
    0x2179f28: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2179f2d: mov    rax,rbx
    0x2179f30: pop    rbx
    0x2179f31: ret
    */
    xp2::unimplemented(0x2179f20);
}

// XP2 pending 0x217a5b0
GameCore::BeliefClassTypes BeliefAnalysis::GetBeliefClass() const {
    /* XP2 assembly
    0x217a5b0: mov    eax,DWORD PTR [rdi+0xc]
    0x217a5b3: ret
    */
    xp2::unimplemented(0x217a5b0);
}

// XP2 pending 0x217a9e0
GameCore::AI::BeliefAnalysis & BeliefAnalysis::operator=(const GameCore::AI::BeliefAnalysis & rhs) {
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
    xp2::unimplemented(0x217a9e0);
}

} // namespace xp2::GameCore::AI
