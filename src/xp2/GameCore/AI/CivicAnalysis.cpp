#include "xp2/GameCore/AI/CivicAnalysis.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20282c0
void CivicAnalysis::Initialize(GameCore::CivicTypes civic, const GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x20282c0: push   rbp
    0x20282c1: push   r15
    0x20282c3: push   r14
    0x20282c5: push   r13
    0x20282c7: push   r12
    0x20282c9: push   rbx
    0x20282ca: push   rax
    0x20282cb: mov    rbx,rdi
    0x20282ce: mov    QWORD PTR [rbx],rdx
    0x20282d1: mov    ebp,esi
    0x20282d3: mov    DWORD PTR [rbx+0x8],ebp
    0x20282d6: lea    r12,[rbx+0x20]
    0x20282da: mov    rdi,r12
    0x20282dd: call   1ed9e50 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20282e2: lea    r14,[rbx+0x38]
    0x20282e6: mov    rdi,r14
    0x20282e9: call   1fb57e0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x20282ee: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x20282f3: mov    rdi,rax
    0x20282f6: mov    esi,ebp
    0x20282f8: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x20282fd: mov    rdi,rax
    0x2028300: call   1e45a60 <GameCore::Definition::Civic::IsRepeatable() const@plt>
    0x2028305: mov    BYTE PTR [rbx+0xf],al
    0x2028308: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x202830d: mov    rdi,rax
    0x2028310: mov    esi,ebp
    0x2028312: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2028317: mov    r15,rax
    0x202831a: mov    rdi,r15
    0x202831d: call   1f70f90 <GameCore::Definition::Civic::GetGovernmentCollection() const@plt>
    0x2028322: mov    rdi,rax
    0x2028325: call   1ea8340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::GetCount() const@plt>
    0x202832a: mov    esi,eax
    0x202832c: mov    rdi,r12
    0x202832f: call   1f77040 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2028334: mov    rdi,r15
    0x2028337: call   1f70f90 <GameCore::Definition::Civic::GetGovernmentCollection() const@plt>
    0x202833c: mov    rbx,rax
    0x202833f: mov    rdi,rbx
    0x2028342: call   1e01dc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::begin() const@plt>
    0x2028347: mov    rbp,rax
    0x202834a: mov    rdi,rbx
    0x202834d: call   1e4a5f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::end() const@plt>
    0x2028352: mov    rbx,rax
    0x2028355: cmp    rbp,rbx
    0x2028358: je     2028381
    0x202835a: lea    r13,[rsp+0x4]
    0x202835f: nop
    0x2028360: mov    rdi,QWORD PTR [rbp+0x0]
    0x2028364: call   1f527a0 <GameCore::Definition::Government::GetCollectionIndex() const@plt>
    0x2028369: mov    DWORD PTR [rsp+0x4],eax
    0x202836d: mov    rdi,r12
    0x2028370: mov    rsi,r13
    0x2028373: call   1ea2a00 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::GovernmentTypes const&)@plt>
    0x2028378: add    rbp,0x8
    0x202837c: cmp    rbx,rbp
    0x202837f: jne    2028360
    0x2028381: mov    rdi,r15
    0x2028384: call   1eaf970 <GameCore::Definition::Civic::GetPolicyCollection() const@plt>
    0x2028389: mov    rdi,rax
    0x202838c: call   1f52360 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::GetCount() const@plt>
    0x2028391: mov    esi,eax
    0x2028393: mov    rdi,r14
    0x2028396: call   1e56320 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x202839b: mov    rdi,r15
    0x202839e: call   1eaf970 <GameCore::Definition::Civic::GetPolicyCollection() const@plt>
    0x20283a3: mov    rbp,rax
    0x20283a6: mov    rdi,rbp
    0x20283a9: call   1f618b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::begin() const@plt>
    0x20283ae: mov    rbx,rax
    0x20283b1: mov    rdi,rbp
    0x20283b4: call   1edeb90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::end() const@plt>
    0x20283b9: mov    rbp,rax
    0x20283bc: cmp    rbx,rbp
    0x20283bf: je     20283ef
    0x20283c1: mov    r15,rsp
    0x20283c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20283d0: mov    rdi,QWORD PTR [rbx]
    0x20283d3: call   1ef2a50 <GameCore::Definition::Policy::GetCollectionIndex() const@plt>
    0x20283d8: mov    DWORD PTR [rsp],eax
    0x20283db: mov    rdi,r14
    0x20283de: mov    rsi,r15
    0x20283e1: call   1ead870 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::PolicyTypes const&)@plt>
    0x20283e6: add    rbx,0x8
    0x20283ea: cmp    rbp,rbx
    0x20283ed: jne    20283d0
    0x20283ef: add    rsp,0x8
    0x20283f3: pop    rbx
    0x20283f4: pop    r12
    0x20283f6: pop    r13
    0x20283f8: pop    r14
    0x20283fa: pop    r15
    0x20283fc: pop    rbp
    0x20283fd: ret
    */
    xp2::unimplemented(0x20282c0);
}

