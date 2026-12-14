#include "xp2/GameCore/AI/BehaviorTree/ChooseCityForBuildingNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d4670
GameCore::AI::BehaviorTree::ACTION_STATE ChooseCityForBuildingNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d4670: push   rbp
    0x26d4671: push   r15
    0x26d4673: push   r14
    0x26d4675: push   r13
    0x26d4677: push   r12
    0x26d4679: push   rbx
    0x26d467a: sub    rsp,0x68
    0x26d467e: mov    r12,rcx
    0x26d4681: mov    rbp,rdi
    0x26d4684: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26d4689: mov    rbx,rax
    0x26d468c: mov    BYTE PTR [rbp+0x50],0x0
    0x26d4690: test   rbx,rbx
    0x26d4693: je     26d4774
    0x26d4699: mov    rdi,rbx
    0x26d469c: call   1f501f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d46a1: mov    r13d,0x3
    0x26d46a7: test   eax,eax
    0x26d46a9: je     26d477a
    0x26d46af: lea    r14,[rbp+0x10]
    0x26d46b3: mov    rdi,r14
    0x26d46b6: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d46bb: test   rax,rax
    0x26d46be: je     26d477a
    0x26d46c4: mov    QWORD PTR [rsp+0x50],r14
    0x26d46c9: mov    QWORD PTR [rsp+0x20],rbp
    0x26d46ce: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26d46d3: mov    r15,rax
    0x26d46d6: mov    rdi,rbx
    0x26d46d9: call   1f501f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d46de: test   eax,eax
    0x26d46e0: je     26d4763
    0x26d46e6: xor    ebp,ebp
    0x26d46e8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26d46f0: mov    rdi,rbx
    0x26d46f3: mov    rsi,rbp
    0x26d46f6: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26d46fb: mov    esi,DWORD PTR [rax]
    0x26d46fd: mov    rdi,r15
    0x26d4700: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26d4705: mov    r14,rax
    0x26d4708: mov    rdi,r12
    0x26d470b: call   1eb1e50 <GameCore::Player::Instance::GetTechs() const@plt>
    0x26d4710: mov    r13,rax
    0x26d4713: mov    rdi,rbx
    0x26d4716: mov    rsi,rbp
    0x26d4719: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26d471e: mov    esi,DWORD PTR [rax]
    0x26d4720: mov    rdi,r13
    0x26d4723: call   1eff7a0 <GameCore::Player::Techs::HasTechFor(GameCore::BuildingTypes) const@plt>
    0x26d4728: test   al,al
    0x26d472a: je     26d4750
    0x26d472c: mov    rdi,r12
    0x26d472f: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x26d4734: mov    r13,rax
    0x26d4737: mov    rdi,rbx
    0x26d473a: mov    rsi,rbp
    0x26d473d: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26d4742: mov    esi,DWORD PTR [rax]
    0x26d4744: mov    rdi,r13
    0x26d4747: call   1fa69c0 <GameCore::Player::Culture::HasCivicsFor(GameCore::BuildingTypes) const@plt>
    0x26d474c: test   al,al
    0x26d474e: jne    26d478c
    0x26d4750: add    rbp,0x1
    0x26d4754: mov    rdi,rbx
    0x26d4757: call   1f501f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d475c: mov    eax,eax
    0x26d475e: cmp    rbp,rax
    0x26d4761: jb     26d46f0
    0x26d4763: mov    rax,QWORD PTR [rsp+0x20]
    0x26d4768: mov    BYTE PTR [rax+0x50],0x1
    0x26d476c: mov    r13d,0x3
    0x26d4772: jmp    26d477a
    0x26d4774: mov    r13d,0x4
    0x26d477a: mov    eax,r13d
    0x26d477d: add    rsp,0x68
    0x26d4781: pop    rbx
    0x26d4782: pop    r12
    0x26d4784: pop    r13
    0x26d4786: pop    r14
    0x26d4788: pop    r15
    0x26d478a: pop    rbp
    0x26d478b: ret
    0x26d478c: mov    rdi,r14
    0x26d478f: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x26d4794: mov    ebx,eax
    0x26d4796: cmp    ebx,0xffffffff
    0x26d4799: je     26d4763
    0x26d479b: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26d47a0: mov    rdi,r15
    0x26d47a3: mov    esi,ebx
    0x26d47a5: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26d47aa: mov    QWORD PTR [rsp+0x38],rax
    0x26d47af: mov    rdi,rax
    0x26d47b2: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x26d47b7: test   rax,rax
    0x26d47ba: jne    26d47cf
    0x26d47bc: mov    rdi,QWORD PTR [rsp+0x38]
    0x26d47c1: call   1e131e0 <GameCore::Definition::Building::GetAdjacentDistrictReference() const@plt>
    0x26d47c6: test   rax,rax
    0x26d47c9: je     26d4ac0
    0x26d47cf: mov    rdi,rax
    0x26d47d2: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x26d47d7: mov    r15d,eax
    0x26d47da: mov    rdi,r12
    0x26d47dd: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26d47e2: mov    rbp,rax
    0x26d47e5: mov    rdi,rbp
    0x26d47e8: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x26d47ed: mov    QWORD PTR [rsp+0x40],rax
    0x26d47f2: lea    rdi,[rsp+0x60]
    0x26d47f7: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d47fc: mov    QWORD PTR [rsp+0x58],rbp
    0x26d4801: mov    rdi,rbp
    0x26d4804: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x26d4809: mov    QWORD PTR [rsp+0x8],rax
    0x26d480e: lea    rdi,[rsp+0x40]
    0x26d4813: lea    rsi,[rsp+0x8]
    0x26d4818: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d481d: mov    r13d,0x3
    0x26d4823: test   al,al
    0x26d4825: mov    rax,QWORD PTR [rsp+0x20]
    0x26d482a: je     26d477a
    0x26d4830: mov    DWORD PTR [rsp+0x34],ebx
    0x26d4834: lea    rcx,[rax+0x40]
    0x26d4838: mov    QWORD PTR [rsp+0x48],rcx
    0x26d483d: lea    r13,[rax+0x30]
    0x26d4841: xor    eax,eax
    0x26d4843: mov    QWORD PTR [rsp+0x18],rax
    0x26d4848: lea    rbp,[rsp+0x8]
    0x26d484d: lea    r12,[rsp+0x40]
    0x26d4852: mov    DWORD PTR [rsp+0x4],0x0
    0x26d485a: xor    ebx,ebx
    0x26d485c: mov    DWORD PTR [rsp],r15d
    0x26d4860: cmp    r15d,0xffffffff
    0x26d4864: je     26d4890
    0x26d4866: mov    rdi,r12
    0x26d4869: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x26d486e: mov    rdi,rax
    0x26d4871: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x26d4876: xor    edx,edx
    0x26d4878: mov    ecx,0x1
    0x26d487d: mov    rdi,rax
    0x26d4880: mov    esi,r15d
    0x26d4883: call   1fb9148 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x26d4888: test   eax,eax
    0x26d488a: setg   r14b
    0x26d488e: jmp    26d4893
    0x26d4890: mov    r14b,0x1
    0x26d4893: mov    rdi,rbp
    0x26d4896: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x26d489b: mov    rdi,QWORD PTR [rsp+0x38]
    0x26d48a0: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x26d48a5: test   al,al
    0x26d48a7: je     26d4920
    0x26d48a9: mov    rdi,r12
    0x26d48ac: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x26d48b1: mov    rdi,rax
    0x26d48b4: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26d48b9: xor    ecx,ecx
    0x26d48bb: mov    rdi,rax
    0x26d48be: mov    esi,DWORD PTR [rsp+0x34]
    0x26d48c2: mov    rdx,rbp
    0x26d48c5: call   1efeff0 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::BuildingTypes, GameCore::PlotCoord*, FixedPointT<8u>*) const@plt>
    0x26d48ca: mov    rbp,rax
    0x26d48cd: test   rbp,rbp
    0x26d48d0: je     26d4a10
    0x26d48d6: test   rbx,rbx
    0x26d48d9: je     26d4977
    0x26d48df: test   BYTE PTR [rsp+0x18],0x1
    0x26d48e4: je     26d48ef
    0x26d48e6: test   r14b,r14b
    0x26d48e9: je     26d4a10
    0x26d48ef: mov    rdi,r12
    0x26d48f2: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26d48f7: mov    rdi,rax
    0x26d48fa: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x26d48ff: mov    rdi,rax
    0x26d4902: call   1e726c0 <GameCore::City::BuildQueue::GetTurnsLeft() const@plt>
    0x26d4907: cmp    DWORD PTR [rsp+0x4],eax
    0x26d490b: jg     26d4977
    0x26d490d: jmp    26d4a10
    0x26d4912: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26d4920: test   r14b,r14b
    0x26d4923: je     26d492e
    0x26d4925: xor    ebp,ebp
    0x26d4927: test   rbx,rbx
    0x26d492a: jne    26d48df
    0x26d492c: jmp    26d4977
    0x26d492e: mov    rdi,r12
    0x26d4931: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x26d4936: mov    rdi,rax
    0x26d4939: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26d493e: xor    edx,edx
    0x26d4940: mov    rdi,rax
    0x26d4943: mov    esi,r15d
    0x26d4946: call   1f9c410 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::DistrictTypes, bool) const@plt>
    0x26d494b: mov    rbp,rax
    0x26d494e: test   rbp,rbp
    0x26d4951: je     26d4a10
    0x26d4957: lea    rdi,[rsp+0x28]
    0x26d495c: mov    rsi,rbp
    0x26d495f: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d4964: mov    rax,QWORD PTR [rsp+0x28]
    0x26d4969: mov    QWORD PTR [rsp+0x8],rax
    0x26d496e: test   rbx,rbx
    0x26d4971: jne    26d48df
    0x26d4977: mov    rdi,r12
    0x26d497a: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26d497f: mov    rbx,rax
    0x26d4982: mov    rdi,r12
    0x26d4985: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26d498a: mov    rdi,rax
    0x26d498d: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x26d4992: mov    rdi,rax
    0x26d4995: call   1e726c0 <GameCore::City::BuildQueue::GetTurnsLeft() const@plt>
    0x26d499a: mov    DWORD PTR [rsp+0x4],eax
    0x26d499e: test   rbp,rbp
    0x26d49a1: je     26d4a03
    0x26d49a3: mov    r15,r13
    0x26d49a6: mov    r13,QWORD PTR [rsp+0x48]
    0x26d49ab: mov    rdi,r13
    0x26d49ae: call   1f61a20 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get()@plt>
    0x26d49b3: test   rax,rax
    0x26d49b6: je     26d49d5
    0x26d49b8: lea    rdi,[rsp+0x28]
    0x26d49bd: mov    rsi,rbp
    0x26d49c0: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d49c5: mov    rdi,r13
    0x26d49c8: call   1f61a20 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get()@plt>
    0x26d49cd: mov    rcx,QWORD PTR [rsp+0x28]
    0x26d49d2: mov    QWORD PTR [rax],rcx
    0x26d49d5: mov    r13,r15
    0x26d49d8: mov    rdi,r13
    0x26d49db: call   1f61a20 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get()@plt>
    0x26d49e0: test   rax,rax
    0x26d49e3: je     26d49f5
    0x26d49e5: mov    rdi,r13
    0x26d49e8: call   1f61a20 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get()@plt>
    0x26d49ed: mov    rcx,QWORD PTR [rsp+0x8]
    0x26d49f2: mov    QWORD PTR [rax],rcx
    0x26d49f5: mov    eax,r14d
    0x26d49f8: mov    QWORD PTR [rsp+0x18],rax
    0x26d49fd: mov    r15d,DWORD PTR [rsp]
    0x26d4a01: jmp    26d4a10
    0x26d4a03: mov    eax,r14d
    0x26d4a06: mov    QWORD PTR [rsp+0x18],rax
    0x26d4a0b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26d4a10: mov    rdi,r12
    0x26d4a13: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26d4a18: mov    rdi,QWORD PTR [rsp+0x58]
    0x26d4a1d: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x26d4a22: mov    QWORD PTR [rsp+0x8],rax
    0x26d4a27: mov    rdi,r12
    0x26d4a2a: lea    rbp,[rsp+0x8]
    0x26d4a2f: mov    rsi,rbp
    0x26d4a32: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d4a37: test   al,al
    0x26d4a39: jne    26d4860
    0x26d4a3f: mov    rbp,rbx
    0x26d4a42: test   rbp,rbp
    0x26d4a45: mov    r13d,0x3
    0x26d4a4b: je     26d477a
    0x26d4a51: mov    rdi,rbp
    0x26d4a54: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x26d4a59: mov    ebx,eax
    0x26d4a5b: mov    rdi,QWORD PTR [rsp+0x50]
    0x26d4a60: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d4a65: mov    DWORD PTR [rax],ebx
    0x26d4a67: mov    rbx,QWORD PTR [rsp+0x20]
    0x26d4a6c: add    rbx,0x20
    0x26d4a70: mov    rdi,rbx
    0x26d4a73: call   1ede540 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d4a78: mov    r13d,0x1
    0x26d4a7e: test   rax,rax
    0x26d4a81: je     26d477a
    0x26d4a87: cmp    r15d,0xffffffff
    0x26d4a8b: je     26d4aab
    0x26d4a8d: mov    rdi,rbp
    0x26d4a90: call   1ed2630 <GameCore::City::Instance::GetDistricts() const@plt>
    0x26d4a95: xor    edx,edx
    0x26d4a97: mov    ecx,0x1
    0x26d4a9c: mov    rdi,rax
    0x26d4a9f: mov    esi,r15d
    0x26d4aa2: call   1fb9148 <GameCore::City::Districts::GetNumDistrictsOfType(GameCore::DistrictTypes, bool, bool) const@plt>
    0x26d4aa7: test   eax,eax
    0x26d4aa9: jle    26d4acb
    0x26d4aab: mov    rdi,rbx
    0x26d4aae: call   1ede540 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d4ab3: mov    rdi,rax
    0x26d4ab6: call   1e348c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26d4abb: jmp    26d477a
    0x26d4ac0: mov    r15d,0xffffffff
    0x26d4ac6: jmp    26d47da
    0x26d4acb: mov    rdi,rbx
    0x26d4ace: call   1ede540 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d4ad3: mov    rbx,rax
    0x26d4ad6: lea    rbp,[rsp+0x8]
    0x26d4adb: mov    edx,0xffffffff
    0x26d4ae0: xor    ecx,ecx
    0x26d4ae2: mov    rdi,rbp
    0x26d4ae5: mov    esi,r15d
    0x26d4ae8: call   1ea33e0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>::BehaviorTreePriority(GameCore::DistrictTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d4aed: mov    rdi,rbx
    0x26d4af0: mov    rsi,rbp
    0x26d4af3: call   1fb39f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>&&)@plt>
    0x26d4af8: mov    r13d,0x1
    0x26d4afe: jmp    26d477a
    */
    xp2::unimplemented(0x26d4670);
}

