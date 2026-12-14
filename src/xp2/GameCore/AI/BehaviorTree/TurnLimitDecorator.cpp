#include "xp2/GameCore/AI/BehaviorTree/TurnLimitDecorator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26da800
GameCore::AI::BehaviorTree::ACTION_STATE TurnLimitDecorator::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26da800: push   rbp
    0x26da801: push   rbx
    0x26da802: push   rax
    0x26da803: mov    rbx,rsi
    0x26da806: mov    rdi,rbx
    0x26da809: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26da80e: test   rax,rax
    0x26da811: je     26da82d
    0x26da813: xor    ebp,ebp
    0x26da815: cmp    DWORD PTR [rbx+0x30],0x0
    0x26da819: jne    26da832
    0x26da81b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26da820: mov    rdi,rax
    0x26da823: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26da828: mov    DWORD PTR [rbx+0x30],eax
    0x26da82b: jmp    26da832
    0x26da82d: mov    ebp,0x4
    0x26da832: mov    eax,ebp
    0x26da834: add    rsp,0x8
    0x26da838: pop    rbx
    0x26da839: pop    rbp
    0x26da83a: ret
    */
    xp2::unimplemented(0x26da800);
}

// XP2 pending 0x26da840
unsigned int TurnLimitDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26da840: push   rbp
    0x26da841: push   r15
    0x26da843: push   r14
    0x26da845: push   r13
    0x26da847: push   r12
    0x26da849: push   rbx
    0x26da84a: push   rax
    0x26da84b: mov    r14,r8
    0x26da84e: mov    r12,rcx
    0x26da851: mov    ebx,esi
    0x26da853: mov    r15,rdi
    0x26da856: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26da85b: mov    rdi,rax
    0x26da85e: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26da863: mov    r13d,eax
    0x26da866: lea    rbp,[r12+0x20]
    0x26da86b: mov    rdi,rbp
    0x26da86e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da873: test   rax,rax
    0x26da876: je     26da8a8
    0x26da878: mov    rdi,rbp
    0x26da87b: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da880: cmp    BYTE PTR [rax],0x0
    0x26da883: je     26da8a8
    0x26da885: mov    ebp,DWORD PTR [r12+0x30]
    0x26da88a: mov    rdi,r12
    0x26da88d: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26da892: lea    ecx,[rbx-0x3]
    0x26da895: cmp    ecx,0x2
    0x26da898: jb     26da8a8
    0x26da89a: mov    edx,r13d
    0x26da89d: sub    edx,ebp
    0x26da89f: mov    ecx,0x2
    0x26da8a4: cmp    edx,DWORD PTR [rax]
    0x26da8a6: jle    26da8fe
    0x26da8a8: mov    ecx,ebx
    0x26da8aa: cmp    ebx,0x2
    0x26da8ad: jne    26da8fe
    0x26da8af: sub    r13d,DWORD PTR [r12+0x30]
    0x26da8b4: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x26da8b9: mov    rbp,rax
    0x26da8bc: mov    rdi,r12
    0x26da8bf: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26da8c4: mov    esi,DWORD PTR [rax]
    0x26da8c6: mov    rdi,rbp
    0x26da8c9: call   1dff6e0 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(int)@plt>
    0x26da8ce: mov    ecx,ebx
    0x26da8d0: cmp    r13d,eax
    0x26da8d3: jl     26da8fe
    0x26da8d5: add    r12,0x10
    0x26da8d9: mov    rdi,r12
    0x26da8dc: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da8e1: test   rax,rax
    0x26da8e4: je     26da8f9
    0x26da8e6: mov    rdi,r12
    0x26da8e9: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da8ee: movzx  eax,BYTE PTR [rax]
    0x26da8f1: lea    ecx,[rax+rax*1]
    0x26da8f4: add    ecx,0x1
    0x26da8f7: jmp    26da8fe
    0x26da8f9: mov    ecx,0x3
    0x26da8fe: mov    DWORD PTR [r15],ecx
    0x26da901: test   ebx,ebx
    0x26da903: je     26da909
    0x26da905: mov    ebx,DWORD PTR [r14+0x4]
    0x26da909: mov    eax,ebx
    0x26da90b: add    rsp,0x8
    0x26da90f: pop    rbx
    0x26da910: pop    r12
    0x26da912: pop    r13
    0x26da914: pop    r14
    0x26da916: pop    r15
    0x26da918: pop    rbp
    0x26da919: ret
    */
    xp2::unimplemented(0x26da840);
}

// XP2 pending 0x26da920
const char * TurnLimitDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26da920: push   rbp
    0x26da921: push   r14
    0x26da923: push   rbx
    0x26da924: mov    r14,rcx
    0x26da927: mov    rbx,rdi
    0x26da92a: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26da92f: mov    rdi,rax
    0x26da932: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26da937: mov    ebp,eax
    0x26da939: sub    ebp,DWORD PTR [rbx+0x30]
    0x26da93c: mov    rdi,rbx
    0x26da93f: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26da944: test   rax,rax
    0x26da947: je     26da955
    0x26da949: mov    rdi,rbx
    0x26da94c: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26da951: mov    ecx,DWORD PTR [rax]
    0x26da953: jmp    26da95a
    0x26da955: mov    ecx,0xffffffff
    0x26da95a: lea    rsi,[rip+0x82a5fe]        # 2f04f5f <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x9f>
    0x26da961: xor    eax,eax
    0x26da963: mov    rdi,r14
    0x26da966: mov    edx,ebp
    0x26da968: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26da96d: mov    rdi,r14
    0x26da970: pop    rbx
    0x26da971: pop    r14
    0x26da973: pop    rbp
    0x26da974: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26da920);
}

} // namespace xp2::GameCore::AI::BehaviorTree