// XP2 pending 0x202a400
xp2::Type<"AutoVariableString"> CivicAnalysis::toString() const {
    /* XP2 assembly
    0x202a400: push   rbp
    0x202a401: push   r15
    0x202a403: push   r14
    0x202a405: push   r13
    0x202a407: push   r12
    0x202a409: push   rbx
    0x202a40a: sub    rsp,0x18
    0x202a40e: mov    rbx,rsi
    0x202a411: mov    r14,rdi
    0x202a414: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x202a419: mov    esi,0x80
    0x202a41e: mov    rdi,r14
    0x202a421: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x202a426: cmp    BYTE PTR [rbx+0xc],0x0
    0x202a42a: lea    rax,[rip+0xdd285d]        # 2dfcc8e <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x4be>
    0x202a431: lea    r15,[rip+0xf566a9]        # 2f80ae1 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x321>
    0x202a438: cmove  r15,rax
    0x202a43c: cmp    BYTE PTR [rbx+0xd],0x0
    0x202a440: lea    rax,[rip+0xdd74b3]        # 2e018fa <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xca>
    0x202a447: lea    r12,[rip+0xf5100f]        # 2f7b45d <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::ICity, GameCore::City::Instance>+0x1fd>
    0x202a44e: cmove  r12,rax
    0x202a452: cmp    BYTE PTR [rbx+0xe],0x0
    0x202a456: lea    rax,[rip+0xdd74a4]        # 2e01901 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0xd1>
    0x202a45d: lea    r13,[rip+0xe70c66]        # 2e9b0ca <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x599a>
    0x202a464: cmove  r13,rax
    0x202a468: mov    eax,DWORD PTR [rbx+0x8]
    0x202a46b: mov    DWORD PTR [rsp+0xc],eax
    0x202a46f: mov    ebp,DWORD PTR [rbx+0x18]
    0x202a472: lea    rdi,[rbx+0x10]
    0x202a476: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a47b: cvtss2sd xmm0,xmm0
    0x202a47f: movsd  QWORD PTR [rsp+0x10],xmm0
    0x202a485: add    rbx,0x14
    0x202a489: mov    rdi,rbx
    0x202a48c: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x202a491: cvtss2sd xmm1,xmm0
    0x202a495: mov    DWORD PTR [rsp],ebp
    0x202a498: lea    rsi,[rip+0xdd7422]        # 2e018c1 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::Manager, GameCore::AI::BehaviorTree::Manager, void, GameCore::AI::Control::ControlPriority>(GameCore::AI::BehaviorTree::Manager&, void (GameCore::AI::BehaviorTree::Manager::*)(GameCore::AI::Control::ControlPriority))::{lambda(GameCore::AI::Control::ControlPriority)#1}+0x91>
    0x202a49f: mov    al,0x2
    0x202a4a1: mov    rdi,r14
    0x202a4a4: mov    edx,DWORD PTR [rsp+0xc]
    0x202a4a8: mov    rcx,r15
    0x202a4ab: mov    r8,r12
    0x202a4ae: mov    r9,r13
    0x202a4b1: movsd  xmm0,QWORD PTR [rsp+0x10]
    0x202a4b7: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x202a4bc: mov    rax,r14
    0x202a4bf: add    rsp,0x18
    0x202a4c3: pop    rbx
    0x202a4c4: pop    r12
    0x202a4c6: pop    r13
    0x202a4c8: pop    r14
    0x202a4ca: pop    r15
    0x202a4cc: pop    rbp
    0x202a4cd: ret
    0x202a4ce: mov    rbx,rax
    0x202a4d1: mov    rdi,r14
    0x202a4d4: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x202a4d9: mov    rdi,rbx
    0x202a4dc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202a400);
}

// XP2 pending 0x202a7e0
CivicAnalysis::CivicAnalysis() {
    /* XP2 assembly
    0x202a7e0: push   r14
    0x202a7e2: push   rbx
    0x202a7e3: push   rax
    0x202a7e4: mov    rbx,rdi
    0x202a7e7: mov    QWORD PTR [rbx],0x0
    0x202a7ee: mov    eax,0xffffffff
    0x202a7f3: mov    QWORD PTR [rbx+0x8],rax
    0x202a7f7: lea    rdi,[rbx+0x10]
    0x202a7fb: xor    esi,esi
    0x202a7fd: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202a802: lea    rdi,[rbx+0x14]
    0x202a806: xor    esi,esi
    0x202a808: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202a80d: mov    QWORD PTR [rbx+0x18],0xffffffffffffffff
    0x202a815: lea    r14,[rbx+0x20]
    0x202a819: mov    rdi,r14
    0x202a81c: call   1ef8cd0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202a821: add    rbx,0x38
    0x202a825: mov    rdi,rbx
    0x202a828: call   1f3f8a0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202a82d: add    rsp,0x8
    0x202a831: pop    rbx
    0x202a832: pop    r14
    0x202a834: ret
    0x202a835: mov    rbx,rax
    0x202a838: mov    rdi,r14
    0x202a83b: call   1fb8c70 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202a840: mov    rdi,rbx
    0x202a843: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202a7e0);
}

// XP2 pending 0x202a850
CivicAnalysis::~CivicAnalysis() {
    /* XP2 assembly
    0x202a850: push   rbx
    0x202a851: mov    rbx,rdi
    0x202a854: lea    rdi,[rbx+0x38]
    0x202a858: call   1fb96b0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202a85d: add    rbx,0x20
    0x202a861: mov    rdi,rbx
    0x202a864: pop    rbx
    0x202a865: jmp    1fb8c70 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    xp2::unimplemented(0x202a850);
}

// XP2 pending 0x202a870
void CivicAnalysis::Execute(const uint32_t nThreadID) {
    /* XP2 assembly
    0x202a870: push   rbp
    0x202a871: push   r15
    0x202a873: push   r14
    0x202a875: push   r13
    0x202a877: push   r12
    0x202a879: push   rbx
    0x202a87a: sub    rsp,0x88
    0x202a881: mov    r12,rdi
    0x202a884: cmp    DWORD PTR [r12+0x8],0xffffffff
    0x202a88a: je     202ac7f
    0x202a890: cmp    QWORD PTR [r12],0x0
    0x202a895: je     202ac7f
    0x202a89b: mov    DWORD PTR [r12+0x18],0xffffffff
    0x202a8a4: mov    BYTE PTR [r12+0xd],0x0
    0x202a8aa: lea    r14,[r12+0x10]
    0x202a8af: xor    esi,esi
    0x202a8b1: mov    rdi,r14
    0x202a8b4: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202a8b9: mov    eax,DWORD PTR [r12+0x8]
    0x202a8be: mov    DWORD PTR [r12+0x1c],eax
    0x202a8c3: mov    rdi,QWORD PTR [r12]
    0x202a8c7: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202a8cc: mov    rbp,rax
    0x202a8cf: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x202a8d4: mov    QWORD PTR [rsp+0x40],rax
    0x202a8d9: mov    QWORD PTR [rsp+0x18],rbp
    0x202a8de: mov    rdi,rbp
    0x202a8e1: call   1ed33e0 <GameCore::Player::Culture::GetCivicQueue() const@plt>
    0x202a8e6: mov    rdi,rax
    0x202a8e9: call   1e9f7f0 <GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Front() const@plt>
    0x202a8ee: test   rax,rax
    0x202a8f1: je     202a8fb
    0x202a8f3: mov    eax,DWORD PTR [rax]
    0x202a8f5: mov    DWORD PTR [rsp+0x24],eax
    0x202a8f9: jmp    202a903
    0x202a8fb: mov    DWORD PTR [rsp+0x24],0xffffffff
    0x202a903: lea    r15,[r12+0x8]
    0x202a908: cmp    BYTE PTR [r12+0xf],0x0
    0x202a90e: je     202ac43
    0x202a914: cmp    BYTE PTR [r12+0xe],0x0
    0x202a91a: jne    202a933
    0x202a91c: mov    esi,DWORD PTR [r15]
    0x202a91f: mov    rdi,QWORD PTR [rsp+0x18]
    0x202a924: call   1fb8a50 <GameCore::Player::Culture::HasBoostBeenTriggered(GameCore::CivicTypes) const@plt>
    0x202a929: test   al,al
    0x202a92b: je     202a933
    0x202a92d: mov    BYTE PTR [r12+0xe],0x1
    0x202a933: lea    rdi,[rsp+0x48]
    0x202a938: call   1faea00 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202a93d: lea    rdi,[rsp+0x70]
    0x202a942: call   1faea00 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202a947: lea    rdi,[rsp+0x48]
    0x202a94c: mov    rsi,r15
    0x202a94f: call   1f697a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    0x202a954: xor    ebx,ebx
    0x202a956: lea    r13,[rsp+0x48]
    0x202a95b: xor    ebp,ebp
    0x202a95d: mov    QWORD PTR [rsp+0x10],r12
    0x202a962: mov    QWORD PTR [rsp+0x38],r14
    0x202a967: mov    QWORD PTR [rsp+0x60],r15
    0x202a96c: mov    rdi,r13
    0x202a96f: call   1f6dc60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202a974: test   eax,eax
    0x202a976: je     202ab22
    0x202a97c: mov    DWORD PTR [rsp+0x34],ebp
    0x202a980: mov    rdi,r13
    0x202a983: call   1e825b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202a988: mov    r15,rax
    0x202a98b: mov    rdi,r13
    0x202a98e: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202a993: mov    QWORD PTR [rsp+0x68],rax
    0x202a998: cmp    r15,rax
    0x202a99b: je     202aaeb
    0x202a9a1: mov    ebp,DWORD PTR [r15]
    0x202a9a4: mov    rdi,QWORD PTR [r12]
    0x202a9a8: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202a9ad: mov    rdi,rax
    0x202a9b0: mov    esi,ebp
    0x202a9b2: call   1e19110 <GameCore::Player::Culture::GetTurnsLeft(GameCore::CivicTypes) const@plt>
    0x202a9b7: mov    r13d,eax
    0x202a9ba: test   r13d,r13d
    0x202a9bd: jg     202a9d0
    0x202a9bf: xor    edx,edx
    0x202a9c1: mov    rdi,QWORD PTR [rsp+0x40]
    0x202a9c6: mov    esi,ebp
    0x202a9c8: call   1ed4bd0 <GameCore::Game::Culture::GetCivicCost(GameCore::CivicTypes, bool) const@plt>
    0x202a9cd: mov    r13d,eax
    0x202a9d0: mov    rdi,QWORD PTR [r12]
    0x202a9d4: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x202a9d9: mov    rdi,rax
    0x202a9dc: mov    esi,ebp
    0x202a9de: call   1e04830 <GameCore::Player::Culture::CanProgress(GameCore::CivicTypes) const@plt>
    0x202a9e3: mov    DWORD PTR [rsp+0xc],ebx
    0x202a9e7: test   al,al
    0x202a9e9: jne    202aad0
    0x202a9ef: mov    rdi,QWORD PTR [rsp+0x40]
    0x202a9f4: mov    esi,ebp
    0x202a9f6: call   1e60970 <GameCore::Game::Culture::GetCivicPrerequisites(GameCore::CivicTypes) const@plt>
    0x202a9fb: mov    rbx,rax
    0x202a9fe: mov    rdi,rbx
    0x202aa01: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x202aa06: mov    esi,eax
    0x202aa08: lea    rdi,[rsp+0x70]
    0x202aa0d: call   1f8b120 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x202aa12: mov    rdi,rbx
    0x202aa15: call   1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    0x202aa1a: mov    rbp,rax
    0x202aa1d: mov    rdi,rbx
    0x202aa20: call   1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    0x202aa25: mov    r12,rax
    0x202aa28: cmp    rbp,r12
    0x202aa2b: lea    rbx,[rsp+0x70]
    0x202aa30: je     202aad0
    0x202aa36: cs nop WORD PTR [rax+rax*1+0x0]
    0x202aa40: mov    esi,DWORD PTR [rbp+0x0]
    0x202aa43: mov    DWORD PTR [rsp+0x8],esi
    0x202aa47: mov    rdi,QWORD PTR [rsp+0x18]
    0x202aa4c: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x202aa51: test   al,al
    0x202aa53: jne    202aac0
    0x202aa55: mov    rdi,rbx
    0x202aa58: call   1e825b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202aa5d: mov    r14,rax
    0x202aa60: mov    rdi,rbx
    0x202aa63: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202aa68: cmp    r14,rax
    0x202aa6b: je     202aa8e
    0x202aa6d: mov    ecx,DWORD PTR [rsp+0x8]
    0x202aa71: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202aa80: cmp    DWORD PTR [r14],ecx
    0x202aa83: je     202aa8e
    0x202aa85: add    r14,0x4
    0x202aa89: cmp    rax,r14
    0x202aa8c: jne    202aa80
    0x202aa8e: mov    rdi,rbx
    0x202aa91: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202aa96: cmp    r14,rax
    0x202aa99: jne    202aac0
    0x202aa9b: mov    rdi,rbx
    0x202aa9e: lea    rsi,[rsp+0x8]
    0x202aaa3: call   1f697a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    0x202aaa8: mov    eax,DWORD PTR [rsp+0x8]
    0x202aaac: cmp    eax,DWORD PTR [rsp+0x24]
    0x202aab0: je     202aac0
    0x202aab2: mov    rcx,QWORD PTR [rsp+0x10]
    0x202aab7: mov    DWORD PTR [rcx+0x1c],eax
    0x202aaba: nop    WORD PTR [rax+rax*1+0x0]
    0x202aac0: add    rbp,0x4
    0x202aac4: cmp    rbp,r12
    0x202aac7: jne    202aa40
    0x202aacd: nop    DWORD PTR [rax]
    0x202aad0: mov    ebx,DWORD PTR [rsp+0xc]
    0x202aad4: add    ebx,r13d
    0x202aad7: add    r15,0x4
    0x202aadb: cmp    r15,QWORD PTR [rsp+0x68]
    0x202aae0: mov    r12,QWORD PTR [rsp+0x10]
    0x202aae5: jne    202a9a1
    0x202aaeb: lea    r13,[rsp+0x48]
    0x202aaf0: mov    rdi,r13
    0x202aaf3: lea    r14,[rsp+0x70]
    0x202aaf8: mov    rsi,r14
    0x202aafb: call   1f4a5b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x202ab00: mov    ebp,DWORD PTR [rsp+0x34]
    0x202ab04: add    ebp,0x1
    0x202ab07: mov    rdi,r14
    0x202ab0a: call   1f54720 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202ab0f: cmp    ebp,0x3
    0x202ab12: mov    r14,QWORD PTR [rsp+0x38]
    0x202ab17: mov    r15,QWORD PTR [rsp+0x60]
    0x202ab1c: jb     202a96c
    0x202ab22: lea    rdi,[rsp+0x48]
    0x202ab27: call   1f6dc60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202ab2c: test   eax,eax
    0x202ab2e: jne    202ac2d
    0x202ab34: xor    eax,eax
    0x202ab36: test   ebx,ebx
    0x202ab38: cmovns eax,ebx
    0x202ab3b: mov    DWORD PTR [r12+0x18],eax
    0x202ab40: mov    rbx,r12
    0x202ab43: mov    rdi,QWORD PTR [r12]
    0x202ab47: call   1f5d820 <GameCore::Player::Instance::GetGrandStrategicAI() const@plt>
    0x202ab4c: lea    rdi,[rsp+0x8]
    0x202ab51: mov    rsi,rax
    0x202ab54: call   1f8b0a0 <GameCore::AI::GrandStrategic::GetPlayerDiscount() const@plt>
    0x202ab59: mov    eax,DWORD PTR [r15]
    0x202ab5c: mov    DWORD PTR [rsp+0x18],eax
    0x202ab60: lea    rdi,[rsp+0x28]
    0x202ab65: lea    rsi,[rsp+0x8]
    0x202ab6a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x202ab6f: mov    eax,DWORD PTR [rbx+0x18]
    0x202ab72: mov    DWORD PTR [rsp+0xc],eax
    0x202ab76: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x202ab7b: mov    rdi,rax
    0x202ab7e: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x202ab83: mov    esi,0x1
    0x202ab88: mov    rdi,rax
    0x202ab8b: call   1fa8750 <GameCore::AI::GlobalAi::GetHorizon(GameCore::AI::ValueHorizon) const@plt>
    0x202ab90: mov    r12d,eax
    0x202ab93: mov    r15,QWORD PTR [rbx]
    0x202ab96: mov    rdi,r15
    0x202ab99: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202ab9e: mov    rdi,rax
    0x202aba1: call   1e2b2c0 <GameCore::AI::CultureAi::GetPolicyAnalyzers() const@plt>
    0x202aba6: mov    r13,rax
    0x202aba9: mov    rdi,QWORD PTR [rbx]
    0x202abac: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202abb1: mov    rdi,rax
    0x202abb4: call   1e8ea10 <GameCore::AI::CultureAi::GetGovernmentAnalyzers() const@plt>
    0x202abb9: mov    r14,rax
    0x202abbc: mov    rdi,QWORD PTR [rbx]
    0x202abbf: call   1f6e770 <GameCore::Player::Instance::GetCultureAI() const@plt>
    0x202abc4: mov    rdi,rax
    0x202abc7: call   1f01cd0 <GameCore::AI::CultureAi::GetCivicAnalyzers() const@plt>
    0x202abcc: movsxd rsi,DWORD PTR [rbx+0x8]
    0x202abd0: mov    rdi,rax
    0x202abd3: call   1f40ef0 <Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202abd8: mov    rcx,QWORD PTR [rsp+0x10]
    0x202abdd: lea    rbx,[rcx+0x20]
    0x202abe1: mov    rcx,QWORD PTR [rsp+0x10]
    0x202abe6: lea    rbp,[rcx+0x38]
    0x202abea: sub    rsp,0x8
    0x202abee: lea    rdi,[rsp+0x38]
    0x202abf3: lea    rdx,[rsp+0x30]
    0x202abf8: mov    esi,DWORD PTR [rsp+0x20]
    0x202abfc: mov    ecx,DWORD PTR [rsp+0x14]
    0x202ac00: mov    r8d,r12d
    0x202ac03: mov    r9,r15
    0x202ac06: push   rax
    0x202ac07: push   r14
    0x202ac09: push   r13
    0x202ac0b: push   rbx
    0x202ac0c: mov    r12,QWORD PTR [rsp+0x38]
    0x202ac11: push   rbp
    0x202ac12: call   1eab3b0 <GameCore::AI::ValueManager::Value(GameCore::CivicTypes, FixedPointT<8u>, int, int, GameCore::Player::Instance const&, Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> >, Types::LinearAlloc::Default<1u, 0u> > const&, Types::Vector<GameCore::AI::ModifierAnalyzer, Types::LinearAlloc::Default<1u, 0u> > const*)@plt>
    0x202ac17: add    rsp,0x30
    0x202ac1b: lea    rsi,[rsp+0x30]
    0x202ac20: mov    r14,QWORD PTR [rsp+0x38]
    0x202ac25: mov    rdi,r14
    0x202ac28: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202ac2d: lea    rdi,[rsp+0x70]
    0x202ac32: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ac37: lea    rdi,[rsp+0x48]
    0x202ac3c: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202ac41: jmp    202ac70
    0x202ac43: cmp    BYTE PTR [r12+0xc],0x0
    0x202ac49: jne    202ac60
    0x202ac4b: mov    esi,DWORD PTR [r15]
    0x202ac4e: mov    rdi,QWORD PTR [rsp+0x18]
    0x202ac53: call   1fb9018 <GameCore::Player::Culture::HasCivic(GameCore::CivicTypes) const@plt>
    0x202ac58: test   al,al
    0x202ac5a: je     202a914
    0x202ac60: mov    BYTE PTR [r12+0xc],0x1
    0x202ac66: xor    esi,esi
    0x202ac68: mov    rdi,r14
    0x202ac6b: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202ac70: add    r12,0x14
    0x202ac74: mov    rdi,r12
    0x202ac77: mov    rsi,r14
    0x202ac7a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x202ac7f: add    rsp,0x88
    0x202ac86: pop    rbx
    0x202ac87: pop    r12
    0x202ac89: pop    r13
    0x202ac8b: pop    r14
    0x202ac8d: pop    r15
    0x202ac8f: pop    rbp
    0x202ac90: ret
    0x202ac91: jmp    202aca2
    0x202ac93: jmp    202aca2
    0x202ac95: jmp    202aca2
    0x202ac97: mov    rbx,rax
    0x202ac9a: jmp    202acaf
    0x202ac9c: jmp    202aca2
    0x202ac9e: jmp    202aca2
    0x202aca0: jmp    202aca2
    0x202aca2: mov    rbx,rax
    0x202aca5: lea    rdi,[rsp+0x70]
    0x202acaa: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202acaf: lea    rdi,[rsp+0x48]
    0x202acb4: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202acb9: mov    rdi,rbx
    0x202acbc: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202a870);
}

// XP2 pending 0x202acd0
void CivicAnalysis::CalculateFullValue(const xp2::Type<"Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1, 0> >"> & civicAnalysis, bool isFavored) {
    /* XP2 assembly
    0x202acd0: push   rbp
    0x202acd1: push   r15
    0x202acd3: push   r14
    0x202acd5: push   r13
    0x202acd7: push   r12
    0x202acd9: push   rbx
    0x202acda: sub    rsp,0x68
    0x202acde: mov    ebp,edx
    0x202ace0: mov    QWORD PTR [rsp+0x20],rsi
    0x202ace5: mov    rbx,rdi
    0x202ace8: cmp    DWORD PTR [rbx+0x18],0x0
    0x202acec: js     202aef3
    0x202acf2: lea    rdi,[rbx+0x14]
    0x202acf6: xor    esi,esi
    0x202acf8: mov    QWORD PTR [rsp+0x18],rdi
    0x202acfd: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x202ad02: lea    rdi,[rsp+0x38]
    0x202ad07: call   1faea00 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202ad0c: lea    rdi,[rsp+0x50]
    0x202ad11: call   1faea00 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x202ad16: add    rbx,0x8
    0x202ad1a: lea    rdi,[rsp+0x38]
    0x202ad1f: mov    rsi,rbx
    0x202ad22: call   1f697a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    0x202ad27: mov    DWORD PTR [rsp+0x10],ebp
    0x202ad2b: call   1f532a0 <GameCore::Game::Culture::Get()@plt>
    0x202ad30: mov    QWORD PTR [rsp+0x28],rax
    0x202ad35: xor    ebp,ebp
    0x202ad37: lea    rbx,[rsp+0x38]
    0x202ad3c: lea    r15,[rsp+0x50]
    0x202ad41: mov    rdi,rbx
    0x202ad44: call   1f6dc60 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202ad49: test   eax,eax
    0x202ad4b: je     202aeb7
    0x202ad51: mov    DWORD PTR [rsp+0x14],ebp
    0x202ad55: mov    rdi,rbx
    0x202ad58: call   1e825b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202ad5d: mov    r12,rax
    0x202ad60: mov    rdi,rbx
    0x202ad63: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202ad68: mov    QWORD PTR [rsp+0x30],rax
    0x202ad6d: cmp    r12,rax
    0x202ad70: lea    rbx,[rsp+0x8]
    0x202ad75: je     202ae8f
    0x202ad7b: nop    DWORD PTR [rax+rax*1+0x0]
    0x202ad80: movsxd rbp,DWORD PTR [r12]
    0x202ad84: cmp    rbp,0xffffffffffffffff
    0x202ad88: je     202ae80
    0x202ad8e: mov    rdi,QWORD PTR [rsp+0x20]
    0x202ad93: call   1fb4770 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x202ad98: cmp    ebp,eax
    0x202ad9a: jge    202ae80
    0x202ada0: mov    rdi,QWORD PTR [rsp+0x20]
    0x202ada5: mov    rsi,rbp
    0x202ada8: call   1eaeab0 <Types::Vector<GameCore::AI::CivicAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x202adad: mov    r14,rbx
    0x202adb0: mov    rbx,rax
    0x202adb3: xor    esi,esi
    0x202adb5: mov    rdi,r14
    0x202adb8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x202adbd: add    rbx,0x10
    0x202adc1: mov    rdi,rbx
    0x202adc4: mov    rsi,r14
    0x202adc7: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x202adcc: test   al,al
    0x202adce: cmovne rbx,r14
    0x202add2: mov    rdi,QWORD PTR [rsp+0x18]
    0x202add7: mov    rsi,rbx
    0x202adda: call   1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    0x202addf: mov    rdi,QWORD PTR [rsp+0x28]
    0x202ade4: mov    esi,ebp
    0x202ade6: call   1e60970 <GameCore::Game::Culture::GetCivicPrerequisites(GameCore::CivicTypes) const@plt>
    0x202adeb: mov    rbp,rax
    0x202adee: mov    rdi,rbp
    0x202adf1: call   1ed7cd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::size() const@plt>
    0x202adf6: mov    esi,eax
    0x202adf8: mov    rdi,r15
    0x202adfb: call   1f8b120 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x202ae00: mov    rdi,rbp
    0x202ae03: call   1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    0x202ae08: mov    r13,rax
    0x202ae0b: mov    rdi,rbp
    0x202ae0e: call   1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    0x202ae13: mov    rbp,rax
    0x202ae16: cmp    r13,rbp
    0x202ae19: lea    rbx,[rsp+0x8]
    0x202ae1e: je     202ae80
    0x202ae20: mov    eax,DWORD PTR [r13+0x0]
    0x202ae24: mov    DWORD PTR [rsp+0x8],eax
    0x202ae28: mov    rdi,r15
    0x202ae2b: call   1e825b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x202ae30: mov    r14,rax
    0x202ae33: mov    rdi,r15
    0x202ae36: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202ae3b: cmp    r14,rax
    0x202ae3e: je     202ae5e
    0x202ae40: mov    ecx,DWORD PTR [rsp+0x8]
    0x202ae44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x202ae50: cmp    DWORD PTR [r14],ecx
    0x202ae53: je     202ae5e
    0x202ae55: add    r14,0x4
    0x202ae59: cmp    rax,r14
    0x202ae5c: jne    202ae50
    0x202ae5e: mov    rdi,r15
    0x202ae61: call   1f8b170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x202ae66: cmp    r14,rax
    0x202ae69: jne    202ae76
    0x202ae6b: mov    rdi,r15
    0x202ae6e: mov    rsi,rbx
    0x202ae71: call   1f697a0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::CivicTypes const&)@plt>
    0x202ae76: add    r13,0x4
    0x202ae7a: cmp    r13,rbp
    0x202ae7d: jne    202ae20
    0x202ae7f: nop
    0x202ae80: add    r12,0x4
    0x202ae84: cmp    r12,QWORD PTR [rsp+0x30]
    0x202ae89: jne    202ad80
    0x202ae8f: lea    rbx,[rsp+0x38]
    0x202ae94: mov    rdi,rbx
    0x202ae97: mov    rsi,r15
    0x202ae9a: call   1f4a5b0 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x202ae9f: mov    ebp,DWORD PTR [rsp+0x14]
    0x202aea3: add    ebp,0x1
    0x202aea6: mov    rdi,r15
    0x202aea9: call   1f54720 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x202aeae: cmp    ebp,0x3
    0x202aeb1: jb     202ad41
    0x202aeb7: cmp    BYTE PTR [rsp+0x10],0x0
    0x202aebc: je     202aedf
    0x202aebe: lea    rdi,[rsp+0x8]
    0x202aec3: movss  xmm0,DWORD PTR [rip+0xdd147d]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x202aecb: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x202aed0: lea    rsi,[rsp+0x8]
    0x202aed5: mov    rdi,QWORD PTR [rsp+0x18]
    0x202aeda: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x202aedf: lea    rdi,[rsp+0x50]
    0x202aee4: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202aee9: lea    rdi,[rsp+0x38]
    0x202aeee: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202aef3: add    rsp,0x68
    0x202aef7: pop    rbx
    0x202aef8: pop    r12
    0x202aefa: pop    r13
    0x202aefc: pop    r14
    0x202aefe: pop    r15
    0x202af00: pop    rbp
    0x202af01: ret
    0x202af02: jmp    202af13
    0x202af04: jmp    202af13
    0x202af06: jmp    202af13
    0x202af08: mov    rbx,rax
    0x202af0b: jmp    202af20
    0x202af0d: jmp    202af13
    0x202af0f: jmp    202af13
    0x202af11: jmp    202af13
    0x202af13: mov    rbx,rax
    0x202af16: lea    rdi,[rsp+0x50]
    0x202af1b: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202af20: lea    rdi,[rsp+0x38]
    0x202af25: call   1ee8170 <Types::Vector<GameCore::CivicTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x202af2a: mov    rdi,rbx
    0x202af2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x202acd0);
}

// XP2 pending 0x2037920
bool CivicAnalysis::IsOwned() const {
    /* XP2 assembly
    0x2037920: mov    al,BYTE PTR [rdi+0xc]
    0x2037923: ret
    */
    xp2::unimplemented(0x2037920);
}