// XP2 pending 0x26d4b10
const char * ChooseCityForBuildingNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d4b10: push   rbp
    0x26d4b11: push   r14
    0x26d4b13: push   rbx
    0x26d4b14: mov    r14,rcx
    0x26d4b17: mov    ebp,esi
    0x26d4b19: mov    rbx,rdi
    0x26d4b1c: lea    rsi,[rip+0x72822f]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d4b23: mov    rdi,r14
    0x26d4b26: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d4b2b: mov    rdi,rbx
    0x26d4b2e: call   1e12c40 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26d4b33: test   rax,rax
    0x26d4b36: je     26d4c65
    0x26d4b3c: mov    rdi,rbx
    0x26d4b3f: call   1e12c40 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26d4b44: mov    rdi,rax
    0x26d4b47: call   1f501f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d4b4c: test   eax,eax
    0x26d4b4e: je     26d4c65
    0x26d4b54: cmp    ebp,0x3
    0x26d4b57: jne    26d4b6f
    0x26d4b59: cmp    BYTE PTR [rbx+0x50],0x0
    0x26d4b5d: je     26d4c1f
    0x26d4b63: lea    rsi,[rip+0x830088]        # 2f04bf2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6b2>
    0x26d4b6a: jmp    26d4c26
    0x26d4b6f: lea    rsi,[rip+0x830098]        # 2f04c0e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6ce>
    0x26d4b76: mov    rdi,r14
    0x26d4b79: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d4b7e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26d4b83: mov    rbp,rax
    0x26d4b86: mov    rdi,rbx
    0x26d4b89: call   1e12c40 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26d4b8e: xor    esi,esi
    0x26d4b90: mov    rdi,rax
    0x26d4b93: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26d4b98: mov    esi,DWORD PTR [rax]
    0x26d4b9a: mov    rdi,rbp
    0x26d4b9d: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26d4ba2: mov    rdi,rax
    0x26d4ba5: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x26d4baa: mov    rdi,r14
    0x26d4bad: mov    rsi,rax
    0x26d4bb0: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d4bb5: add    rbx,0x20
    0x26d4bb9: mov    rdi,rbx
    0x26d4bbc: call   1e51c70 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26d4bc1: test   rax,rax
    0x26d4bc4: je     26d4c65
    0x26d4bca: mov    rdi,rbx
    0x26d4bcd: call   1e51c70 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26d4bd2: mov    rdi,rax
    0x26d4bd5: call   1e2c250 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d4bda: test   eax,eax
    0x26d4bdc: je     26d4c65
    0x26d4be2: lea    rsi,[rip+0x830030]        # 2f04c19 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6d9>
    0x26d4be9: mov    rdi,r14
    0x26d4bec: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d4bf1: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26d4bf6: mov    rbp,rax
    0x26d4bf9: mov    rdi,rbx
    0x26d4bfc: call   1e51c70 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26d4c01: xor    esi,esi
    0x26d4c03: mov    rdi,rax
    0x26d4c06: call   1e01ae0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26d4c0b: mov    esi,DWORD PTR [rax]
    0x26d4c0d: mov    rdi,rbp
    0x26d4c10: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26d4c15: mov    rdi,rax
    0x26d4c18: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x26d4c1d: jmp    26d4c5a
    0x26d4c1f: lea    rsi,[rip+0x82ffda]        # 2f04c00 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6c0>
    0x26d4c26: mov    rdi,r14
    0x26d4c29: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d4c2e: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26d4c33: mov    rbp,rax
    0x26d4c36: mov    rdi,rbx
    0x26d4c39: call   1e12c40 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get() const@plt>
    0x26d4c3e: xor    esi,esi
    0x26d4c40: mov    rdi,rax
    0x26d4c43: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26d4c48: mov    esi,DWORD PTR [rax]
    0x26d4c4a: mov    rdi,rbp
    0x26d4c4d: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26d4c52: mov    rdi,rax
    0x26d4c55: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x26d4c5a: mov    rdi,r14
    0x26d4c5d: mov    rsi,rax
    0x26d4c60: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d4c65: mov    rdi,r14
    0x26d4c68: pop    rbx
    0x26d4c69: pop    r14
    0x26d4c6b: pop    rbp
    0x26d4c6c: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d4b10);
}

} // namespace xp2::GameCore::AI::BehaviorTree
