#include "xp2/GameCore/AI/BehaviorTree/SettleActionNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d9280
GameCore::AI::BehaviorTree::ACTION_STATE SettleActionNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d9280: push   rbp
    0x26d9281: push   r15
    0x26d9283: push   r14
    0x26d9285: push   r13
    0x26d9287: push   r12
    0x26d9289: push   rbx
    0x26d928a: sub    rsp,0x38
    0x26d928e: mov    rbp,rdx
    0x26d9291: mov    r12,rsi
    0x26d9294: mov    r15,rdi
    0x26d9297: mov    rdi,rbp
    0x26d929a: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26d929f: mov    QWORD PTR [rsp+0x8],rax
    0x26d92a4: mov    rdi,r15
    0x26d92a7: call   1fab960 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d92ac: mov    rbx,rax
    0x26d92af: mov    DWORD PTR [r15+0x10],0xffffffff
    0x26d92b7: lea    rdi,[rsp+0x18]
    0x26d92bc: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d92c1: test   rbx,rbx
    0x26d92c4: je     26d930e
    0x26d92c6: mov    rdi,rbx
    0x26d92c9: call   1e1b200 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d92ce: test   eax,eax
    0x26d92d0: je     26d930e
    0x26d92d2: mov    rdi,rbx
    0x26d92d5: call   1e04080 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26d92da: mov    rbp,rax
    0x26d92dd: mov    rdi,rbx
    0x26d92e0: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d92e5: cmp    rbp,rax
    0x26d92e8: je     26d9330
    0x26d92ea: lea    r14,[rsp+0x18]
    0x26d92ef: nop
    0x26d92f0: mov    rdi,r14
    0x26d92f3: mov    rsi,rbp
    0x26d92f6: call   1edbc90 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int const&)@plt>
    0x26d92fb: add    rbp,0xc
    0x26d92ff: mov    rdi,rbx
    0x26d9302: call   1f88cf0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26d9307: cmp    rbp,rax
    0x26d930a: jne    26d92f0
    0x26d930c: jmp    26d9330
    0x26d930e: mov    rdi,r12
    0x26d9311: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d9316: mov    rbx,rax
    0x26d9319: mov    rdi,rbp
    0x26d931c: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d9321: lea    rdx,[rsp+0x18]
    0x26d9326: mov    rdi,rbx
    0x26d9329: mov    esi,eax
    0x26d932b: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d9330: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26d9335: mov    QWORD PTR [rsp+0x30],rax
    0x26d933a: lea    rbx,[rsp+0x18]
    0x26d933f: mov    rdi,rbx
    0x26d9342: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d9347: mov    rbp,rax
    0x26d934a: mov    rdi,rbx
    0x26d934d: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d9352: cmp    rbp,rax
    0x26d9355: je     26d9457
    0x26d935b: mov    QWORD PTR [rsp+0x10],r15
    0x26d9360: mov    rdi,r12
    0x26d9363: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d9368: mov    esi,DWORD PTR [rbp+0x0]
    0x26d936b: mov    rdi,rax
    0x26d936e: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d9373: mov    r14,rax
    0x26d9376: test   r14,r14
    0x26d9379: je     26d9440
    0x26d937f: mov    rdi,r14
    0x26d9382: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d9387: test   al,al
    0x26d9389: jne    26d9440
    0x26d938f: call   1ec17a0 <GameCore::Definitions::GetUnit_XP2Definitions()@plt>
    0x26d9394: mov    rbx,rax
    0x26d9397: mov    rdi,r14
    0x26d939a: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26d939f: mov    rdi,rax
    0x26d93a2: call   1ebfc00 <GameCore::Definition::Unit::GetTypeHash() const@plt>
    0x26d93a7: mov    rdi,rbx
    0x26d93aa: mov    esi,eax
    0x26d93ac: call   1e53c00 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit_XP2>::Find(unsigned int) const@plt>
    0x26d93b1: mov    r15,rax
    0x26d93b4: cmp    QWORD PTR [rsp+0x8],0x0
    0x26d93ba: je     26d93fd
    0x26d93bc: mov    rdi,r14
    0x26d93bf: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d93c4: test   rax,rax
    0x26d93c7: je     26d93fd
    0x26d93c9: mov    rdi,r14
    0x26d93cc: call   1ee7ab0 <GameCore::Unit::Instance::GetAiPlanner() const@plt>
    0x26d93d1: mov    r13,rax
    0x26d93d4: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d93d9: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26d93de: mov    edx,0x1
    0x26d93e3: mov    ecx,0x1
    0x26d93e8: xor    r8d,r8d
    0x26d93eb: xor    r9d,r9d
    0x26d93ee: mov    rdi,r13
    0x26d93f1: mov    rsi,rax
    0x26d93f4: call   1f246d0 <GameCore::AI::Planning::Instance::CanReach(GameCore::PlotCoord const&, unsigned int, bool, unsigned int, GameCore::PlotCoord*) const@plt>
    0x26d93f9: test   al,al
    0x26d93fb: je     26d9440
    0x26d93fd: mov    rdi,r14
    0x26d9400: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x26d9405: mov    rdi,QWORD PTR [rsp+0x30]
    0x26d940a: mov    esi,eax
    0x26d940c: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26d9411: mov    rdi,rax
    0x26d9414: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x26d9419: test   al,al
    0x26d941b: jne    26d9477
    0x26d941d: test   r15,r15
    0x26d9420: je     26d9440
    0x26d9422: mov    rdi,r15
    0x26d9425: call   1f81d40 <GameCore::Definition::Unit_XP2::IsCanCauseDisasters() const@plt>
    0x26d942a: cmp    QWORD PTR [rsp+0x8],0x0
    0x26d9430: je     26d9440
    0x26d9432: test   al,al
    0x26d9434: jne    26d948e
    0x26d9436: cs nop WORD PTR [rax+rax*1+0x0]
    0x26d9440: add    rbp,0x4
    0x26d9444: lea    rdi,[rsp+0x18]
    0x26d9449: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d944e: cmp    rbp,rax
    0x26d9451: jne    26d9360
    0x26d9457: mov    ebx,0x3
    0x26d945c: lea    rdi,[rsp+0x18]
    0x26d9461: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9466: mov    eax,ebx
    0x26d9468: add    rsp,0x38
    0x26d946c: pop    rbx
    0x26d946d: pop    r12
    0x26d946f: pop    r13
    0x26d9471: pop    r14
    0x26d9473: pop    r15
    0x26d9475: pop    rbp
    0x26d9476: ret
    0x26d9477: mov    rdi,r14
    0x26d947a: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d947f: mov    rcx,QWORD PTR [rsp+0x10]
    0x26d9484: mov    DWORD PTR [rcx+0x10],eax
    0x26d9487: mov    ebx,0x1
    0x26d948c: jmp    26d945c
    0x26d948e: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d9493: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26d9498: cmp    eax,0xffffffff
    0x26d949b: mov    rbx,QWORD PTR [rsp+0x10]
    0x26d94a0: je     26d94b4
    0x26d94a2: mov    rdi,r14
    0x26d94a5: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d94aa: mov    DWORD PTR [rbx+0x10],eax
    0x26d94ad: mov    ebx,0x1
    0x26d94b2: jmp    26d945c
    0x26d94b4: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d94b9: mov    r13,rax
    0x26d94bc: mov    ebx,0x3
    0x26d94c1: call   1dfe290 <GameCore::Unit::Operations::XP3::SacrificeUnit::GetOperationType()@plt>
    0x26d94c6: mov    rdi,r14
    0x26d94c9: mov    esi,eax
    0x26d94cb: call   1e88eb0 <GameCore::Unit::Instance::IsOperationDisabled(GameCore::UnitOperationTypes) const@plt>
    0x26d94d0: test   al,al
    0x26d94d2: jne    26d945c
    0x26d94d4: lea    rdi,[rsp+0x18]
    0x26d94d9: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d94de: cmp    eax,0x2
    0x26d94e1: jb     26d945c
    0x26d94e7: lea    rbx,[rsp+0x18]
    0x26d94ec: mov    rdi,rbx
    0x26d94ef: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d94f4: mov    r15,rax
    0x26d94f7: mov    rdi,rbx
    0x26d94fa: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d94ff: cmp    r15,rax
    0x26d9502: je     26d957f
    0x26d9504: mov    QWORD PTR [rsp+0x8],r13
    0x26d9509: lea    r13,[rsp+0x18]
    0x26d950e: cmp    rbp,r15
    0x26d9511: je     26d956e
    0x26d9513: mov    rdi,r12
    0x26d9516: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d951b: mov    esi,DWORD PTR [r15]
    0x26d951e: mov    rdi,rax
    0x26d9521: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d9526: mov    rbx,rax
    0x26d9529: test   rbx,rbx
    0x26d952c: je     26d956e
    0x26d952e: mov    rdi,rbx
    0x26d9531: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d9536: test   al,al
    0x26d9538: jne    26d956e
    0x26d953a: mov    rdi,rbx
    0x26d953d: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x26d9542: test   al,al
    0x26d9544: je     26d956e
    0x26d9546: mov    rdi,rbx
    0x26d9549: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d954e: mov    rbx,rax
    0x26d9551: mov    rdi,r14
    0x26d9554: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d9559: mov    rdi,QWORD PTR [rsp+0x8]
    0x26d955e: mov    rsi,rbx
    0x26d9561: mov    rdx,rax
    0x26d9564: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26d9569: cmp    eax,0x1
    0x26d956c: jle    26d9589
    0x26d956e: add    r15,0x4
    0x26d9572: mov    rdi,r13
    0x26d9575: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d957a: cmp    r15,rax
    0x26d957d: jne    26d950e
    0x26d957f: mov    ebx,0x2
    0x26d9584: jmp    26d945c
    0x26d9589: mov    rdi,r14
    0x26d958c: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26d9591: mov    rcx,QWORD PTR [rsp+0x10]
    0x26d9596: jmp    26d9484
    0x26d959b: jmp    26d95ad
    0x26d959d: jmp    26d95ad
    0x26d959f: jmp    26d95ad
    0x26d95a1: jmp    26d95ad
    0x26d95a3: jmp    26d95ad
    0x26d95a5: jmp    26d95ad
    0x26d95a7: jmp    26d95ad
    0x26d95a9: jmp    26d95ad
    0x26d95ab: jmp    26d95ad
    0x26d95ad: mov    rbx,rax
    0x26d95b0: lea    rdi,[rsp+0x18]
    0x26d95b5: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d95ba: mov    rdi,rbx
    0x26d95bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d9280);
}