// XP2 pending 0x2037930
int CivicAnalysis::TurnsNeeded() const {
    /* XP2 assembly
    0x2037930: mov    eax,DWORD PTR [rdi+0x18]
    0x2037933: ret
    */
    xp2::unimplemented(0x2037930);
}

// XP2 pending 0x2037950
GameCore::CivicTypes CivicAnalysis::NextCivicNeeded() const {
    /* XP2 assembly
    0x2037950: mov    eax,DWORD PTR [rdi+0x1c]
    0x2037953: ret
    */
    xp2::unimplemented(0x2037950);
}

// XP2 pending 0x2037960
GameCore::CivicTypes CivicAnalysis::GoalCivic() const {
    /* XP2 assembly
    0x2037960: mov    eax,DWORD PTR [rdi+0x8]
    0x2037963: ret
    */
    xp2::unimplemented(0x2037960);
}

// XP2 pending 0x2037970
GameCore::FixedPoint CivicAnalysis::Value() const {
    /* XP2 assembly
    0x2037970: push   rbx
    0x2037971: mov    rbx,rdi
    0x2037974: add    rsi,0x14
    0x2037978: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x203797d: mov    rax,rbx
    0x2037980: pop    rbx
    0x2037981: ret
    */
    xp2::unimplemented(0x2037970);
}

