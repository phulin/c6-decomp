#include "xp2/GameCore/AI/ProposeDealEvaluator.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x208a8b0
GameCore::FixedPoint ProposeDealEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    /* XP2 assembly
    0x208a8b0: push   rbp
    0x208a8b1: push   r15
    0x208a8b3: push   r14
    0x208a8b5: push   r13
    0x208a8b7: push   r12
    0x208a8b9: push   rbx
    0x208a8ba: sub    rsp,0x68
    0x208a8be: mov    QWORD PTR [rsp+0x20],rcx
    0x208a8c3: mov    r15,rdx
    0x208a8c6: mov    r12,rsi
    0x208a8c9: mov    r14,rdi
    0x208a8cc: lea    rdi,[rsp+0x48]
    0x208a8d1: call   1ea9d00 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::vector()@plt>
    0x208a8d6: mov    rdi,r12
    0x208a8d9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a8de: mov    ebx,eax
    0x208a8e0: mov    rdi,r15
    0x208a8e3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a8e8: xor    edi,edi
    0x208a8ea: mov    esi,ebx
    0x208a8ec: mov    edx,eax
    0x208a8ee: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x208a8f3: mov    rbx,rax
    0x208a8f6: mov    rdi,r15
    0x208a8f9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a8fe: mov    ebp,eax
    0x208a900: mov    rdi,r12
    0x208a903: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a908: lea    r8,[rsp+0x48]
    0x208a90d: mov    ecx,0xc4facbf2
    0x208a912: mov    rdi,rbx
    0x208a915: mov    esi,ebp
    0x208a917: mov    edx,eax
    0x208a919: call   1f290e0 <GameCore::Diplomacy::Deal::Manager::GetPossibleDealItems(GameCore::Diplomacy::Deal::Instance const*, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::Item::Types, eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>&)@plt>
    0x208a91e: mov    rdi,r15
    0x208a921: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208a926: test   al,al
    0x208a928: je     208a952
    0x208a92a: mov    rdi,r12
    0x208a92d: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208a932: mov    rdi,rax
    0x208a935: call   1fb8b40 <GameCore::AI::Diplomatic::GetTradeWithHuman() const@plt>
    0x208a93a: test   al,al
    0x208a93c: je     208a952
    0x208a93e: mov    rsi,QWORD PTR [rip+0x1a81a43]        # 3b0c388 <GameCore::AI::ValueManager::INVALID_PV+0xcd9208>
    0x208a945: mov    rdi,r14
    0x208a948: call   1e27920 <FixedPointT<8u>::operator-() const@plt>
    0x208a94d: jmp    208ab23
    0x208a952: mov    QWORD PTR [rsp+0x30],r12
    0x208a957: mov    QWORD PTR [rsp+0x28],r15
    0x208a95c: mov    QWORD PTR [rsp+0x38],r14
    0x208a961: lea    r13,[rsp+0x18]
    0x208a966: xor    esi,esi
    0x208a968: mov    rdi,r13
    0x208a96b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a970: lea    rbx,[rsp+0x48]
    0x208a975: mov    rdi,rbx
    0x208a978: call   1e8bc90 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin()@plt>
    0x208a97d: mov    rbp,rax
    0x208a980: mov    rdi,rbx
    0x208a983: call   1ed13a0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end()@plt>
    0x208a988: mov    r14,rax
    0x208a98b: cmp    rbp,r14
    0x208a98e: je     208aaac
    0x208a994: lea    r12,[rsp+0x10]
    0x208a999: lea    r15,[rsp+0x40]
    0x208a99e: xchg   ax,ax
    0x208a9a0: mov    rbx,r15
    0x208a9a3: xor    esi,esi
    0x208a9a5: mov    rdi,r12
    0x208a9a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208a9ad: mov    rdi,QWORD PTR [rbp+0x0]
    0x208a9b1: test   rdi,rdi
    0x208a9b4: je     208aa60
    0x208a9ba: mov    rax,QWORD PTR [rdi]
    0x208a9bd: call   QWORD PTR [rax+0x10]
    0x208a9c0: cmp    eax,0x5eb0df7
    0x208a9c5: mov    r15,rbx
    0x208a9c8: je     208aa83
    0x208a9ce: cmp    eax,0xd384eeb7
    0x208a9d3: je     208aa83
    0x208a9d9: cmp    eax,0xc03f9783
    0x208a9de: jne    208aa65
    0x208a9e4: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x208a9e9: mov    r15,rax
    0x208a9ec: mov    rdi,QWORD PTR [rsp+0x28]
    0x208a9f1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208a9f6: mov    rdi,r15
    0x208a9f9: mov    esi,eax
    0x208a9fb: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x208aa00: mov    rdi,rax
    0x208aa03: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x208aa08: mov    r15,rax
    0x208aa0b: mov    rdi,QWORD PTR [rbp+0x0]
    0x208aa0f: mov    rax,QWORD PTR [rdi]
    0x208aa12: call   QWORD PTR [rax+0x58]
    0x208aa15: mov    rdi,rax
    0x208aa18: call   1ed79b0 <Data::TypedVariant::operator unsigned int() const@plt>
    0x208aa1d: xor    edx,edx
    0x208aa1f: mov    ecx,0x1
    0x208aa24: mov    rdi,r15
    0x208aa27: mov    esi,eax
    0x208aa29: call   1f5c170 <GameCore::Player::Resources::GetResourceAmount(GameCore::ResourceTypes, GameCore::ResourceOwnershipTypes, bool) const@plt>
    0x208aa2e: cmp    eax,0x2
    0x208aa31: mov    r15,rbx
    0x208aa34: jl     208aa83
    0x208aa36: mov    rdi,QWORD PTR [rbp+0x0]
    0x208aa3a: mov    rax,QWORD PTR [rdi]
    0x208aa3d: mov    esi,0x1
    0x208aa42: call   QWORD PTR [rax+0x40]
    0x208aa45: mov    rdx,QWORD PTR [rbp+0x0]
    0x208aa49: xor    ecx,ecx
    0x208aa4b: mov    rdi,r15
    0x208aa4e: mov    rsi,QWORD PTR [rsp+0x20]
    0x208aa53: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x208aa58: jmp    208aa78
    0x208aa5a: nop    WORD PTR [rax+rax*1+0x0]
    0x208aa60: mov    r15,rbx
    0x208aa63: jmp    208aa9f
    0x208aa65: mov    rdx,QWORD PTR [rbp+0x0]
    0x208aa69: xor    ecx,ecx
    0x208aa6b: mov    rdi,r15
    0x208aa6e: mov    rsi,QWORD PTR [rsp+0x20]
    0x208aa73: call   1e63c00 <GameCore::AI::Diplomatic::EvaluateDealItem(GameCore::Diplomacy::Deal::Item::Instance&, bool) const@plt>
    0x208aa78: mov    rdi,r12
    0x208aa7b: mov    rsi,r15
    0x208aa7e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208aa83: mov    rdi,r13
    0x208aa86: mov    rsi,r12
    0x208aa89: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208aa8e: test   al,al
    0x208aa90: mov    rsi,r13
    0x208aa93: cmovne rsi,r12
    0x208aa97: mov    rdi,r13
    0x208aa9a: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x208aa9f: add    rbp,0x8
    0x208aaa3: cmp    r14,rbp
    0x208aaa6: jne    208a9a0
    0x208aaac: mov    r14,QWORD PTR [rip+0x1a7ee9d]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x208aab3: mov    r8d,DWORD PTR [r14]
    0x208aab6: mov    DWORD PTR [rsp],0x1
    0x208aabd: lea    rdi,[rsp+0x10]
    0x208aac2: mov    r9d,0x1
    0x208aac8: mov    rbp,QWORD PTR [rsp+0x28]
    0x208aacd: mov    rdx,rbp
    0x208aad0: mov    rcx,QWORD PTR [rsp+0x20]
    0x208aad5: call   1f46f80 <GameCore::AI::DiploActions::GetThreatValue(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions, GameCore::AI::DiploActions::ActionScaling, bool)@plt>
    0x208aada: lea    rdi,[rsp+0x18]
    0x208aadf: lea    rsi,[rsp+0x10]
    0x208aae4: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x208aae9: mov    rbx,QWORD PTR [rsp+0x30]
    0x208aaee: mov    rdi,rbx
    0x208aaf1: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208aaf6: mov    r8d,DWORD PTR [r14]
    0x208aaf9: lea    rdi,[rsp+0x10]
    0x208aafe: mov    rsi,rbx
    0x208ab01: mov    rdx,rbp
    0x208ab04: mov    rcx,rax
    0x208ab07: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208ab0c: mov    r14,QWORD PTR [rsp+0x38]
    0x208ab11: lea    rsi,[rsp+0x18]
    0x208ab16: lea    rdx,[rsp+0x10]
    0x208ab1b: mov    rdi,r14
    0x208ab1e: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x208ab23: lea    rdi,[rsp+0x48]
    0x208ab28: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208ab2d: mov    rax,r14
    0x208ab30: add    rsp,0x68
    0x208ab34: pop    rbx
    0x208ab35: pop    r12
    0x208ab37: pop    r13
    0x208ab39: pop    r14
    0x208ab3b: pop    r15
    0x208ab3d: pop    rbp
    0x208ab3e: ret
    0x208ab3f: jmp    208ab4d
    0x208ab41: jmp    208ab4d
    0x208ab43: jmp    208ab4d
    0x208ab45: jmp    208ab4d
    0x208ab47: jmp    208ab4d
    0x208ab49: jmp    208ab4d
    0x208ab4b: jmp    208ab4d
    0x208ab4d: mov    rbx,rax
    0x208ab50: lea    rdi,[rsp+0x48]
    0x208ab55: call   1f1abf0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::~vector()@plt>
    0x208ab5a: mov    rdi,rbx
    0x208ab5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x208a8b0);
}

// XP2 pending 0x208ab70
bool ProposeDealEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208ab70: push   rbp
    0x208ab71: push   r15
    0x208ab73: push   r14
    0x208ab75: push   r13
    0x208ab77: push   r12
    0x208ab79: push   rbx
    0x208ab7a: sub    rsp,0x38
    0x208ab7e: mov    r13,rsi
    0x208ab81: mov    r14,rdi
    0x208ab84: mov    rdi,r13
    0x208ab87: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208ab8c: test   al,al
    0x208ab8e: je     208abab
    0x208ab90: mov    rdi,r14
    0x208ab93: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208ab98: mov    rdi,rax
    0x208ab9b: call   1fb8b40 <GameCore::AI::Diplomatic::GetTradeWithHuman() const@plt>
    0x208aba0: mov    bpl,0x1
    0x208aba3: test   al,al
    0x208aba5: jne    208ad48
    0x208abab: mov    rdi,r14
    0x208abae: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208abb3: mov    rcx,QWORD PTR [rip+0x1a7ed96]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x208abba: mov    r8d,DWORD PTR [rcx]
    0x208abbd: lea    r15,[rsp+0x18]
    0x208abc2: mov    rdi,r15
    0x208abc5: mov    rsi,r14
    0x208abc8: mov    rdx,r13
    0x208abcb: mov    rcx,rax
    0x208abce: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208abd3: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x208abd8: mov    rdi,rax
    0x208abdb: call   1f440c0 <GameCore::Game::GlobalParameters::AI_TURNS_BETWEEN_TRADES() const@plt>
    0x208abe0: mov    r12d,eax
    0x208abe3: lea    rbx,[rsp+0x20]
    0x208abe8: xor    ebp,ebp
    0x208abea: xor    esi,esi
    0x208abec: mov    rdi,rbx
    0x208abef: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208abf4: mov    rdi,r15
    0x208abf7: mov    rsi,rbx
    0x208abfa: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x208abff: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208ac04: mov    rdi,rax
    0x208ac07: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208ac0c: mov    r15d,eax
    0x208ac0f: mov    rdi,r14
    0x208ac12: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x208ac17: mov    rbx,rax
    0x208ac1a: mov    rdi,r13
    0x208ac1d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ac22: mov    rdi,rbx
    0x208ac25: mov    esi,eax
    0x208ac27: call   1f6f310 <GameCore::Player::Diplomacy::GetLastTurnOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x208ac2c: add    eax,r12d
    0x208ac2f: cmp    eax,r15d
    0x208ac32: jge    208ad48
    0x208ac38: mov    rdi,r13
    0x208ac3b: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208ac40: test   al,al
    0x208ac42: je     208ac6a
    0x208ac44: call   1f58e90 <GameCore::Game::DiplomaticRelations::Get()@plt>
    0x208ac49: mov    rbx,rax
    0x208ac4c: mov    rdi,r13
    0x208ac4f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ac54: mov    rdi,rbx
    0x208ac57: mov    esi,eax
    0x208ac59: call   1f450b0 <GameCore::Game::DiplomaticRelations::GetLastTurnPlayerWasOfferedDeal(GameCore::PlayerTypes) const@plt>
    0x208ac5e: add    eax,0x2
    0x208ac61: cmp    eax,r15d
    0x208ac64: jge    208ad46
    0x208ac6a: mov    rdi,r14
    0x208ac6d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ac72: mov    ebx,eax
    0x208ac74: mov    rdi,r13
    0x208ac77: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ac7c: xor    ebp,ebp
    0x208ac7e: xor    edi,edi
    0x208ac80: mov    esi,ebx
    0x208ac82: mov    edx,eax
    0x208ac84: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x208ac89: mov    r15,rax
    0x208ac8c: test   r15,r15
    0x208ac8f: je     208ad48
    0x208ac95: mov    rdi,r15
    0x208ac98: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x208ac9d: mov    rdi,rsp
    0x208aca0: mov    esi,0x14
    0x208aca5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208acaa: mov    rdi,r13
    0x208acad: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208acb2: test   al,al
    0x208acb4: je     208acd7
    0x208acb6: mov    rdi,r14
    0x208acb9: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208acbe: mov    rdi,rax
    0x208acc1: call   1fb8b40 <GameCore::AI::Diplomatic::GetTradeWithHuman() const@plt>
    0x208acc6: test   al,al
    0x208acc8: je     208acd7
    0x208acca: mov    rdi,rsp
    0x208accd: mov    esi,0x1388
    0x208acd2: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x208acd7: lea    rdi,[rsp+0x20]
    0x208acdc: call   1f1b230 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x208ace1: mov    rdi,r14
    0x208ace4: call   1e486c0 <GameCore::Player::Instance::GetDiplomaticAI() const@plt>
    0x208ace9: mov    rbx,rax
    0x208acec: lea    rdi,[rsp+0x10]
    0x208acf1: mov    rsi,rsp
    0x208acf4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208acf9: lea    rdi,[rsp+0x8]
    0x208acfe: lea    rsi,[rsp+0x18]
    0x208ad03: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208ad08: lea    rdx,[rsp+0x10]
    0x208ad0d: lea    rcx,[rsp+0x20]
    0x208ad12: lea    r8,[rsp+0x8]
    0x208ad17: mov    r9d,0x0
    0x208ad1d: mov    rdi,rbx
    0x208ad20: mov    rsi,r15
    0x208ad23: push   0x0
    0x208ad25: push   0xffffffffffffffff
    0x208ad27: call   1e06d70 <GameCore::AI::Diplomatic::CanBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >&, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool) const@plt>
    0x208ad2c: add    rsp,0x10
    0x208ad30: mov    ebp,eax
    0x208ad32: mov    rdi,r15
    0x208ad35: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x208ad3a: lea    rdi,[rsp+0x20]
    0x208ad3f: call   1e95eb0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x208ad44: jmp    208ad48
    0x208ad46: xor    ebp,ebp
    0x208ad48: mov    eax,ebp
    0x208ad4a: add    rsp,0x38
    0x208ad4e: pop    rbx
    0x208ad4f: pop    r12
    0x208ad51: pop    r13
    0x208ad53: pop    r14
    0x208ad55: pop    r15
    0x208ad57: pop    rbp
    0x208ad58: ret
    0x208ad59: mov    rbx,rax
    0x208ad5c: lea    rdi,[rsp+0x20]
    0x208ad61: call   1e95eb0 <Types::Vector<GameCore::AI::TradeItem, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x208ad66: mov    rdi,rbx
    0x208ad69: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x208ab70);
}

// XP2 pending 0x208ad70
void ProposeDealEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208ad70: push   rbp
    0x208ad71: push   r15
    0x208ad73: push   r14
    0x208ad75: push   r13
    0x208ad77: push   r12
    0x208ad79: push   rbx
    0x208ad7a: sub    rsp,0x48
    0x208ad7e: mov    rbp,rsi
    0x208ad81: mov    r12,rdi
    0x208ad84: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ad89: mov    ebx,eax
    0x208ad8b: mov    rdi,rbp
    0x208ad8e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208ad93: xor    edi,edi
    0x208ad95: mov    esi,ebx
    0x208ad97: mov    edx,eax
    0x208ad99: call   1f3a520 <GameCore::Diplomacy::Deal::Manager::GetWorkingDeal(GameCore::Diplomacy::Deal::Direction, GameCore::PlayerTypes, GameCore::PlayerTypes)@plt>
    0x208ad9e: test   rax,rax
    0x208ada1: je     208b1be
    0x208ada7: mov    QWORD PTR [rsp+0x18],rax
    0x208adac: mov    rdi,rax
    0x208adaf: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x208adb4: mov    rdi,r12
    0x208adb7: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208adbc: mov    rcx,QWORD PTR [rip+0x1a7eb8d]        # 3b09950 <GameCore::AI::INDEX_DIPLOACTION_PROPOSE_TRADE-0xf7058>
    0x208adc3: mov    r8d,DWORD PTR [rcx]
    0x208adc6: lea    rdi,[rsp+0x10]
    0x208adcb: mov    rsi,r12
    0x208adce: mov    rdx,rbp
    0x208add1: mov    rcx,rax
    0x208add4: call   1f69890 <GameCore::AI::DiploActions::GetActionWorth(GameCore::Player::Instance const&, GameCore::Player::Instance const&, GameCore::AI::Diplomatic const*, GameCore::AI::DiplomaticActions)@plt>
    0x208add9: lea    rdi,[rsp+0x20]
    0x208adde: mov    esi,0x14
    0x208ade3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208ade8: mov    QWORD PTR [rsp+0x28],rbp
    0x208aded: mov    rdi,rbp
    0x208adf0: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208adf5: test   al,al
    0x208adf7: je     208ae2c
    0x208adf9: mov    rdi,r12
    0x208adfc: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208ae01: mov    rdi,rax
    0x208ae04: call   1fb8b40 <GameCore::AI::Diplomatic::GetTradeWithHuman() const@plt>
    0x208ae09: test   al,al
    0x208ae0b: je     208ae2c
    0x208ae0d: lea    rdi,[rsp+0x20]
    0x208ae12: mov    esi,0x1388
    0x208ae17: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x208ae1c: mov    rdi,r12
    0x208ae1f: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208ae24: mov    rdi,rax
    0x208ae27: call   1e42200 <GameCore::AI::Diplomatic::ClearRequestedItems()@plt>
    0x208ae2c: mov    rdi,r12
    0x208ae2f: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208ae34: mov    rbx,rax
    0x208ae37: lea    r13,[rsp+0x40]
    0x208ae3c: lea    rsi,[rsp+0x20]
    0x208ae41: mov    rdi,r13
    0x208ae44: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208ae49: lea    rbp,[rsp+0x38]
    0x208ae4e: lea    r14,[rsp+0x10]
    0x208ae53: mov    rdi,rbp
    0x208ae56: mov    rsi,r14
    0x208ae59: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x208ae5e: lea    r15,[rsp+0x8]
    0x208ae63: xor    esi,esi
    0x208ae65: mov    rdi,r15
    0x208ae68: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208ae6d: mov    rdi,r14
    0x208ae70: mov    rsi,r15
    0x208ae73: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x208ae78: movzx  eax,al
    0x208ae7b: mov    DWORD PTR [rsp],eax
    0x208ae7e: xor    r8d,r8d
    0x208ae81: mov    r9d,0xffffffff
    0x208ae87: mov    rdi,rbx
    0x208ae8a: mov    rbx,QWORD PTR [rsp+0x18]
    0x208ae8f: mov    rsi,rbx
    0x208ae92: mov    rdx,r13
    0x208ae95: mov    rcx,rbp
    0x208ae98: call   1e7ab40 <GameCore::AI::Diplomatic::TryBuildDeal(GameCore::Diplomacy::Deal::Instance&, FixedPointT<8u>, FixedPointT<8u>, bool, GameCore::PlayerTypes, bool)@plt>
    0x208ae9d: test   al,al
    0x208ae9f: je     208b1be
    0x208aea5: mov    rdi,rbx
    0x208aea8: call   1fae940 <GameCore::Diplomacy::Deal::Instance::Validate()@plt>
    0x208aead: lea    rbp,[rsp+0x8]
    0x208aeb2: xor    esi,esi
    0x208aeb4: mov    rdi,rbp
    0x208aeb7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208aebc: lea    rdi,[rsp+0x10]
    0x208aec1: mov    rsi,rbp
    0x208aec4: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x208aec9: test   al,al
    0x208aecb: je     208afa4
    0x208aed1: mov    rdi,rbx
    0x208aed4: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208aed9: mov    rbp,rax
    0x208aedc: mov    rdi,rbp
    0x208aedf: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x208aee4: mov    rbx,rax
    0x208aee7: mov    rdi,rbp
    0x208aeea: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x208aeef: mov    r13,rax
    0x208aef2: cmp    rbx,r13
    0x208aef5: je     208af3b
    0x208aef7: mov    r14d,0x5
    0x208aefd: mov    r15d,0x4
    0x208af03: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x208af10: mov    rdi,QWORD PTR [rbx]
    0x208af13: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x208af18: mov    ebp,eax
    0x208af1a: mov    rdi,r12
    0x208af1d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208af22: cmp    ebp,eax
    0x208af24: cmove  r14d,r15d
    0x208af28: add    rbx,0x8
    0x208af2c: cmp    r13,rbx
    0x208af2f: jne    208af10
    0x208af31: cmp    r14d,0x5
    0x208af35: jne    208b110
    0x208af3b: mov    rdi,r12
    0x208af3e: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x208af43: mov    rdi,rax
    0x208af46: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x208af4b: mov    rbx,rax
    0x208af4e: mov    r14,QWORD PTR [rsp+0x28]
    0x208af53: mov    rdi,r14
    0x208af56: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208af5b: mov    rdi,rbx
    0x208af5e: mov    esi,eax
    0x208af60: call   1e3b1d0 <GameCore::AI::CivKnowledge::GetWarKnowledge(GameCore::PlayerTypes) const@plt>
    0x208af65: lea    rbx,[rsp+0x30]
    0x208af6a: mov    rdi,rbx
    0x208af6d: mov    rsi,rax
    0x208af70: call   1eb00a0 <GameCore::AI::WarKnowledge::CurrentWarScore() const@plt>
    0x208af75: lea    rbp,[rsp+0x8]
    0x208af7a: mov    esi,0xffffffce
    0x208af7f: mov    rdi,rbp
    0x208af82: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208af87: mov    rdi,rbx
    0x208af8a: mov    rsi,rbp
    0x208af8d: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x208af92: test   al,al
    0x208af94: je     208b036
    0x208af9a: mov    rdi,QWORD PTR [rsp+0x18]
    0x208af9f: jmp    208b075
    0x208afa4: lea    rbx,[rsp+0x8]
    0x208afa9: xor    esi,esi
    0x208afab: mov    rdi,rbx
    0x208afae: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x208afb3: lea    rdi,[rsp+0x10]
    0x208afb8: mov    rsi,rbx
    0x208afbb: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x208afc0: mov    r14d,0x4
    0x208afc6: test   al,al
    0x208afc8: je     208b110
    0x208afce: mov    rdi,QWORD PTR [rsp+0x18]
    0x208afd3: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208afd8: mov    rbp,rax
    0x208afdb: mov    rdi,rbp
    0x208afde: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x208afe3: mov    rbx,rax
    0x208afe6: mov    rdi,rbp
    0x208afe9: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x208afee: mov    r13,rax
    0x208aff1: mov    r14d,0xb
    0x208aff7: cmp    rbx,r13
    0x208affa: je     208b110
    0x208b000: mov    r15d,0x4
    0x208b006: cs nop WORD PTR [rax+rax*1+0x0]
    0x208b010: mov    rdi,QWORD PTR [rbx]
    0x208b013: call   1ea6a30 <GameCore::Diplomacy::Deal::Item::Instance::GetFromPlayer() const@plt>
    0x208b018: mov    ebp,eax
    0x208b01a: mov    rdi,r12
    0x208b01d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b022: cmp    ebp,eax
    0x208b024: cmovne r14d,r15d
    0x208b028: add    rbx,0x8
    0x208b02c: cmp    r13,rbx
    0x208b02f: jne    208b010
    0x208b031: jmp    208b110
    0x208b036: mov    rdi,r12
    0x208b039: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x208b03e: mov    esi,0xffffffff
    0x208b043: xor    edx,edx
    0x208b045: mov    rdi,rax
    0x208b048: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x208b04d: mov    ebx,eax
    0x208b04f: mov    rdi,r14
    0x208b052: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x208b057: mov    esi,0xffffffff
    0x208b05c: xor    edx,edx
    0x208b05e: mov    rdi,rax
    0x208b061: call   1ee8610 <GameCore::Player::Stats::GetMilitaryStrength(GameCore::DomainTypes, bool) const@plt>
    0x208b066: sub    ebx,eax
    0x208b068: cmp    ebx,0xffffffec
    0x208b06b: mov    rbp,QWORD PTR [rsp+0x18]
    0x208b070: jg     208b085
    0x208b072: mov    rdi,rbp
    0x208b075: call   1e57eb0 <GameCore::Diplomacy::Deal::Instance::ClearItems()@plt>
    0x208b07a: mov    r14d,0x5
    0x208b080: jmp    208b110
    0x208b085: mov    rdi,rbp
    0x208b088: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208b08d: mov    rdi,rax
    0x208b090: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x208b095: mov    rbx,rax
    0x208b098: mov    rdi,rbp
    0x208b09b: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208b0a0: mov    rdi,rax
    0x208b0a3: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x208b0a8: mov    r14d,0x5
    0x208b0ae: cmp    rbx,rax
    0x208b0b1: jne    208b0d5
    0x208b0b3: jmp    208b110
    0x208b0b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x208b0c0: mov    rdi,rbp
    0x208b0c3: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208b0c8: mov    rdi,rax
    0x208b0cb: call   1eabcd0 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::end() const@plt>
    0x208b0d0: cmp    rbx,rax
    0x208b0d3: je     208b110
    0x208b0d5: mov    rdi,QWORD PTR [rbx]
    0x208b0d8: call   1fb87f0 <GameCore::Diplomacy::Deal::Item::Instance::GetDuration() const@plt>
    0x208b0dd: test   eax,eax
    0x208b0df: je     208b0f0
    0x208b0e1: add    rbx,0x8
    0x208b0e5: jmp    208b0c0
    0x208b0e7: nop    WORD PTR [rax+rax*1+0x0]
    0x208b0f0: mov    rsi,QWORD PTR [rbx]
    0x208b0f3: mov    rdi,rbp
    0x208b0f6: call   1f47f60 <GameCore::Diplomacy::Deal::Instance::RemoveItem(GameCore::Diplomacy::Deal::Item::Instance*)@plt>
    0x208b0fb: mov    rdi,rbp
    0x208b0fe: call   1f27850 <GameCore::Diplomacy::Deal::Instance::GetItems() const@plt>
    0x208b103: mov    rdi,rax
    0x208b106: call   1ea5750 <eastl::vector<std::__1::unique_ptr<GameCore::Diplomacy::Deal::Item::Instance, std::__1::default_delete<GameCore::Diplomacy::Deal::Item::Instance> >, eastl::allocator>::begin() const@plt>
    0x208b10b: mov    rbx,rax
    0x208b10e: jmp    208b0c0
    0x208b110: mov    rbp,QWORD PTR [rsp+0x18]
    0x208b115: mov    rdi,rbp
    0x208b118: call   1f44de0 <GameCore::Diplomacy::Deal::Instance::GetItemCount() const@plt>
    0x208b11d: test   eax,eax
    0x208b11f: je     208b1be
    0x208b125: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208b12a: mov    rdi,rax
    0x208b12d: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x208b132: lea    rdi,[rax+0x588]
    0x208b139: mov    rsi,r12
    0x208b13c: mov    rbx,QWORD PTR [rsp+0x28]
    0x208b141: mov    rdx,rbx
    0x208b144: mov    ecx,r14d
    0x208b147: mov    r8,rbp
    0x208b14a: call   1ec7940 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Player::Instance const*, GameCore::Player::Instance const*, GameCore::Diplomacy::Deal::ProposalAction, GameCore::Diplomacy::Deal::Instance const&)@plt>
    0x208b14f: mov    rdi,r12
    0x208b152: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b157: mov    ebp,eax
    0x208b159: mov    rdi,rbx
    0x208b15c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b161: xor    ecx,ecx
    0x208b163: xor    r8d,r8d
    0x208b166: mov    edi,r14d
    0x208b169: mov    esi,ebp
    0x208b16b: mov    edx,eax
    0x208b16d: call   1f87c10 <GameCore::Diplomacy::Deal::Manager::SendWorkingDeal(GameCore::Diplomacy::Deal::ProposalAction, GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::Diplomacy::Deal::ProposalAction, Data::TypedVariantMap*)@plt>
    0x208b172: mov    rdi,r12
    0x208b175: call   1e9d610 <GameCore::Player::Instance::EditDiplomacy()@plt>
    0x208b17a: mov    r14,rax
    0x208b17d: mov    rdi,rbx
    0x208b180: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x208b185: mov    ebp,eax
    0x208b187: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x208b18c: mov    rdi,rax
    0x208b18f: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x208b194: mov    rdi,r14
    0x208b197: mov    esi,ebp
    0x208b199: mov    edx,eax
    0x208b19b: call   1f53ae0 <GameCore::Player::Diplomacy::SetLastTurnOfferedDeal(GameCore::PlayerTypes, int)@plt>
    0x208b1a0: mov    rdi,rbx
    0x208b1a3: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x208b1a8: test   al,al
    0x208b1aa: je     208b1be
    0x208b1ac: mov    rdi,r12
    0x208b1af: call   1e2c620 <GameCore::Player::Instance::GetDiplomaticAI()@plt>
    0x208b1b4: xor    esi,esi
    0x208b1b6: mov    rdi,rax
    0x208b1b9: call   1fb87e8 <GameCore::AI::Diplomatic::SetTradeWithHuman(bool)@plt>
    0x208b1be: add    rsp,0x48
    0x208b1c2: pop    rbx
    0x208b1c3: pop    r12
    0x208b1c5: pop    r13
    0x208b1c7: pop    r14
    0x208b1c9: pop    r15
    0x208b1cb: pop    rbp
    0x208b1cc: ret
    */
    xp2::unimplemented(0x208ad70);
}

// XP2 pending 0x2092f50
GameCore::FixedPoint ProposeDealEvaluator::Cost(const GameCore::Player::Instance &, const GameCore::Player::Instance &, const GameCore::AI::Diplomatic *) {
    /* XP2 assembly
    0x2092f50: push   rbx
    0x2092f51: mov    rbx,rdi
    0x2092f54: xor    esi,esi
    0x2092f56: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f5b: mov    rax,rbx
    0x2092f5e: pop    rbx
    0x2092f5f: ret
    */
    xp2::unimplemented(0x2092f50);
}

// XP2 pending 0x2092f60
void ProposeDealEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x2092f60: ret
    */
    xp2::unimplemented(0x2092f60);
}

// XP2 pending 0x2092f70
GameCore::FixedPoint ProposeDealEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x2092f70: push   rbx
    0x2092f71: mov    rbx,rdi
    0x2092f74: xor    esi,esi
    0x2092f76: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2092f7b: mov    rax,rbx
    0x2092f7e: pop    rbx
    0x2092f7f: ret
    */
    xp2::unimplemented(0x2092f70);
}

} // namespace xp2::GameCore::AI
