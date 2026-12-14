#include "xp2/GameCore/AI/ProposePeaceEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x20877b0
GameCore::FixedPoint ProposePeaceEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x20877b0: push   r15
    0x20877b2: push   r14
    0x20877b4: push   rbx
    0x20877b5: sub    rsp,0x10
    0x20877b9: mov    rbx,rdi
    0x20877bc: lea    r14,[rsp+0x8]
    0x20877c1: mov    rdi,r14
    0x20877c4: call   1f244d0 <GameCore::AI::PeaceDealValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x20877c9: mov    r15,rsp
    0x20877cc: mov    esi,0xffffffff
    0x20877d1: mov    rdi,r15
    0x20877d4: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20877d9: mov    rdi,rbx
    0x20877dc: mov    rsi,r14
    0x20877df: mov    rdx,r15
    0x20877e2: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x20877e7: mov    rax,rbx
    0x20877ea: add    rsp,0x10
    0x20877ee: pop    rbx
    0x20877ef: pop    r14
    0x20877f1: pop    r15
    0x20877f3: ret
    */
    xp2::unimplemented(0x20877b0);
}

// XP2 pending 0x2087800
GameCore::FixedPoint ProposePeaceEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x2087800: push   rbx
    0x2087801: mov    rbx,rdi
    0x2087804: call   1f244d0 <GameCore::AI::PeaceDealValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x2087809: mov    rax,rbx
    0x208780c: pop    rbx
    0x208780d: ret
    */
    xp2::unimplemented(0x2087800);
}