// XP2 pending 0x20379b0
void CivicAnalysis::Increase(GameCore::FixedPoint value) {
    /* XP2 assembly
    0x20379b0: add    rdi,0x14
    0x20379b4: jmp    1e95d70 <FixedPointT<8u>::operator+=(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x20379b0);
}

// XP2 pending 0x203b700
bool CivicAnalysis::HasBoost() const {
    /* XP2 assembly
    0x203b700: mov    al,BYTE PTR [rdi+0xe]
    0x203b703: ret
    */
    xp2::unimplemented(0x203b700);
}

// XP2 pending 0x203c850
GameCore::AI::CivicAnalysis & CivicAnalysis::operator=(const GameCore::AI::CivicAnalysis &) {
    /* XP2 assembly
    0x203c850: push   r14
    0x203c852: push   rbx
    0x203c853: push   rax
    0x203c854: mov    rbx,rsi
    0x203c857: mov    r14,rdi
    0x203c85a: movups xmm0,XMMWORD PTR [rbx]
    0x203c85d: movups XMMWORD PTR [r14],xmm0
    0x203c861: lea    rdi,[r14+0x10]
    0x203c865: lea    rsi,[rbx+0x10]
    0x203c869: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203c86e: lea    rdi,[r14+0x14]
    0x203c872: lea    rsi,[rbx+0x14]
    0x203c876: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x203c87b: mov    rax,QWORD PTR [rbx+0x18]
    0x203c87f: mov    QWORD PTR [r14+0x18],rax
    0x203c883: lea    rdi,[r14+0x20]
    0x203c887: lea    rsi,[rbx+0x20]
    0x203c88b: call   1e873a0 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203c890: lea    rdi,[r14+0x38]
    0x203c894: add    rbx,0x38
    0x203c898: mov    rsi,rbx
    0x203c89b: call   1e1f040 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x203c8a0: mov    rax,r14
    0x203c8a3: add    rsp,0x8
    0x203c8a7: pop    rbx
    0x203c8a8: pop    r14
    0x203c8aa: ret
    */
    xp2::unimplemented(0x203c850);
}

