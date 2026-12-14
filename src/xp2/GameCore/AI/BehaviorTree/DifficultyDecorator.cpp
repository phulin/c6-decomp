#include "xp2/GameCore/AI/BehaviorTree/DifficultyDecorator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26da320
unsigned int DifficultyDecorator::Next(unsigned int current, const GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26da320: mov    eax,DWORD PTR [rsi+0x10]
    0x26da323: ret
    */
    xp2::unimplemented(0x26da320);
}

// XP2 pending 0x26da330
GameCore::AI::BehaviorTree::ACTION_STATE DifficultyDecorator::Update(GameCore::AI::BehaviorTree::DecisionState & decision, GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26da330: push   rbp
    0x26da331: push   r15
    0x26da333: push   r14
    0x26da335: push   r13
    0x26da337: push   r12
    0x26da339: push   rbx
    0x26da33a: push   rax
    0x26da33b: mov    r15,rcx
    0x26da33e: mov    r12,rdx
    0x26da341: mov    rbx,rsi
    0x26da344: mov    r14,rdi
    0x26da347: cmp    DWORD PTR [rbx+0x40],0x0
    0x26da34b: jne    26da404
    0x26da351: cmp    DWORD PTR [rbx+0x44],0x0
    0x26da355: jne    26da404
    0x26da35b: mov    rdi,rbx
    0x26da35e: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26da363: mov    ebp,0xffffffff
    0x26da368: test   rax,rax
    0x26da36b: je     26da3a6
    0x26da36d: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x26da372: mov    r13,rax
    0x26da375: mov    rdi,rbx
    0x26da378: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26da37d: mov    rdi,rax
    0x26da380: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26da385: mov    rdi,rax
    0x26da388: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26da38d: mov    rdi,r13
    0x26da390: mov    esi,eax
    0x26da392: call   1e3ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::Find(unsigned int) const@plt>
    0x26da397: test   rax,rax
    0x26da39a: je     26da3a6
    0x26da39c: mov    rdi,rax
    0x26da39f: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x26da3a4: mov    ebp,eax
    0x26da3a6: mov    DWORD PTR [rbx+0x40],ebp
    0x26da3a9: lea    rbp,[rbx+0x10]
    0x26da3ad: mov    rdi,rbp
    0x26da3b0: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26da3b5: test   rax,rax
    0x26da3b8: je     26da3f3
    0x26da3ba: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x26da3bf: mov    r13,rax
    0x26da3c2: mov    rdi,rbp
    0x26da3c5: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26da3ca: mov    rdi,rax
    0x26da3cd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26da3d2: mov    rdi,rax
    0x26da3d5: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26da3da: mov    rdi,r13
    0x26da3dd: mov    esi,eax
    0x26da3df: call   1e3ce20 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::Find(unsigned int) const@plt>
    0x26da3e4: test   rax,rax
    0x26da3e7: je     26da3fc
    0x26da3e9: mov    rdi,rax
    0x26da3ec: call   1e411d0 <GameCore::Definition::Difficulty::GetCollectionIndex() const@plt>
    0x26da3f1: jmp    26da401
    0x26da3f3: mov    DWORD PTR [rbx+0x44],0xffffffff
    0x26da3fa: jmp    26da404
    0x26da3fc: mov    eax,0xffffffff
    0x26da401: mov    DWORD PTR [rbx+0x44],eax
    0x26da404: mov    eax,DWORD PTR [rbx+0x40]
    0x26da407: and    eax,DWORD PTR [rbx+0x44]
    0x26da40a: cmp    eax,0xffffffff
    0x26da40d: je     26da46e
    0x26da40f: mov    rdi,r12
    0x26da412: call   1ec16c0 <GameCore::Player::Instance::GetHandicap() const@plt>
    0x26da417: mov    r12d,eax
    0x26da41a: lea    rbp,[rbx+0x20]
    0x26da41e: mov    rdi,rbp
    0x26da421: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da426: test   rax,rax
    0x26da429: je     26da444
    0x26da42b: mov    rdi,rbp
    0x26da42e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da433: cmp    BYTE PTR [rax],0x0
    0x26da436: je     26da444
    0x26da438: mov    rdi,r15
    0x26da43b: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26da440: mov    r12d,DWORD PTR [rax+0x34]
    0x26da444: cmp    r12d,0xffffffff
    0x26da448: je     26da49a
    0x26da44a: lea    rbp,[rbx+0x30]
    0x26da44e: mov    rdi,rbp
    0x26da451: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da456: test   rax,rax
    0x26da459: je     26da475
    0x26da45b: mov    rdi,rbp
    0x26da45e: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26da463: movzx  eax,BYTE PTR [rax]
    0x26da466: lea    eax,[rax+rax*1]
    0x26da469: add    eax,0x1
    0x26da46c: jmp    26da47a
    0x26da46e: mov    eax,0x4
    0x26da473: jmp    26da4a6
    0x26da475: mov    eax,0x1
    0x26da47a: mov    ecx,DWORD PTR [rbx+0x40]
    0x26da47d: cmp    ecx,0xffffffff
    0x26da480: je     26da487
    0x26da482: cmp    r12d,ecx
    0x26da485: jl     26da494
    0x26da487: mov    ecx,DWORD PTR [rbx+0x44]
    0x26da48a: cmp    ecx,0xffffffff
    0x26da48d: je     26da49a
    0x26da48f: cmp    r12d,ecx
    0x26da492: jle    26da49a
    0x26da494: lea    rcx,[r14+0x4]
    0x26da498: jmp    26da4a0
    0x26da49a: lea    rcx,[r14+0x8]
    0x26da49e: xor    eax,eax
    0x26da4a0: mov    ecx,DWORD PTR [rcx]
    0x26da4a2: mov    DWORD PTR [r14+0x10],ecx
    0x26da4a6: add    rsp,0x8
    0x26da4aa: pop    rbx
    0x26da4ab: pop    r12
    0x26da4ad: pop    r13
    0x26da4af: pop    r14
    0x26da4b1: pop    r15
    0x26da4b3: pop    rbp
    0x26da4b4: ret
    */
    xp2::unimplemented(0x26da330);
}