// XP2 pending 0x2087810
bool ProposePeaceEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x2087810: push   rbp
    0x2087811: push   r15
    0x2087813: push   r14
    0x2087815: push   r13
    0x2087817: push   r12
    0x2087819: push   rbx
    0x208781a: push   rax
    0x208781b: mov    r15,rsi
    0x208781e: mov    r14,rdi
    0x2087821: mov    rdi,r15
    0x2087824: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2087829: test   al,al
    0x208782b: je     208794b
    0x2087831: mov    rdi,r14
    0x2087834: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2087839: mov    rbx,rax
    0x208783c: mov    rdi,r15
    0x208783f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087844: mov    rdi,rbx
    0x2087847: mov    esi,eax
    0x2087849: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x208784e: mov    ebx,eax
    0x2087850: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2087855: mov    rdi,rax
    0x2087858: call   1f56200 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_PEACE_OFFERS() const@plt>
    0x208785d: mov    ebp,eax
    0x208785f: add    ebp,ebx
    0x2087861: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2087866: mov    rdi,rax
    0x2087869: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208786e: cmp    ebp,eax
    0x2087870: jg     2087990
    0x2087876: mov    rdi,r14
    0x2087879: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208787e: mov    rbx,rax
    0x2087881: mov    rdi,r15
    0x2087884: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087889: mov    edx,0x8bbf84cc
    0x208788e: mov    ecx,0x209afa81
    0x2087893: mov    rdi,rbx
    0x2087896: mov    esi,eax
    0x2087898: call   1f5b0c0 <GameCore::AI::Diplomatic::IsItemExcluded(GameCore::PlayerTypes, unsigned int, unsigned int) const@plt>
    0x208789d: test   al,al
    0x208789f: jne    2087990
    0x20878a5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x20878aa: mov    rdi,rax
    0x20878ad: call   1f67580 <GameCore::Player::Manager::GetAliveMajorIDs() const@plt>
    0x20878b2: mov    rbp,rax
    0x20878b5: mov    rdi,rbp
    0x20878b8: call   1e93750 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x20878bd: mov    rbx,rax
    0x20878c0: mov    rdi,rbp
    0x20878c3: call   1e53530 <eastl::vector<GameCore::PlayerTypes, eastl::fixed_vector_allocator<4ul, 65ul, 4ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x20878c8: mov    r12,rax
    0x20878cb: cmp    rbx,r12
    0x20878ce: je     20879a1
    0x20878d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x20878e0: mov    ebp,DWORD PTR [rbx]
    0x20878e2: mov    rdi,r14
    0x20878e5: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20878ea: cmp    ebp,eax
    0x20878ec: je     2087940
    0x20878ee: mov    rdi,r15
    0x20878f1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20878f6: cmp    ebp,eax
    0x20878f8: je     2087940
    0x20878fa: mov    rdi,r14
    0x20878fd: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087902: mov    edi,eax
    0x2087904: mov    esi,ebp
    0x2087906: call   1f43da0 <GameCore::Diplomacy::Deal::Manager::HasPendingDeal(GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x208790b: test   al,al
    0x208790d: je     2087940
    0x208790f: mov    rdi,r15
    0x2087912: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2087917: mov    r13d,eax
    0x208791a: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208791f: mov    rdi,rax
    0x2087922: mov    esi,ebp
    0x2087924: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2087929: mov    rdi,rax
    0x208792c: call   1eb03c0 <GameCore::Player::Instance::GetTeam() const@plt>
    0x2087931: cmp    r13d,eax
    0x2087934: je     2087990
    0x2087936: cs nop WORD PTR [rax+rax*1+0x0]
    0x2087940: add    rbx,0x4
    0x2087944: cmp    r12,rbx
    0x2087947: jne    20878e0
    0x2087949: jmp    20879a1
    0x208794b: mov    rdi,r15
    0x208794e: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2087953: test   al,al
    0x2087955: jne    20879a1
    0x2087957: mov    rdi,r15
    0x208795a: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x208795f: test   al,al
    0x2087961: jne    20879a1
    0x2087963: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x2087968: mov    rbx,rax
    0x208796b: mov    rdi,r14
    0x208796e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087973: mov    ebp,eax
    0x2087975: mov    rdi,r15
    0x2087978: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208797d: mov    rdi,rbx
    0x2087980: mov    esi,ebp
    0x2087982: mov    edx,eax
    0x2087984: call   1e251a0 <GameCore::Game::DiplomaticRelations::GetWarType(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2087989: cmp    eax,0x5064ce64
    0x208798e: jne    20879a1
    0x2087990: xor    eax,eax
    0x2087992: add    rsp,0x8
    0x2087996: pop    rbx
    0x2087997: pop    r12
    0x2087999: pop    r13
    0x208799b: pop    r14
    0x208799d: pop    r15
    0x208799f: pop    rbp
    0x20879a0: ret
    0x20879a1: mov    rdi,r14
    0x20879a4: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x20879a9: mov    rbx,rax
    0x20879ac: mov    rdi,r15
    0x20879af: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20879b4: xor    edx,edx
    0x20879b6: xor    ecx,ecx
    0x20879b8: mov    rdi,rbx
    0x20879bb: mov    esi,eax
    0x20879bd: add    rsp,0x8
    0x20879c1: pop    rbx
    0x20879c2: pop    r12
    0x20879c4: pop    r13
    0x20879c6: pop    r14
    0x20879c8: pop    r15
    0x20879ca: pop    rbp
    0x20879cb: jmp    1fab360 <GameCore::Player::Diplomacy::CanMakePeaceWith(GameCore::PlayerTypes, bool, Data::TypedVariantMap*) const@plt>
    */
    xp2::unimplemented(0x2087810);
}

// XP2 pending 0x20879d0
void ProposePeaceEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x20879d0: push   rbp
    0x20879d1: push   r15
    0x20879d3: push   r14
    0x20879d5: push   r13
    0x20879d7: push   r12
    0x20879d9: push   rbx
    0x20879da: sub    rsp,0x78
    0x20879de: mov    r13,rsi
    0x20879e1: mov    r14,rdi
    0x20879e4: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x20879e9: mov    rbx,rax
    0x20879ec: mov    rdi,r13
    0x20879ef: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x20879f4: mov    rdi,rbx
    0x20879f7: mov    esi,eax
    0x20879f9: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x20879fe: mov    rdi,rax
    0x2087a01: call   1fb9160 <GameCore::Configuration::Player::Instance::GetCivilizationLevelTypeID() const@plt>
    0x2087a06: mov    ebp,eax
    0x2087a08: mov    rdi,r14
    0x2087a0b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087a10: mov    ebx,eax
    0x2087a12: mov    rdi,r13
    0x2087a15: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087a1a: cmp    ebp,0xc2577075
    0x2087a20: jne    2087a3f
    0x2087a22: mov    edx,0xffffffff
    0x2087a27: xor    ecx,ecx
    0x2087a29: mov    edi,ebx
    0x2087a2b: mov    esi,eax
    0x2087a2d: call   1e5d950 <GameCore::Diplomacy::Action::SetWarState::Create(GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::WarTypes, bool)@plt>
    0x2087a32: mov    rdi,rax
    0x2087a35: call   1f3a160 <GameCore::Diplomacy::Manager::SendAction(GameCore::Diplomacy::Action::Instance*)@plt>
    0x2087a3a: jmp    2087cf3
    0x2087a3f: xor    edi,edi
    0x2087a41: mov    esi,ebx
    0x2087a43: mov    edx,eax
    0x2087a45: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x2087a4a: mov    r15,rax
    0x2087a4d: test   r15,r15
    0x2087a50: je     2087cf3
    0x2087a56: mov    rdi,r15
    0x2087a59: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x2087a5e: lea    rdi,[rsp+0x58]
    0x2087a63: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x2087a68: mov    rdi,r14
    0x2087a6b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087a70: mov    ebx,eax
    0x2087a72: mov    rdi,r13
    0x2087a75: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087a7a: lea    r8,[rsp+0x58]
    0x2087a7f: mov    ecx,0x8bbf84cc
    0x2087a84: mov    rdi,r15
    0x2087a87: mov    esi,ebx
    0x2087a89: mov    edx,eax
    0x2087a8b: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x2087a90: lea    rbx,[rsp+0x58]
    0x2087a95: mov    rdi,rbx
    0x2087a98: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x2087a9d: mov    rbp,rax
    0x2087aa0: mov    rdi,rbx
    0x2087aa3: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x2087aa8: mov    rbx,rax
    0x2087aab: cmp    rbp,rbx
    0x2087aae: je     2087aef
    0x2087ab0: mov    rdi,QWORD PTR [rbp+0x0]
    0x2087ab4: call   1eecb90 <GameCore::Diplomacy::Deal::Item::Agreements::GetAgreementType() const@plt>
    0x2087ab9: cmp    eax,0x209afa81
    0x2087abe: je     2087acb
    0x2087ac0: add    rbp,0x8
    0x2087ac4: cmp    rbx,rbp
    0x2087ac7: jne    2087ab0
    0x2087ac9: jmp    2087aef
    0x2087acb: mov    rdi,r15
    0x2087ace: mov    rsi,rbp
    0x2087ad1: call   1f564a0 <GameCore::Diplomacy::Deal::Instance::AddItem(std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >&)@plt>
    0x2087ad6: mov    rcx,QWORD PTR [rax]
    0x2087ad9: mov    esi,0x1
    0x2087ade: mov    rdi,rax
    0x2087ae1: call   QWORD PTR [rcx+0xc8]
    0x2087ae7: mov    rdi,r15
    0x2087aea: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x2087aef: mov    rdi,r15
    0x2087af2: call   1f44de0 <GameCore::Diplomacy::Deal::Instance::GetItemCount() const@plt>
    0x2087af7: test   eax,eax
    0x2087af9: je     2087ce9
    0x2087aff: mov    rdi,r14
    0x2087b02: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2087b07: mov    rdi,rax
    0x2087b0a: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2087b0f: mov    rbx,rax
    0x2087b12: mov    rdi,r13
    0x2087b15: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087b1a: mov    rdi,rbx
    0x2087b1d: mov    esi,eax
    0x2087b1f: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x2087b24: lea    rdi,[rsp+0x20]
    0x2087b29: mov    rsi,rax
    0x2087b2c: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x2087b31: lea    rdi,[rsp+0x18]
    0x2087b36: xor    esi,esi
    0x2087b38: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087b3d: lea    rdi,[rsp+0x20]
    0x2087b42: lea    rsi,[rsp+0x18]
    0x2087b47: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2087b4c: test   al,al
    0x2087b4e: je     2087ba6
    0x2087b50: lea    rdi,[rsp+0x50]
    0x2087b55: lea    rsi,[rsp+0x20]
    0x2087b5a: call   1e461b0 <FixedPointT<8u>::Abs() const@plt>
    0x2087b5f: lea    rdi,[rsp+0x48]
    0x2087b64: mov    rsi,r14
    0x2087b67: mov    rdx,r13
    0x2087b6a: call   1fb8e68 <GameCore::AI::ProposePeaceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x2087b6f: lea    rdi,[rsp+0x40]
    0x2087b74: mov    esi,0x2
    0x2087b79: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087b7e: lea    rdi,[rsp+0x10]
    0x2087b83: lea    rsi,[rsp+0x48]
    0x2087b88: lea    rdx,[rsp+0x40]
    0x2087b8d: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2087b92: lea    rdi,[rsp+0x50]
    0x2087b97: lea    rsi,[rsp+0x10]
    0x2087b9c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2087ba1: mov    r12d,eax
    0x2087ba4: jmp    2087ba9
    0x2087ba6: xor    r12d,r12d
    0x2087ba9: mov    rdi,r14
    0x2087bac: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x2087bb1: mov    rcx,QWORD PTR [rip+0x1a86c98]        # 3b0e850 <GameCore::AI::INDEX_DIPLOACTION_MAKE_PEACE-0xf214c>
    0x2087bb8: mov    r8d,DWORD PTR [rcx]
    0x2087bbb: lea    rdi,[rsp+0x18]
    0x2087bc0: mov    rsi,r14
    0x2087bc3: mov    rdx,r13
    0x2087bc6: mov    rcx,rax
    0x2087bc9: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x2087bce: mov    rdi,r14
    0x2087bd1: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x2087bd6: mov    rbp,rax
    0x2087bd9: lea    rdi,[rsp+0x30]
    0x2087bde: mov    rsi,r14
    0x2087be1: mov    rdx,r13
    0x2087be4: call   1fb8e68 <GameCore::AI::ProposePeaceEvaluator::Desirability(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*)@plt>
    0x2087be9: lea    rdi,[rsp+0x10]
    0x2087bee: mov    esi,0x2
    0x2087bf3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2087bf8: lea    rdi,[rsp+0x38]
    0x2087bfd: lea    rsi,[rsp+0x30]
    0x2087c02: lea    rdx,[rsp+0x10]
    0x2087c07: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2087c0c: lea    rdi,[rsp+0x28]
    0x2087c11: lea    rsi,[rsp+0x18]
    0x2087c16: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2087c1b: mov    DWORD PTR [rsp],0x0
    0x2087c22: movzx  r8d,r12b
    0x2087c26: lea    rdx,[rsp+0x38]
    0x2087c2b: lea    rcx,[rsp+0x28]
    0x2087c30: mov    r9d,0xffffffff
    0x2087c36: mov    rdi,rbp
    0x2087c39: mov    rsi,r15
    0x2087c3c: call   1e7ab40 <GameCore::AI::Diplomatic::TryBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool)@plt>
    0x2087c41: test   al,al
    0x2087c43: je     2087ce9
    0x2087c49: mov    rdi,r15
    0x2087c4c: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x2087c51: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2087c56: mov    rdi,rax
    0x2087c59: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2087c5e: lea    rdi,[rax+0x588]
    0x2087c65: mov    ecx,0x4
    0x2087c6a: mov    rsi,r14
    0x2087c6d: mov    rdx,r13
    0x2087c70: mov    r8,r15
    0x2087c73: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x2087c78: mov    rdi,r14
    0x2087c7b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087c80: mov    ebx,eax
    0x2087c82: mov    rdi,r13
    0x2087c85: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087c8a: mov    edi,0x4
    0x2087c8f: xor    ecx,ecx
    0x2087c91: xor    r8d,r8d
    0x2087c94: mov    esi,ebx
    0x2087c96: mov    edx,eax
    0x2087c98: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x2087c9d: mov    rdi,r14
    0x2087ca0: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x2087ca5: mov    rbp,rax
    0x2087ca8: mov    rdi,r13
    0x2087cab: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2087cb0: mov    ebx,eax
    0x2087cb2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2087cb7: mov    rdi,rax
    0x2087cba: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2087cbf: mov    rdi,rbp
    0x2087cc2: mov    esi,ebx
    0x2087cc4: mov    edx,eax
    0x2087cc6: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x2087ccb: mov    rdi,r13
    0x2087cce: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2087cd3: test   al,al
    0x2087cd5: je     2087ce9
    0x2087cd7: mov    rdi,r14
    0x2087cda: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x2087cdf: xor    esi,esi
    0x2087ce1: mov    rdi,rax
    0x2087ce4: call   1fb87e8 <GameCore::AI::Diplomatic::SetTradeWithHuman(bool)@plt>
    0x2087ce9: lea    rdi,[rsp+0x58]
    0x2087cee: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x2087cf3: add    rsp,0x78
    0x2087cf7: pop    rbx
    0x2087cf8: pop    r12
    0x2087cfa: pop    r13
    0x2087cfc: pop    r14
    0x2087cfe: pop    r15
    0x2087d00: pop    rbp
    0x2087d01: ret
    0x2087d02: jmp    2087d10
    0x2087d04: jmp    2087d10
    0x2087d06: jmp    2087d10
    0x2087d08: jmp    2087d10
    0x2087d0a: jmp    2087d10
    0x2087d0c: jmp    2087d10
    0x2087d0e: jmp    2087d10
    0x2087d10: mov    rbx,rax
    0x2087d13: lea    rdi,[rsp+0x58]
    0x2087d18: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x2087d1d: mov    rdi,rbx
    0x2087d20: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x20879d0);
}

// XP2 pending 0x2092ed0
void ProposePeaceEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092ed0: ret
    */
    xp2::unimplemented(0x2092ed0);
}

// XP2 pending 0x2092ee0
GameCore::FixedPoint ProposePeaceEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092ee0: push   rbx
    0x2092ee1: mov    rbx,rdi
    0x2092ee4: xor    esi,esi
    0x2092ee6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092eeb: mov    rax,rbx
    0x2092eee: pop    rbx
    0x2092eef: ret
    */
    xp2::unimplemented(0x2092ee0);
}

} // namespace xp2::GameCore::AI