// XP2 pending 0x2047c60
CivicAnalysis::CivicAnalysis(const GameCore::AI::CivicAnalysis &) {
    /* XP2 assembly
    0x2047c60: push   r15
    0x2047c62: push   r14
    0x2047c64: push   rbx
    0x2047c65: mov    r15,rsi
    0x2047c68: mov    rbx,rdi
    0x2047c6b: movups xmm0,XMMWORD PTR [r15]
    0x2047c6f: movups XMMWORD PTR [rbx],xmm0
    0x2047c72: lea    rdi,[rbx+0x10]
    0x2047c76: lea    rsi,[r15+0x10]
    0x2047c7a: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2047c7f: lea    rdi,[rbx+0x14]
    0x2047c83: lea    rsi,[r15+0x14]
    0x2047c87: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2047c8c: mov    rax,QWORD PTR [r15+0x18]
    0x2047c90: mov    QWORD PTR [rbx+0x18],rax
    0x2047c94: lea    r14,[rbx+0x20]
    0x2047c98: lea    rsi,[r15+0x20]
    0x2047c9c: mov    rdi,r14
    0x2047c9f: call   1f27660 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2047ca4: add    rbx,0x38
    0x2047ca8: add    r15,0x38
    0x2047cac: mov    rdi,rbx
    0x2047caf: mov    rsi,r15
    0x2047cb2: call   1f31bb0 <Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<GameCore::PolicyTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2047cb7: pop    rbx
    0x2047cb8: pop    r14
    0x2047cba: pop    r15
    0x2047cbc: ret
    0x2047cbd: mov    rbx,rax
    0x2047cc0: mov    rdi,r14
    0x2047cc3: call   1fb8c70 <Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2047cc8: mov    rdi,rbx
    0x2047ccb: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2047c60);
}

// XP2 pending 0x2053150
GameCore::FixedPoint CivicAnalysis::SoloValue() const {
    /* XP2 assembly
    0x2053150: push   rbx
    0x2053151: mov    rbx,rdi
    0x2053154: add    rsi,0x10
    0x2053158: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x205315d: mov    rax,rbx
    0x2053160: pop    rbx
    0x2053161: ret
    */
    xp2::unimplemented(0x2053150);
}

} // namespace xp2::GameCore::AI
