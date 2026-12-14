#include "xp2/GameCore/AI/BehaviorTree/OperationAirstrikeCityNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26f54e0
GameCore::AI::BehaviorTree::ACTION_STATE OperationAirstrikeCityNode::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f54e0: push   rbp
    0x26f54e1: push   r14
    0x26f54e3: push   rbx
    0x26f54e4: sub    rsp,0x10
    0x26f54e8: mov    rdi,rdx
    0x26f54eb: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f54f0: mov    rbp,rax
    0x26f54f3: mov    rdi,rbp
    0x26f54f6: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f54fb: mov    ebx,0x1
    0x26f5500: test   al,al
    0x26f5502: jne    26f5580
    0x26f5504: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f5509: mov    rbx,rax
    0x26f550c: mov    rax,QWORD PTR [rbx]
    0x26f550f: mov    r14,QWORD PTR [rax+0x78]
    0x26f5513: mov    rdi,rbp
    0x26f5516: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f551b: mov    rdi,rbx
    0x26f551e: mov    rsi,rax
    0x26f5521: call   r14
    0x26f5524: mov    rbx,rax
    0x26f5527: mov    rax,QWORD PTR [rbx]
    0x26f552a: mov    rdi,rbx
    0x26f552d: call   QWORD PTR [rax+0x38]
    0x26f5530: mov    rdi,rax
    0x26f5533: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26f5538: mov    ebp,eax
    0x26f553a: mov    rdi,rbx
    0x26f553d: call   1fb8a80 <GameCore::Map::Plot::Instance::IsCity() const@plt>
    0x26f5542: test   al,al
    0x26f5544: jne    26f557b
    0x26f5546: mov    ebx,0x3
    0x26f554b: cmp    ebp,0xffffffff
    0x26f554e: je     26f5580
    0x26f5550: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26f5555: mov    rdi,rax
    0x26f5558: mov    esi,ebp
    0x26f555a: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26f555f: lea    rbp,[rsp+0x8]
    0x26f5564: mov    rdi,rbp
    0x26f5567: mov    rsi,rax
    0x26f556a: call   1e3e270 <GameCore::Definition::District::IsZOC() const@plt>
    0x26f556f: mov    rdi,rbp
    0x26f5572: call   1f54f20 <GameCore::Optional<bool>::operator!() const@plt>
    0x26f5577: test   al,al
    0x26f5579: jne    26f5580
    0x26f557b: mov    ebx,0x1
    0x26f5580: mov    eax,ebx
    0x26f5582: add    rsp,0x10
    0x26f5586: pop    rbx
    0x26f5587: pop    r14
    0x26f5589: pop    rbp
    0x26f558a: ret
    */
    xp2::unimplemented(0x26f54e0);
}

// XP2 pending 0x26f5590
const char * OperationAirstrikeCityNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f5590: push   rbx
    0x26f5591: mov    rbx,rcx
    0x26f5594: mov    edx,DWORD PTR [rdi+0x50]
    0x26f5597: test   edx,edx
    0x26f5599: je     26f55ac
    0x26f559b: lea    rsi,[rip+0x810f84]        # 2f06526 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x446>
    0x26f55a2: xor    eax,eax
    0x26f55a4: mov    rdi,rbx
    0x26f55a7: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26f55ac: mov    rdi,rbx
    0x26f55af: pop    rbx
    0x26f55b0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26f5590);
}