// XP2 pending 0x26da4c0
unsigned int DifficultyDecorator::ParentUpdate(GameCore::AI::BehaviorTree::ACTION_STATE & currentState, GameCore::AI::BehaviorTree::ACTION_STATE childState, unsigned int childIndex, GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::DecisionState & decision) {
    /* XP2 assembly
    0x26da4c0: test   esi,esi
    0x26da4c2: je     26da4cb
    0x26da4c4: mov    DWORD PTR [rdi],esi
    0x26da4c6: mov    eax,DWORD PTR [r8+0x4]
    0x26da4ca: ret
    0x26da4cb: xor    eax,eax
    0x26da4cd: ret
    */
    xp2::unimplemented(0x26da4c0);
}

// XP2 pending 0x26da4d0
const char * DifficultyDecorator::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26da4d0: push   r15
    0x26da4d2: push   r14
    0x26da4d4: push   r12
    0x26da4d6: push   rbx
    0x26da4d7: push   rax
    0x26da4d8: mov    r14,rcx
    0x26da4db: mov    rbx,rdi
    0x26da4de: lea    r12,[rip+0x82aa64]        # 2f04f49 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x89>
    0x26da4e5: cmp    DWORD PTR [rbx+0x40],0xffffffff
    0x26da4e9: mov    r15,r12
    0x26da4ec: je     26da509
    0x26da4ee: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x26da4f3: mov    esi,DWORD PTR [rbx+0x40]
    0x26da4f6: mov    rdi,rax
    0x26da4f9: call   1f61100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::At(unsigned int) const@plt>
    0x26da4fe: mov    rdi,rax
    0x26da501: call   1e91650 <GameCore::Definition::Difficulty::GetDifficultyType() const@plt>
    0x26da506: mov    r15,rax
    0x26da509: cmp    DWORD PTR [rbx+0x44],0xffffffff
    0x26da50d: je     26da52a
    0x26da50f: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x26da514: mov    esi,DWORD PTR [rbx+0x44]
    0x26da517: mov    rdi,rax
    0x26da51a: call   1f61100 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty>::At(unsigned int) const@plt>
    0x26da51f: mov    rdi,rax
    0x26da522: call   1e91650 <GameCore::Definition::Difficulty::GetDifficultyType() const@plt>
    0x26da527: mov    r12,rax
    0x26da52a: lea    rsi,[rip+0x82aa04]        # 2f04f35 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x75>
    0x26da531: xor    eax,eax
    0x26da533: mov    rdi,r14
    0x26da536: mov    rdx,r15
    0x26da539: mov    rcx,r12
    0x26da53c: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26da541: mov    rdi,r14
    0x26da544: add    rsp,0x8
    0x26da548: pop    rbx
    0x26da549: pop    r12
    0x26da54b: pop    r14
    0x26da54d: pop    r15
    0x26da54f: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26da4d0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
