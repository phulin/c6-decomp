#include "xp2/GameCore/AI/BehaviorTree/IntervalDecorator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26da700
unsigned int IntervalDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26da700: mov    eax,DWORD PTR [rsi+0x10]
    0x26da703: ret
    */
    xp2::unimplemented(0x26da700);
}

// XP2 pending 0x26da710
GameCore::AI::BehaviorTree::ACTION_STATE IntervalDecorator::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26da710: push   rbp
    0x26da711: push   r15
    0x26da713: push   r14
    0x26da715: push   rbx
    0x26da716: push   rax
    0x26da717: mov    rbx,rsi
    0x26da71a: mov    r14,rdi
    0x26da71d: mov    rdi,rbx
    0x26da720: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26da725: test   rax,rax
    0x26da728: je     26da770
    0x26da72a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26da72f: mov    rdi,rax
    0x26da732: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26da737: mov    ebp,eax
    0x26da739: cmp    ebp,0x2
    0x26da73c: jl     26da762
    0x26da73e: mov    r15d,DWORD PTR [rbx+0x10]
    0x26da742: test   r15d,r15d
    0x26da745: jle    26da762
    0x26da747: mov    rdi,rbx
    0x26da74a: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26da74f: add    r15d,DWORD PTR [rax]
    0x26da752: cmp    r15d,ebp
    0x26da755: jle    26da762
    0x26da757: lea    rcx,[r14+0x4]
    0x26da75b: mov    eax,0x1
    0x26da760: jmp    26da768
    0x26da762: lea    rcx,[r14+0x8]
    0x26da766: xor    eax,eax
    0x26da768: mov    ecx,DWORD PTR [rcx]
    0x26da76a: mov    DWORD PTR [r14+0x10],ecx
    0x26da76e: jmp    26da775
    0x26da770: mov    eax,0x4
    0x26da775: add    rsp,0x8
    0x26da779: pop    rbx
    0x26da77a: pop    r14
    0x26da77c: pop    r15
    0x26da77e: pop    rbp
    0x26da77f: ret
    */
    xp2::unimplemented(0x26da710);
}

// XP2 pending 0x26da780
unsigned int IntervalDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26da780: push   rbp
    0x26da781: push   r15
    0x26da783: push   r14
    0x26da785: push   rbx
    0x26da786: push   rax
    0x26da787: mov    r14,r8
    0x26da78a: mov    r15,rcx
    0x26da78d: mov    ebp,esi
    0x26da78f: mov    rbx,rdi
    0x26da792: cmp    ebp,0x2
    0x26da795: jne    26da7a8
    0x26da797: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26da79c: mov    rdi,rax
    0x26da79f: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26da7a4: mov    DWORD PTR [r15+0x10],eax
    0x26da7a8: mov    DWORD PTR [rbx],ebp
    0x26da7aa: mov    eax,DWORD PTR [r14+0x4]
    0x26da7ae: add    rsp,0x8
    0x26da7b2: pop    rbx
    0x26da7b3: pop    r14
    0x26da7b5: pop    r15
    0x26da7b7: pop    rbp
    0x26da7b8: ret
    */
    xp2::unimplemented(0x26da780);
}

// XP2 pending 0x26da7c0
const char * IntervalDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26da7c0: push   rbx
    0x26da7c1: mov    ebx,DWORD PTR [rdi+0x10]
    0x26da7c4: test   ebx,ebx
    0x26da7c6: jle    26da7e9
    0x26da7c8: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26da7cd: add    ebx,DWORD PTR [rax]
    0x26da7cf: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26da7d4: mov    rdi,rax
    0x26da7d7: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26da7dc: cmp    ebx,eax
    0x26da7de: jle    26da7e9
    0x26da7e0: lea    rax,[rip+0x8a24e0]        # 2f7ccc7 <typeinfo name for GameCore::Lua::ICombatManager::lIsAttackChangeWarState(lua_State*)::$_0+0x1457>
    0x26da7e7: pop    rbx
    0x26da7e8: ret
    0x26da7e9: lea    rax,[rip+0x722562]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26da7f0: pop    rbx
    0x26da7f1: ret
    */
    xp2::unimplemented(0x26da7c0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
