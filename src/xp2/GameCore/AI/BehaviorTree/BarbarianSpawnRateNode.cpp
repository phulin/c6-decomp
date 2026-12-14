#include "xp2/GameCore/AI/BehaviorTree/BarbarianSpawnRateNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26b3020
GameCore::AI::BehaviorTree::ACTION_STATE BarbarianSpawnRateNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26b3020: push   rax
    0x26b3021: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b3026: xor    ecx,ecx
    0x26b3028: test   rax,rax
    0x26b302b: sete   cl
    0x26b302e: lea    eax,[rcx+rcx*2]
    0x26b3031: add    eax,0x1
    0x26b3034: pop    rcx
    0x26b3035: ret
    */
    xp2::unimplemented(0x26b3020);
}

// XP2 pending 0x26b3040
const char * BarbarianSpawnRateNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b3040: push   rbp
    0x26b3041: push   r15
    0x26b3043: push   r14
    0x26b3045: push   r12
    0x26b3047: push   rbx
    0x26b3048: mov    r14,rcx
    0x26b304b: mov    rbp,rdi
    0x26b304e: lea    rbx,[rbp+0x10]
    0x26b3052: mov    rdi,rbx
    0x26b3055: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b305a: mov    r15d,0xffffffff
    0x26b3060: mov    r12d,0xffffffff
    0x26b3066: test   rax,rax
    0x26b3069: je     26b3076
    0x26b306b: mov    rdi,rbx
    0x26b306e: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b3073: mov    r12d,DWORD PTR [rax]
    0x26b3076: mov    rdi,rbp
    0x26b3079: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b307e: test   rax,rax
    0x26b3081: je     26b308e
    0x26b3083: mov    rdi,rbp
    0x26b3086: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b308b: mov    r15d,DWORD PTR [rax]
    0x26b308e: lea    rsi,[rip+0x850c35]        # 2f03cca <typeinfo name for GameCore::Unit::IManager+0x7a>
    0x26b3095: xor    eax,eax
    0x26b3097: mov    rdi,r14
    0x26b309a: mov    edx,r15d
    0x26b309d: mov    ecx,r12d
    0x26b30a0: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26b30a5: mov    rdi,r14
    0x26b30a8: pop    rbx
    0x26b30a9: pop    r12
    0x26b30ab: pop    r14
    0x26b30ad: pop    r15
    0x26b30af: pop    rbp
    0x26b30b0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26b3040);
}

// XP2 pending 0x26b30c0
void BarbarianSpawnRateNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26b30c0: push   rbp
    0x26b30c1: push   r15
    0x26b30c3: push   r14
    0x26b30c5: push   r13
    0x26b30c7: push   r12
    0x26b30c9: push   rbx
    0x26b30ca: push   rax
    0x26b30cb: mov    r12,rsi
    0x26b30ce: mov    rbx,rdi
    0x26b30d1: lea    rbp,[rbx+0x10]
    0x26b30d5: mov    rdi,rbp
    0x26b30d8: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b30dd: test   rax,rax
    0x26b30e0: je     26b3132
    0x26b30e2: mov    rdi,rbp
    0x26b30e5: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b30ea: mov    r13d,DWORD PTR [rax]
    0x26b30ed: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x26b30f2: mov    r14,rax
    0x26b30f5: test   r13d,r13d
    0x26b30f8: js     26b3165
    0x26b30fa: mov    rdi,rbx
    0x26b30fd: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b3102: mov    r15d,DWORD PTR [rax]
    0x26b3105: mov    rdi,r12
    0x26b3108: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b310d: mov    r12d,DWORD PTR [rax+0x34]
    0x26b3111: lea    rbp,[rbx+0x20]
    0x26b3115: mov    rdi,rbp
    0x26b3118: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26b311d: test   rax,rax
    0x26b3120: je     26b3142
    0x26b3122: mov    rdi,rbp
    0x26b3125: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26b312a: cmp    BYTE PTR [rax],0x0
    0x26b312d: setne  al
    0x26b3130: jmp    26b3144
    0x26b3132: mov    r13d,0xffffffff
    0x26b3138: call   1ecd3b0 <GameCore::Barbarian::Manager::Edit()@plt>
    0x26b313d: mov    r14,rax
    0x26b3140: jmp    26b3165
    0x26b3142: xor    eax,eax
    0x26b3144: movzx  ecx,al
    0x26b3147: mov    rdi,r14
    0x26b314a: mov    esi,r15d
    0x26b314d: mov    edx,r12d
    0x26b3150: call   1eb93c0 <GameCore::Barbarian::Manager::GetAttackForceForTribe(int, GameCore::HandicapTypes, bool) const@plt>
    0x26b3155: test   rax,rax
    0x26b3158: je     26b3165
    0x26b315a: mov    rdi,rax
    0x26b315d: call   1f96070 <GameCore::Definition::BarbarianAttackForce::GetSpawnRate() const@plt>
    0x26b3162: mov    r13d,eax
    0x26b3165: mov    rdi,rbx
    0x26b3168: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b316d: mov    esi,DWORD PTR [rax]
    0x26b316f: mov    rdi,r14
    0x26b3172: mov    edx,r13d
    0x26b3175: add    rsp,0x8
    0x26b3179: pop    rbx
    0x26b317a: pop    r12
    0x26b317c: pop    r13
    0x26b317e: pop    r14
    0x26b3180: pop    r15
    0x26b3182: pop    rbp
    0x26b3183: jmp    1fa9d30 <GameCore::Barbarian::Manager::ChangeSpawnRate(int, int)@plt>
    */
    xp2::unimplemented(0x26b30c0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