// XP2 pending 0x26d95d0
const char * SettleActionNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d95d0: push   rbp
    0x26d95d1: push   r14
    0x26d95d3: push   rbx
    0x26d95d4: mov    rbx,rcx
    0x26d95d7: mov    ebp,esi
    0x26d95d9: mov    r14,rdi
    0x26d95dc: lea    rsi,[rip+0x72376f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d95e3: mov    rdi,rbx
    0x26d95e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d95eb: cmp    ebp,0x3
    0x26d95ee: je     26d9606
    0x26d95f0: cmp    DWORD PTR [r14+0x10],0xffffffff
    0x26d95f5: je     26d9606
    0x26d95f7: lea    rsi,[rip+0x82b918]        # 2f04f16 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x56>
    0x26d95fe: mov    rdi,rbx
    0x26d9601: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d9606: mov    rdi,rbx
    0x26d9609: pop    rbx
    0x26d960a: pop    r14
    0x26d960c: pop    rbp
    0x26d960d: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d95d0);
}

// XP2 pending 0x26d9620
void SettleActionNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26d9620: push   rbp
    0x26d9621: push   r15
    0x26d9623: push   r14
    0x26d9625: push   r13
    0x26d9627: push   r12
    0x26d9629: push   rbx
    0x26d962a: sub    rsp,0x58
    0x26d962e: mov    r13,rcx
    0x26d9631: mov    rbx,rsi
    0x26d9634: mov    r15,rdi
    0x26d9637: mov    rdi,rbx
    0x26d963a: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26d963f: mov    rbp,rax
    0x26d9642: mov    rdi,r13
    0x26d9645: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26d964a: test   al,al
    0x26d964c: jne    26d9736
    0x26d9652: cmp    DWORD PTR [r15+0x10],0xffffffff
    0x26d9657: je     26d9736
    0x26d965d: mov    rdi,r13
    0x26d9660: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d9665: mov    esi,DWORD PTR [r15+0x10]
    0x26d9669: mov    rdi,rax
    0x26d966c: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d9671: mov    r14,rax
    0x26d9674: test   r14,r14
    0x26d9677: je     26d9736
    0x26d967d: mov    rdi,r14
    0x26d9680: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d9685: test   al,al
    0x26d9687: jne    26d9736
    0x26d968d: mov    rdi,r14
    0x26d9690: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26d9695: mov    rdi,rax
    0x26d9698: call   1f7c3a0 <GameCore::Definition::Unit::IsFoundCity() const@plt>
    0x26d969d: test   al,al
    0x26d969f: je     26d96e1
    0x26d96a1: lea    rdi,[rsp+0x8]
    0x26d96a6: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d96ab: lea    rdi,[rsp+0x50]
    0x26d96b0: mov    rsi,r14
    0x26d96b3: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x26d96b8: lea    rdi,[rsp+0x50]
    0x26d96bd: lea    rsi,[rsp+0x8]
    0x26d96c2: call   1ee1e60 <GameCore::Unit::Operations::FoundCity::MakeRequest(GameCore::Player::UnitID, GameCore::Unit::Operations::Request*)@plt>
    0x26d96c7: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d96cc: mov    rbp,QWORD PTR [rax]
    0x26d96cf: lea    rdx,[rsp+0x8]
    0x26d96d4: xor    ecx,ecx
    0x26d96d6: mov    rdi,rax
    0x26d96d9: mov    rsi,r14
    0x26d96dc: call   QWORD PTR [rbp+0x68]
    0x26d96df: jmp    26d972c
    0x26d96e1: mov    rdi,rbp
    0x26d96e4: call   1ec51a0 <GameCore::AI::Operation::Operation::GetEnemyPlayer() const@plt>
    0x26d96e9: cmp    eax,0xffffffff
    0x26d96ec: je     26d9745
    0x26d96ee: lea    rdi,[rsp+0x8]
    0x26d96f3: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d96f8: lea    rdi,[rsp+0x48]
    0x26d96fd: mov    rsi,r14
    0x26d9700: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x26d9705: lea    rdi,[rsp+0x48]
    0x26d970a: lea    rsi,[rsp+0x8]
    0x26d970f: call   1f91440 <GameCore::Unit::Operations::XP3::CauseDisaster::MakeRequest(GameCore::Player::UnitID, GameCore::Unit::Operations::Request*)@plt>
    0x26d9714: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d9719: mov    rbp,QWORD PTR [rax]
    0x26d971c: lea    rdx,[rsp+0x8]
    0x26d9721: xor    ecx,ecx
    0x26d9723: mov    rdi,rax
    0x26d9726: mov    rsi,r14
    0x26d9729: call   QWORD PTR [rbp+0x68]
    0x26d972c: lea    rdi,[rsp+0x8]
    0x26d9731: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d9736: add    rsp,0x58
    0x26d973a: pop    rbx
    0x26d973b: pop    r12
    0x26d973d: pop    r13
    0x26d973f: pop    r14
    0x26d9741: pop    r15
    0x26d9743: pop    rbp
    0x26d9744: ret
    0x26d9745: lea    rdi,[rsp+0x30]
    0x26d974a: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d974f: mov    rdi,r13
    0x26d9752: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26d9757: mov    rbp,rax
    0x26d975a: mov    rdi,rbx
    0x26d975d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d9762: lea    rdx,[rsp+0x30]
    0x26d9767: mov    rdi,rbp
    0x26d976a: mov    esi,eax
    0x26d976c: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d9771: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d9776: mov    QWORD PTR [rsp+0x28],rax
    0x26d977b: lea    rbp,[rsp+0x30]
    0x26d9780: mov    rdi,rbp
    0x26d9783: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d9788: mov    rbx,rax
    0x26d978b: mov    rdi,rbp
    0x26d978e: jmp    26d9799
    0x26d9790: add    rbx,0x4
    0x26d9794: lea    rdi,[rsp+0x30]
    0x26d9799: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d979e: cmp    rbx,rax
    0x26d97a1: je     26d984a
    0x26d97a7: mov    eax,DWORD PTR [rbx]
    0x26d97a9: cmp    eax,DWORD PTR [r15+0x10]
    0x26d97ad: je     26d9790
    0x26d97af: mov    rdi,r13
    0x26d97b2: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d97b7: mov    esi,DWORD PTR [rbx]
    0x26d97b9: mov    rdi,rax
    0x26d97bc: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d97c1: mov    r12,rax
    0x26d97c4: test   r12,r12
    0x26d97c7: je     26d9790
    0x26d97c9: mov    rdi,r12
    0x26d97cc: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26d97d1: test   al,al
    0x26d97d3: jne    26d9790
    0x26d97d5: mov    rdi,r12
    0x26d97d8: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x26d97dd: test   al,al
    0x26d97df: je     26d9790
    0x26d97e1: mov    rdi,r12
    0x26d97e4: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d97e9: mov    rbp,rax
    0x26d97ec: mov    rdi,r14
    0x26d97ef: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d97f4: mov    rdi,QWORD PTR [rsp+0x28]
    0x26d97f9: mov    rsi,rbp
    0x26d97fc: mov    rdx,rax
    0x26d97ff: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26d9804: cmp    eax,0x1
    0x26d9807: jg     26d9790
    0x26d9809: lea    rdi,[rsp+0x8]
    0x26d980e: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26d9813: mov    rdi,r12
    0x26d9816: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26d981b: lea    rsi,[rsp+0x8]
    0x26d9820: mov    rdi,rax
    0x26d9823: call   1fb5260 <GameCore::Unit::Operations::XP3::SacrificeUnit::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26d9828: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26d982d: mov    rbp,QWORD PTR [rax]
    0x26d9830: lea    rdx,[rsp+0x8]
    0x26d9835: xor    ecx,ecx
    0x26d9837: mov    rdi,rax
    0x26d983a: mov    rsi,r14
    0x26d983d: call   QWORD PTR [rbp+0x68]
    0x26d9840: lea    rdi,[rsp+0x8]
    0x26d9845: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d984a: lea    rdi,[rsp+0x30]
    0x26d984f: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9854: jmp    26d9736
    0x26d9859: jmp    26d9885
    0x26d985b: mov    rbx,rax
    0x26d985e: lea    rdi,[rsp+0x8]
    0x26d9863: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d9868: jmp    26d9888
    0x26d986a: jmp    26d9885
    0x26d986c: jmp    26d9885
    0x26d986e: jmp    26d9870
    0x26d9870: mov    rbx,rax
    0x26d9873: lea    rdi,[rsp+0x8]
    0x26d9878: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26d987d: mov    rdi,rbx
    0x26d9880: call   1f76d40 <_Unwind_Resume@plt>
    0x26d9885: mov    rbx,rax
    0x26d9888: lea    rdi,[rsp+0x30]
    0x26d988d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d9892: mov    rdi,rbx
    0x26d9895: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d9620);
}

} // namespace xp2::GameCore::AI::BehaviorTree