// XP2 pending 0x26f55c0
void OperationAirstrikeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26f55c0: push   rbp
    0x26f55c1: push   r15
    0x26f55c3: push   r14
    0x26f55c5: push   r13
    0x26f55c7: push   r12
    0x26f55c9: push   rbx
    0x26f55ca: sub    rsp,0x108
    0x26f55d1: mov    r13,rcx
    0x26f55d4: mov    r12,rsi
    0x26f55d7: mov    rbp,rdi
    0x26f55da: mov    rdi,r12
    0x26f55dd: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f55e2: mov    rbx,rax
    0x26f55e5: test   rbx,rbx
    0x26f55e8: je     26f55fe
    0x26f55ea: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f55ef: mov    r14,rax
    0x26f55f2: mov    rdi,r13
    0x26f55f5: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26f55fa: test   al,al
    0x26f55fc: je     26f5610
    0x26f55fe: add    rsp,0x108
    0x26f5605: pop    rbx
    0x26f5606: pop    r12
    0x26f5608: pop    r13
    0x26f560a: pop    r14
    0x26f560c: pop    r15
    0x26f560e: pop    rbp
    0x26f560f: ret
    0x26f5610: mov    QWORD PTR [rsp],rbp
    0x26f5614: mov    QWORD PTR [rsp+0x58],r14
    0x26f5619: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x26f561e: mov    rcx,QWORD PTR [rax]
    0x26f5621: mov    esi,0x52137a3f
    0x26f5626: mov    rdi,rax
    0x26f5629: call   QWORD PTR [rcx+0x48]
    0x26f562c: mov    QWORD PTR [rsp+0x50],rax
    0x26f5631: lea    r14,[rsp+0xa8]
    0x26f5639: mov    rdi,r14
    0x26f563c: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f5641: mov    esi,0xa
    0x26f5646: mov    rdi,r14
    0x26f5649: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26f564e: mov    rdi,rbx
    0x26f5651: call   1e00fd0 <GameCore::AI::Operation::Operation::begin() const@plt>
    0x26f5656: mov    r15,rax
    0x26f5659: mov    QWORD PTR [rsp+0x8],rbx
    0x26f565e: mov    rdi,rbx
    0x26f5661: call   1f57870 <GameCore::AI::Operation::Operation::end() const@plt>
    0x26f5666: cmp    r15,rax
    0x26f5669: mov    QWORD PTR [rsp+0x70],r12
    0x26f566e: je     26f5821
    0x26f5674: lea    r14,[rsp+0x30]
    0x26f5679: mov    r12,rax
    0x26f567c: mov    rdi,r15
    0x26f567f: call   1e68370 <GameCore::AI::Operation::OperationTeam::begin() const@plt>
    0x26f5684: mov    rbx,rax
    0x26f5687: mov    rdi,r15
    0x26f568a: call   1e05da0 <GameCore::AI::Operation::OperationTeam::end() const@plt>
    0x26f568f: mov    rbp,rax
    0x26f5692: cmp    rbx,rbp
    0x26f5695: je     26f5719
    0x26f569b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f56a0: mov    rdi,r13
    0x26f56a3: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26f56a8: mov    esi,DWORD PTR [rbx]
    0x26f56aa: mov    rdi,rax
    0x26f56ad: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26f56b2: mov    QWORD PTR [rsp+0x30],rax
    0x26f56b7: test   rax,rax
    0x26f56ba: je     26f5710
    0x26f56bc: mov    rdi,rax
    0x26f56bf: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f56c4: cmp    eax,0x1
    0x26f56c7: jne    26f5710
    0x26f56c9: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f56ce: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f56d3: test   eax,eax
    0x26f56d5: jle    26f5710
    0x26f56d7: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f56dc: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f56e1: test   al,al
    0x26f56e3: jne    26f5710
    0x26f56e5: mov    rdi,QWORD PTR [rsp+0x30]
    0x26f56ea: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f56ef: test   al,al
    0x26f56f1: je     26f5710
    0x26f56f3: lea    rdi,[rsp+0xa8]
    0x26f56fb: mov    rsi,r14
    0x26f56fe: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x26f5703: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26f5710: add    rbx,0x4
    0x26f5714: cmp    rbp,rbx
    0x26f5717: jne    26f56a0
    0x26f5719: mov    rbp,r13
    0x26f571c: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5721: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f5726: mov    r13,rax
    0x26f5729: mov    rdi,rbp
    0x26f572c: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x26f5731: mov    rbx,rax
    0x26f5734: mov    rdi,rbx
    0x26f5737: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x26f573c: mov    QWORD PTR [rsp+0x30],rax
    0x26f5741: mov    rdi,rbx
    0x26f5744: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x26f5749: mov    QWORD PTR [rsp+0x10],rax
    0x26f574e: jmp    26f5758
    0x26f5750: mov    rdi,r14
    0x26f5753: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x26f5758: mov    rdi,r14
    0x26f575b: lea    rsi,[rsp+0x10]
    0x26f5760: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x26f5765: test   al,al
    0x26f5767: je     26f5806
    0x26f576d: mov    rdi,r14
    0x26f5770: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x26f5775: mov    rbx,rax
    0x26f5778: mov    rdi,rbx
    0x26f577b: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x26f5780: cmp    eax,0xffffffff
    0x26f5783: jne    26f5750
    0x26f5785: mov    rdi,rbx
    0x26f5788: call   1f59500 <GameCore::Unit::CInstance::GetDomain() const@plt>
    0x26f578d: cmp    eax,0x1
    0x26f5790: jne    26f5750
    0x26f5792: mov    rdi,rbx
    0x26f5795: call   1e93350 <GameCore::Unit::Instance::GetBombardCombat() const@plt>
    0x26f579a: test   eax,eax
    0x26f579c: jle    26f5750
    0x26f579e: mov    rdi,rbx
    0x26f57a1: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26f57a6: test   al,al
    0x26f57a8: jne    26f5750
    0x26f57aa: mov    rdi,rbx
    0x26f57ad: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f57b2: test   al,al
    0x26f57b4: je     26f5750
    0x26f57b6: mov    rdi,rbx
    0x26f57b9: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f57be: mov    rdi,QWORD PTR [rsp+0x58]
    0x26f57c3: mov    rsi,rax
    0x26f57c6: mov    rdx,r13
    0x26f57c9: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f57ce: mov    DWORD PTR [rsp+0x68],eax
    0x26f57d2: mov    rdi,rbx
    0x26f57d5: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f57da: cmp    DWORD PTR [rsp+0x68],eax
    0x26f57de: jg     26f5750
    0x26f57e4: mov    QWORD PTR [rsp+0x80],rbx
    0x26f57ec: lea    rdi,[rsp+0xa8]
    0x26f57f4: lea    rsi,[rsp+0x80]
    0x26f57fc: call   1f56bb0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance*&&)@plt>
    0x26f5801: jmp    26f5750
    0x26f5806: add    r15,0x118
    0x26f580d: mov    rax,r12
    0x26f5810: cmp    r15,rax
    0x26f5813: mov    r13,rbp
    0x26f5816: mov    r12,QWORD PTR [rsp+0x70]
    0x26f581b: jne    26f5679
    0x26f5821: lea    rdi,[rsp+0xa8]
    0x26f5829: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26f582e: test   eax,eax
    0x26f5830: je     26f5f33
    0x26f5836: lea    rdi,[rsp+0x80]
    0x26f583e: call   1e80540 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26f5843: mov    rbp,QWORD PTR [rsp]
    0x26f5847: mov    DWORD PTR [rsp+0x30],0xffffffff
    0x26f584f: lea    rdi,[rsp+0x80]
    0x26f5857: lea    rdx,[rsp+0x30]
    0x26f585c: mov    esi,0x3
    0x26f5861: call   1eafea0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, GameCore::AI::AiTargetType const&)@plt>
    0x26f5866: mov    r14,QWORD PTR [rsp+0x8]
    0x26f586b: mov    r15,QWORD PTR [rsp+0x58]
    0x26f5870: mov    rdi,rbp
    0x26f5873: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f5878: test   rax,rax
    0x26f587b: je     26f58c4
    0x26f587d: mov    DWORD PTR [rsp+0x30],0x0
    0x26f5885: mov    DWORD PTR [rsp+0x10],0x2
    0x26f588d: mov    rdi,rbp
    0x26f5890: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f5895: mov    eax,DWORD PTR [rax]
    0x26f5897: lea    ecx,[rax-0x1]
    0x26f589a: cmp    eax,0x3
    0x26f589d: cmovge ecx,DWORD PTR [rsp+0x10]
    0x26f58a2: test   ecx,ecx
    0x26f58a4: cmovle ecx,DWORD PTR [rsp+0x30]
    0x26f58a9: mov    rax,QWORD PTR [rip+0x14110f8]        # 3b069a8 <GameCore::AI::TARGET_ENEMY_IMPROVEMENT-0xf9f20>
    0x26f58b0: mov    ebx,DWORD PTR [rax]
    0x26f58b2: movsxd rsi,ecx
    0x26f58b5: lea    rdi,[rsp+0x80]
    0x26f58bd: call   1eeffc0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f58c2: mov    DWORD PTR [rax],ebx
    0x26f58c4: lea    rbx,[rbp+0x10]
    0x26f58c8: mov    rdi,rbx
    0x26f58cb: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f58d0: test   rax,rax
    0x26f58d3: je     26f591c
    0x26f58d5: mov    DWORD PTR [rsp+0x30],0x0
    0x26f58dd: mov    DWORD PTR [rsp+0x10],0x2
    0x26f58e5: mov    rdi,rbx
    0x26f58e8: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f58ed: mov    eax,DWORD PTR [rax]
    0x26f58ef: lea    ecx,[rax-0x1]
    0x26f58f2: cmp    eax,0x3
    0x26f58f5: cmovge ecx,DWORD PTR [rsp+0x10]
    0x26f58fa: test   ecx,ecx
    0x26f58fc: cmovle ecx,DWORD PTR [rsp+0x30]
    0x26f5901: mov    rax,QWORD PTR [rip+0x141e810]        # 3b14118 <GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT-0xec784>
    0x26f5908: mov    ebx,DWORD PTR [rax]
    0x26f590a: movsxd rsi,ecx
    0x26f590d: lea    rdi,[rsp+0x80]
    0x26f5915: call   1eeffc0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f591a: mov    DWORD PTR [rax],ebx
    0x26f591c: add    rbp,0x20
    0x26f5920: mov    rdi,rbp
    0x26f5923: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f5928: test   rax,rax
    0x26f592b: je     26f5974
    0x26f592d: mov    DWORD PTR [rsp+0x30],0x0
    0x26f5935: mov    DWORD PTR [rsp+0x10],0x2
    0x26f593d: mov    rdi,rbp
    0x26f5940: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f5945: mov    eax,DWORD PTR [rax]
    0x26f5947: lea    ecx,[rax-0x1]
    0x26f594a: cmp    eax,0x3
    0x26f594d: cmovge ecx,DWORD PTR [rsp+0x10]
    0x26f5952: test   ecx,ecx
    0x26f5954: cmovle ecx,DWORD PTR [rsp+0x30]
    0x26f5959: mov    rax,QWORD PTR [rip+0x1415408]        # 3b0ad68 <GameCore::AI::TARGET_ENEMY_PASSIVE_DISTRICT-0xf5b38>
    0x26f5960: mov    ebx,DWORD PTR [rax]
    0x26f5962: movsxd rsi,ecx
    0x26f5965: lea    rdi,[rsp+0x80]
    0x26f596d: call   1eeffc0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x26f5972: mov    DWORD PTR [rax],ebx
    0x26f5974: mov    rdi,r14
    0x26f5977: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f597c: mov    r14,rax
    0x26f597f: mov    QWORD PTR [rsp+0x68],r13
    0x26f5984: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f5989: mov    rdi,rax
    0x26f598c: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x26f5991: mov    DWORD PTR [rsp+0x7c],eax
    0x26f5995: lea    rbx,[rsp+0x80]
    0x26f599d: mov    rdi,rbx
    0x26f59a0: call   1fb5c50 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f59a5: mov    r13,rax
    0x26f59a8: mov    rdi,rbx
    0x26f59ab: call   1e59150 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f59b0: mov    rbp,rax
    0x26f59b3: cmp    r13,rbp
    0x26f59b6: je     26f5c21
    0x26f59bc: lea    r12,[rsp+0xf8]
    0x26f59c4: mov    QWORD PTR [rsp+0xe0],r14
    0x26f59cc: mov    QWORD PTR [rsp+0xd8],rbp
    0x26f59d4: cmp    DWORD PTR [r13+0x0],0xffffffff
    0x26f59d9: je     26f5c14
    0x26f59df: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f59e4: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x26f59e9: mov    rdi,rax
    0x26f59ec: call   1f7cf30 <GameCore::AI::Targets::GetTargetList() const@plt>
    0x26f59f1: mov    rbx,rax
    0x26f59f4: mov    QWORD PTR [rsp+0xf0],r15
    0x26f59fc: mov    rdi,r12
    0x26f59ff: mov    rsi,r14
    0x26f5a02: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f5a07: mov    eax,DWORD PTR [r13+0x0]
    0x26f5a0b: mov    DWORD PTR [rsp+0x100],eax
    0x26f5a12: mov    DWORD PTR [rsp+0x104],0x3
    0x26f5a1d: lea    rdi,[rsp+0x30]
    0x26f5a22: mov    rsi,rbx
    0x26f5a25: lea    rdx,[rsp+0xf0]
    0x26f5a2d: call   26f6200 <GameCore::AI::TargetList GameCore::AI::TargetList::Filter<GameCore::AI::BehaviorTree::OperationAirstrikeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1>(GameCore::AI::BehaviorTree::OperationAirstrikeCityNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_1) const>
    0x26f5a32: lea    rbx,[rsp+0x30]
    0x26f5a37: mov    rdi,rbx
    0x26f5a3a: call   1f71bf0 <GameCore::AI::TargetList::begin()@plt>
    0x26f5a3f: mov    r12,rax
    0x26f5a42: mov    rdi,rbx
    0x26f5a45: call   1f72130 <GameCore::AI::TargetList::end()@plt>
    0x26f5a4a: cmp    r12,rax
    0x26f5a4d: mov    QWORD PTR [rsp+0x98],rax
    0x26f5a55: je     26f5bf2
    0x26f5a5b: lea    rbx,[rsp+0xa8]
    0x26f5a63: mov    rdi,rbx
    0x26f5a66: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f5a6b: mov    r14,rax
    0x26f5a6e: mov    rdi,rbx
    0x26f5a71: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f5a76: mov    rbp,rax
    0x26f5a79: cmp    r14,rbp
    0x26f5a7c: je     26f5bdd
    0x26f5a82: lea    rax,[r12+0x4]
    0x26f5a87: mov    QWORD PTR [rsp],rax
    0x26f5a8b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26f5a90: mov    rdi,QWORD PTR [r14]
    0x26f5a93: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f5a98: test   al,al
    0x26f5a9a: je     26f5bd0
    0x26f5aa0: mov    rdi,QWORD PTR [r14]
    0x26f5aa3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5aa8: mov    rdi,r15
    0x26f5aab: mov    rsi,rax
    0x26f5aae: mov    rdx,QWORD PTR [rsp]
    0x26f5ab2: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f5ab7: mov    ebx,eax
    0x26f5ab9: mov    rdi,QWORD PTR [r14]
    0x26f5abc: call   1ec2d60 <GameCore::Unit::Instance::GetRange() const@plt>
    0x26f5ac1: cmp    ebx,eax
    0x26f5ac3: jg     26f5bd0
    0x26f5ac9: lea    rbx,[rsp+0x10]
    0x26f5ace: mov    rdi,rbx
    0x26f5ad1: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f5ad6: mov    rdi,QWORD PTR [rsp]
    0x26f5ada: mov    rsi,rbx
    0x26f5add: call   1e48210 <GameCore::Unit::Operations::AirAttack::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26f5ae2: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f5ae7: mov    rbx,QWORD PTR [rax]
    0x26f5aea: mov    rsi,QWORD PTR [r14]
    0x26f5aed: xor    ecx,ecx
    0x26f5aef: mov    rdi,rax
    0x26f5af2: lea    rdx,[rsp+0x10]
    0x26f5af7: call   QWORD PTR [rbx+0x68]
    0x26f5afa: cmp    QWORD PTR [rsp+0x50],0x0
    0x26f5b00: je     26f5bbd
    0x26f5b06: mov    rax,QWORD PTR [rsp+0x50]
    0x26f5b0b: mov    rax,QWORD PTR [rax]
    0x26f5b0e: mov    rax,QWORD PTR [rax+0x10]
    0x26f5b12: mov    QWORD PTR [rsp+0xd0],rax
    0x26f5b1a: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f5b1f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f5b24: mov    DWORD PTR [rsp+0xa4],eax
    0x26f5b2b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5b30: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f5b35: mov    rdi,rax
    0x26f5b38: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f5b3d: mov    QWORD PTR [rsp+0xc8],rax
    0x26f5b45: mov    rdi,QWORD PTR [r14]
    0x26f5b48: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f5b4d: mov    rdi,rax
    0x26f5b50: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f5b55: mov    r15,rax
    0x26f5b58: mov    rdi,QWORD PTR [r14]
    0x26f5b5b: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5b60: mov    ebx,DWORD PTR [rax]
    0x26f5b62: mov    rdi,QWORD PTR [r14]
    0x26f5b65: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5b6a: mov    eax,DWORD PTR [rax+0x4]
    0x26f5b6d: mov    QWORD PTR [rsp+0xc0],rax
    0x26f5b75: mov    r11d,DWORD PTR [r12+0x4]
    0x26f5b7a: mov    r10d,DWORD PTR [r12+0x8]
    0x26f5b7f: mov    eax,0x0
    0x26f5b84: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f5b89: lea    rsi,[rip+0x8109a2]        # 2f06532 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x452>
    0x26f5b90: mov    edx,DWORD PTR [rsp+0x7c]
    0x26f5b94: mov    ecx,DWORD PTR [rsp+0xa4]
    0x26f5b9b: mov    r8,QWORD PTR [rsp+0xc8]
    0x26f5ba3: mov    r9,r15
    0x26f5ba6: push   r10
    0x26f5ba8: push   r11
    0x26f5baa: push   QWORD PTR [rsp+0xd0]
    0x26f5bb1: push   rbx
    0x26f5bb2: call   QWORD PTR [rsp+0xf0]
    0x26f5bb9: add    rsp,0x20
    0x26f5bbd: lea    rdi,[rsp+0x10]
    0x26f5bc2: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f5bc7: mov    r15,QWORD PTR [rsp+0x58]
    0x26f5bcc: nop    DWORD PTR [rax+0x0]
    0x26f5bd0: add    r14,0x8
    0x26f5bd4: cmp    rbp,r14
    0x26f5bd7: jne    26f5a90
    0x26f5bdd: add    r12,0x28
    0x26f5be1: mov    rax,QWORD PTR [rsp+0x98]
    0x26f5be9: cmp    r12,rax
    0x26f5bec: jne    26f5a5b
    0x26f5bf2: lea    rdi,[rsp+0x30]
    0x26f5bf7: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f5bfc: mov    r14,QWORD PTR [rsp+0xe0]
    0x26f5c04: mov    rbp,QWORD PTR [rsp+0xd8]
    0x26f5c0c: lea    r12,[rsp+0xf8]
    0x26f5c14: add    r13,0x4
    0x26f5c18: cmp    r13,rbp
    0x26f5c1b: jne    26f59d4
    0x26f5c21: lea    rbx,[rsp+0xa8]
    0x26f5c29: mov    rdi,rbx
    0x26f5c2c: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26f5c31: mov    r14,rax
    0x26f5c34: mov    rdi,rbx
    0x26f5c37: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26f5c3c: mov    r13,rax
    0x26f5c3f: cmp    r14,r13
    0x26f5c42: je     26f5f21
    0x26f5c48: lea    r12,[rsp+0x30]
    0x26f5c4d: mov    rdi,QWORD PTR [r14]
    0x26f5c50: call   1f16830 <GameCore::Unit::Instance::CanMove() const@plt>
    0x26f5c55: test   al,al
    0x26f5c57: je     26f5f14
    0x26f5c5d: mov    rdi,r12
    0x26f5c60: call   1e1fb00 <eastl::vector<unsigned int, eastl::allocator>::vector()@plt>
    0x26f5c65: mov    esi,0x40
    0x26f5c6a: mov    rdi,r12
    0x26f5c6d: call   1f03690 <eastl::vector<unsigned int, eastl::allocator>::reserve(unsigned int)@plt>
    0x26f5c72: call   1ed6780 <GameCore::Rules::Movement::Get()@plt>
    0x26f5c77: mov    rbx,rax
    0x26f5c7a: mov    rbp,QWORD PTR [r14]
    0x26f5c7d: mov    rdi,rbp
    0x26f5c80: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x26f5c85: mov    rdi,rbx
    0x26f5c88: mov    rsi,rbp
    0x26f5c8b: mov    rdx,rax
    0x26f5c8e: mov    rcx,r12
    0x26f5c91: call   1f1fc70 <GameCore::Rules::Movement::Instance::GetReBaseLocations(GameCore::Unit::Instance const*, GameCore::Map::Plot::Instance const*, eastl::vector<unsigned int, eastl::allocator>&)@plt>
    0x26f5c96: mov    rdi,QWORD PTR [r14]
    0x26f5c99: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5c9e: mov    rbx,rax
    0x26f5ca1: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5ca6: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f5cab: mov    rdi,r15
    0x26f5cae: mov    rsi,rbx
    0x26f5cb1: mov    rdx,rax
    0x26f5cb4: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f5cb9: mov    r12d,eax
    0x26f5cbc: mov    QWORD PTR [rsp],r13
    0x26f5cc0: mov    rdi,QWORD PTR [r14]
    0x26f5cc3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5cc8: lea    rdi,[rsp+0x60]
    0x26f5ccd: mov    rsi,rax
    0x26f5cd0: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f5cd5: lea    rbx,[rsp+0x30]
    0x26f5cda: mov    rdi,rbx
    0x26f5cdd: call   1e275e0 <eastl::vector<unsigned int, eastl::allocator>::begin()@plt>
    0x26f5ce2: mov    rbp,rax
    0x26f5ce5: mov    rdi,rbx
    0x26f5ce8: call   1ef15f0 <eastl::vector<unsigned int, eastl::allocator>::end()@plt>
    0x26f5ced: mov    r13,rax
    0x26f5cf0: cmp    rbp,r13
    0x26f5cf3: mov    r15,QWORD PTR [rsp+0x58]
    0x26f5cf8: je     26f5db8
    0x26f5cfe: mov    rax,QWORD PTR [r15]
    0x26f5d01: mov    esi,DWORD PTR [rbp+0x0]
    0x26f5d04: mov    rdi,r15
    0x26f5d07: call   QWORD PTR [rax+0x48]
    0x26f5d0a: mov    rbx,rax
    0x26f5d0d: lea    rdi,[rsp+0xe8]
    0x26f5d15: mov    rsi,rbx
    0x26f5d18: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f5d1d: mov    rdi,QWORD PTR [r14]
    0x26f5d20: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5d25: lea    rdi,[rsp+0xe8]
    0x26f5d2d: mov    rsi,rax
    0x26f5d30: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f5d35: test   al,al
    0x26f5d37: je     26f5dab
    0x26f5d39: test   r12d,r12d
    0x26f5d3c: js     26f5d6a
    0x26f5d3e: lea    rdi,[rsp+0x10]
    0x26f5d43: mov    rsi,rbx
    0x26f5d46: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f5d4b: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5d50: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f5d55: mov    rdi,r15
    0x26f5d58: lea    rsi,[rsp+0x10]
    0x26f5d5d: mov    rdx,rax
    0x26f5d60: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f5d65: cmp    eax,r12d
    0x26f5d68: jge    26f5dab
    0x26f5d6a: lea    rdi,[rsp+0x10]
    0x26f5d6f: mov    rsi,rbx
    0x26f5d72: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f5d77: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5d7c: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f5d81: mov    rdi,r15
    0x26f5d84: lea    rsi,[rsp+0x10]
    0x26f5d89: mov    rdx,rax
    0x26f5d8c: call   1efc160 <GameCore::Map::IInstance::GetPlotDistance(GameCore::PlotCoord const&, GameCore::PlotCoord const&) const@plt>
    0x26f5d91: mov    r12d,eax
    0x26f5d94: lea    rdi,[rsp+0x10]
    0x26f5d99: mov    rsi,rbx
    0x26f5d9c: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26f5da1: mov    rax,QWORD PTR [rsp+0x10]
    0x26f5da6: mov    QWORD PTR [rsp+0x60],rax
    0x26f5dab: add    rbp,0x4
    0x26f5daf: cmp    r13,rbp
    0x26f5db2: jne    26f5cfe
    0x26f5db8: lea    rdi,[rsp+0x60]
    0x26f5dbd: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f5dc2: test   al,al
    0x26f5dc4: je     26f5eee
    0x26f5dca: mov    rdi,QWORD PTR [r14]
    0x26f5dcd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5dd2: lea    rdi,[rsp+0x60]
    0x26f5dd7: mov    rsi,rax
    0x26f5dda: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x26f5ddf: test   al,al
    0x26f5de1: mov    r15,QWORD PTR [rsp+0x58]
    0x26f5de6: je     26f5eee
    0x26f5dec: cmp    QWORD PTR [rsp+0x50],0x0
    0x26f5df2: je     26f5e91
    0x26f5df8: mov    rax,QWORD PTR [rsp+0x50]
    0x26f5dfd: mov    rax,QWORD PTR [rax]
    0x26f5e00: mov    r12,QWORD PTR [rax+0x10]
    0x26f5e04: mov    rdi,QWORD PTR [rsp+0x68]
    0x26f5e09: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f5e0e: mov    r15d,eax
    0x26f5e11: mov    rdi,QWORD PTR [rsp+0x8]
    0x26f5e16: call   1e56030 <GameCore::AI::Operation::Operation::GetOpDef() const@plt>
    0x26f5e1b: mov    rdi,rax
    0x26f5e1e: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f5e23: mov    r13,rax
    0x26f5e26: mov    rdi,QWORD PTR [r14]
    0x26f5e29: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x26f5e2e: mov    rdi,rax
    0x26f5e31: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26f5e36: mov    rbx,rax
    0x26f5e39: mov    rdi,QWORD PTR [r14]
    0x26f5e3c: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5e41: mov    ebp,DWORD PTR [rax]
    0x26f5e43: mov    rdi,QWORD PTR [r14]
    0x26f5e46: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x26f5e4b: mov    r10d,DWORD PTR [rax+0x4]
    0x26f5e4f: mov    r11d,DWORD PTR [rsp+0x60]
    0x26f5e54: mov    QWORD PTR [rsp+0x98],r12
    0x26f5e5c: mov    r12d,DWORD PTR [rsp+0x64]
    0x26f5e61: mov    eax,0x0
    0x26f5e66: mov    rdi,QWORD PTR [rsp+0x50]
    0x26f5e6b: lea    rsi,[rip+0x8106fa]        # 2f0656c <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x48c>
    0x26f5e72: mov    edx,DWORD PTR [rsp+0x7c]
    0x26f5e76: mov    ecx,r15d
    0x26f5e79: mov    r8,r13
    0x26f5e7c: mov    r9,rbx
    0x26f5e7f: push   r12
    0x26f5e81: push   r11
    0x26f5e83: push   r10
    0x26f5e85: push   rbp
    0x26f5e86: call   QWORD PTR [rsp+0xb8]
    0x26f5e8d: add    rsp,0x20
    0x26f5e91: lea    rbx,[rsp+0x10]
    0x26f5e96: mov    rdi,rbx
    0x26f5e99: call   1eb4ce0 <GameCore::Unit::Operations::Request::Request()@plt>
    0x26f5e9e: lea    rdi,[rsp+0x60]
    0x26f5ea3: mov    rsi,rbx
    0x26f5ea6: call   1ea7970 <GameCore::Unit::Operations::ReBase::MakeRequest(GameCore::PlotCoord const&, GameCore::Unit::Operations::Request*)@plt>
    0x26f5eab: mov    r13,QWORD PTR [rsp]
    0x26f5eaf: lea    r12,[rsp+0x30]
    0x26f5eb4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x26f5eb9: mov    rbp,QWORD PTR [rax]
    0x26f5ebc: mov    rsi,QWORD PTR [r14]
    0x26f5ebf: xor    ecx,ecx
    0x26f5ec1: mov    rdi,rax
    0x26f5ec4: mov    rdx,rbx
    0x26f5ec7: call   QWORD PTR [rbp+0x68]
    0x26f5eca: mov    rdi,QWORD PTR [r14]
    0x26f5ecd: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x26f5ed2: mov    rdi,QWORD PTR [r14]
    0x26f5ed5: mov    esi,0x1
    0x26f5eda: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26f5edf: mov    rdi,rbx
    0x26f5ee2: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f5ee7: mov    r15,QWORD PTR [rsp+0x58]
    0x26f5eec: jmp    26f5f0c
    0x26f5eee: mov    rdi,QWORD PTR [rsp+0x70]
    0x26f5ef3: call   1ef66e0 <GameCore::AI::BehaviorTree::BehaviorTree::EditOperation()@plt>
    0x26f5ef8: mov    r13,QWORD PTR [rsp]
    0x26f5efc: lea    r12,[rsp+0x30]
    0x26f5f01: mov    rsi,QWORD PTR [r14]
    0x26f5f04: mov    rdi,rax
    0x26f5f07: call   1f3f740 <GameCore::AI::Operation::Operation::RemoveUnit(GameCore::Unit::Instance*)@plt>
    0x26f5f0c: mov    rdi,r12
    0x26f5f0f: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x26f5f14: add    r14,0x8
    0x26f5f18: cmp    r14,r13
    0x26f5f1b: jne    26f5c4d
    0x26f5f21: lea    rdi,[rsp+0x80]
    0x26f5f29: call   1f20cc0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f5f2e: jmp    26f6100
    0x26f5f33: mov    r14,QWORD PTR [rsp]
    0x26f5f37: mov    edx,DWORD PTR [r14+0x50]
    0x26f5f3b: lea    rdi,[rsp+0x30]
    0x26f5f40: mov    rsi,r12
    0x26f5f43: call   1f45cd0 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int)@plt>
    0x26f5f48: lea    rdi,[rsp+0x30]
    0x26f5f4d: call   1e07fa0 <GameCore::AI::Control::Handle::get() const@plt>
    0x26f5f52: test   rax,rax
    0x26f5f55: je     26f5f8d
    0x26f5f57: lea    rdi,[rsp+0x30]
    0x26f5f5c: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26f5f61: mov    rdi,rax
    0x26f5f64: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26f5f69: cmp    eax,0x3
    0x26f5f6c: je     26f60f6
    0x26f5f72: lea    rdi,[rsp+0x30]
    0x26f5f77: call   1f11440 <GameCore::AI::Control::Handle::operator->() const@plt>
    0x26f5f7c: mov    rdi,rax
    0x26f5f7f: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26f5f84: cmp    eax,0x5
    0x26f5f87: je     26f60f6
    0x26f5f8d: lea    rbx,[r14+0x30]
    0x26f5f91: mov    rdi,rbx
    0x26f5f94: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26f5f99: test   rax,rax
    0x26f5f9c: je     26f5fb3
    0x26f5f9e: mov    rdi,rbx
    0x26f5fa1: call   1ee5c80 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get()@plt>
    0x26f5fa6: mov    rdi,rax
    0x26f5fa9: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26f5fae: mov    rbx,rax
    0x26f5fb1: jmp    26f5fba
    0x26f5fb3: lea    rbx,[rip+0x8105ec]        # 2f065a6 <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x4c6>
    0x26f5fba: mov    rdi,r13
    0x26f5fbd: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x26f5fc2: mov    rdi,rax
    0x26f5fc5: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x26f5fca: mov    rbp,rax
    0x26f5fcd: mov    rdi,rbx
    0x26f5fd0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x26f5fd5: mov    rdi,rbp
    0x26f5fd8: mov    esi,eax
    0x26f5fda: call   1e67c80 <GameCore::AI::UnitProduction::GetBestUnitWith(unsigned int) const@plt>
    0x26f5fdf: mov    ebp,eax
    0x26f5fe1: cmp    ebp,0xffffffff
    0x26f5fe4: je     26f60f6
    0x26f5fea: lea    rbx,[r14+0x40]
    0x26f5fee: mov    rdi,rbx
    0x26f5ff1: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f5ff6: test   rax,rax
    0x26f5ff9: je     26f6008
    0x26f5ffb: mov    rdi,rbx
    0x26f5ffe: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26f6003: mov    r12d,DWORD PTR [rax]
    0x26f6006: jmp    26f600b
    0x26f6008: xor    r12d,r12d
    0x26f600b: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26f6010: mov    rdi,rax
    0x26f6013: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26f6018: mov    rdi,rax
    0x26f601b: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x26f6020: lea    rdi,[rsp+0x10]
    0x26f6025: xor    edx,edx
    0x26f6027: mov    rsi,rax
    0x26f602a: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x26f602f: lea    rdi,[rsp+0x10]
    0x26f6034: call   1f4d2c0 <GameCore::AI::Control::UnitRequestContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>()@plt>
    0x26f6039: mov    rbx,rax
    0x26f603c: test   rbx,rbx
    0x26f603f: je     26f60ec
    0x26f6045: mov    rdi,r13
    0x26f6048: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26f604d: mov    r14d,eax
    0x26f6050: mov    rdi,QWORD PTR [rsp+0x70]
    0x26f6055: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26f605a: mov    r15d,eax
    0x26f605d: mov    rdi,QWORD PTR [rsp+0x70]
    0x26f6062: call   1e8b7e0 <GameCore::AI::BehaviorTree::BehaviorTree::GetRequestPriority() const@plt>
    0x26f6067: sub    rsp,0x8
    0x26f606b: lea    rdi,[rsp+0x88]
    0x26f6073: mov    rsi,rbx
    0x26f6076: mov    edx,ebp
    0x26f6078: mov    ecx,r14d
    0x26f607b: mov    r8d,r15d
    0x26f607e: mov    r9d,eax
    0x26f6081: push   0x1
    0x26f6083: push   0xffffffffffffffff
    0x26f6085: push   r12
    0x26f6087: call   1e7f0e0 <GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::UnitTypes, GameCore::PlayerTypes, unsigned int, GameCore::AI::Control::ControlPriority, int, unsigned int, bool)@plt>
    0x26f608c: add    rsp,0x20
    0x26f6090: lea    rdi,[rsp+0x10]
    0x26f6095: lea    rsi,[rsp+0x80]
    0x26f609d: call   1f368c0 <GameCore::AI::Control::Handle::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x26f60a2: mov    rbx,QWORD PTR [rsp]
    0x26f60a6: lea    rdi,[rsp+0x80]
    0x26f60ae: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f60b3: lea    rsi,[rsp+0x10]
    0x26f60b8: mov    rdi,QWORD PTR [rsp+0x70]
    0x26f60bd: call   1f436b0 <GameCore::AI::BehaviorTree::BehaviorTree::ManageContract(GameCore::AI::Control::Handle&)@plt>
    0x26f60c2: mov    rdi,r13
    0x26f60c5: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26f60ca: lea    rsi,[rsp+0x10]
    0x26f60cf: mov    rdi,rax
    0x26f60d2: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x26f60d7: lea    rdi,[rsp+0x10]
    0x26f60dc: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x26f60e1: mov    rdi,rax
    0x26f60e4: call   1e32ee0 <GameCore::AI::Control::Contract::GetId() const@plt>
    0x26f60e9: mov    DWORD PTR [rbx+0x50],eax
    0x26f60ec: lea    rdi,[rsp+0x10]
    0x26f60f1: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f60f6: lea    rdi,[rsp+0x30]
    0x26f60fb: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f6100: lea    rdi,[rsp+0xa8]
    0x26f6108: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f610d: jmp    26f55fe
    0x26f6112: mov    rbx,rax
    0x26f6115: lea    rdi,[rsp+0x80]
    0x26f611d: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f6122: jmp    26f613a
    0x26f6124: jmp    26f6153
    0x26f6126: jmp    26f6153
    0x26f6128: jmp    26f6137
    0x26f612a: jmp    26f61e5
    0x26f612f: jmp    26f6153
    0x26f6131: jmp    26f61ad
    0x26f6133: jmp    26f61ad
    0x26f6135: jmp    26f61ad
    0x26f6137: mov    rbx,rax
    0x26f613a: lea    rdi,[rsp+0x10]
    0x26f613f: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f6144: jmp    26f6156
    0x26f6146: jmp    26f6153
    0x26f6148: jmp    26f61ad
    0x26f614a: jmp    26f61ad
    0x26f614c: jmp    26f61ad
    0x26f614e: jmp    26f61e5
    0x26f6153: mov    rbx,rax
    0x26f6156: lea    rdi,[rsp+0x30]
    0x26f615b: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26f6160: jmp    26f61e8
    0x26f6165: jmp    26f61ad
    0x26f6167: jmp    26f61e5
    0x26f6169: jmp    26f61e5
    0x26f616b: jmp    26f61e5
    0x26f616d: jmp    26f619e
    0x26f616f: mov    rbx,rax
    0x26f6172: lea    rdi,[rsp+0x10]
    0x26f6177: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f617c: jmp    26f61a1
    0x26f617e: jmp    26f61e5
    0x26f6180: jmp    26f619e
    0x26f6182: jmp    26f619e
    0x26f6184: jmp    26f61ad
    0x26f6186: jmp    26f619e
    0x26f6188: jmp    26f61ad
    0x26f618a: jmp    26f619e
    0x26f618c: jmp    26f619e
    0x26f618e: jmp    26f619e
    0x26f6190: jmp    26f61c5
    0x26f6192: jmp    26f61c5
    0x26f6194: jmp    26f61c5
    0x26f6196: jmp    26f619e
    0x26f6198: jmp    26f61e5
    0x26f619a: jmp    26f61e5
    0x26f619c: jmp    26f61e5
    0x26f619e: mov    rbx,rax
    0x26f61a1: lea    rdi,[rsp+0x30]
    0x26f61a6: call   1fb8dd8 <eastl::vector<unsigned int, eastl::allocator>::~vector()@plt>
    0x26f61ab: jmp    26f61d2
    0x26f61ad: mov    rbx,rax
    0x26f61b0: jmp    26f61d2
    0x26f61b2: jmp    26f61e5
    0x26f61b4: jmp    26f61e5
    0x26f61b6: mov    rbx,rax
    0x26f61b9: lea    rdi,[rsp+0x10]
    0x26f61be: call   1e11be0 <GameCore::Unit::Operations::Operation::~Operation()@plt>
    0x26f61c3: jmp    26f61c8
    0x26f61c5: mov    rbx,rax
    0x26f61c8: lea    rdi,[rsp+0x30]
    0x26f61cd: call   1f8df90 <GameCore::AI::TargetList::~TargetList()@plt>
    0x26f61d2: lea    rdi,[rsp+0x80]
    0x26f61da: call   1f20cc0 <Types::Vector<GameCore::AI::AiTargetType, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f61df: jmp    26f61e8
    0x26f61e1: jmp    26f61e5
    0x26f61e3: jmp    26f61e5
    0x26f61e5: mov    rbx,rax
    0x26f61e8: lea    rdi,[rsp+0xa8]
    0x26f61f0: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26f61f5: mov    rdi,rbx
    0x26f61f8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26f55c0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
