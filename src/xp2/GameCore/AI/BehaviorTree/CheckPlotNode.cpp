#include "xp2/GameCore/AI/BehaviorTree/CheckPlotNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26debc0
GameCore::AI::BehaviorTree::ACTION_STATE CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26debc0: push   rbp
    0x26debc1: push   r15
    0x26debc3: push   r14
    0x26debc5: push   r13
    0x26debc7: push   r12
    0x26debc9: push   rbx
    0x26debca: sub    rsp,0xa8
    0x26debd1: mov    r12,rcx
    0x26debd4: mov    r13,rdi
    0x26debd7: mov    DWORD PTR [r13+0x74],0xffffffff
    0x26debdf: lea    rbp,[r13+0x40]
    0x26debe3: mov    rdi,rbp
    0x26debe6: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26debeb: test   rax,rax
    0x26debee: je     26debfb
    0x26debf0: mov    rdi,rbp
    0x26debf3: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26debf8: mov    BYTE PTR [rax],0x0
    0x26debfb: mov    rdi,r13
    0x26debfe: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dec03: mov    ebx,0x1
    0x26dec08: test   rax,rax
    0x26dec0b: je     26df40b
    0x26dec11: mov    rdi,r13
    0x26dec14: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dec19: mov    rdi,rax
    0x26dec1c: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26dec21: test   al,al
    0x26dec23: je     26df40b
    0x26dec29: mov    QWORD PTR [rsp+0x50],rbp
    0x26dec2e: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26dec33: mov    rbx,rax
    0x26dec36: mov    rax,QWORD PTR [rbx]
    0x26dec39: mov    rbp,QWORD PTR [rax+0x78]
    0x26dec3d: mov    rdi,r13
    0x26dec40: call   1e7b350 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get()@plt>
    0x26dec45: mov    rdi,rbx
    0x26dec48: mov    rsi,rax
    0x26dec4b: call   rbp
    0x26dec4d: mov    rbx,rax
    0x26dec50: test   rbx,rbx
    0x26dec53: je     26df406
    0x26dec59: lea    rdi,[r13+0x60]
    0x26dec5d: call   1f61a20 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get()@plt>
    0x26dec62: mov    rbp,rax
    0x26dec65: test   rbp,rbp
    0x26dec68: je     26dec80
    0x26dec6a: lea    rdi,[rsp+0x20]
    0x26dec6f: mov    rsi,rbx
    0x26dec72: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26dec77: mov    rax,QWORD PTR [rsp+0x20]
    0x26dec7c: mov    QWORD PTR [rbp+0x0],rax
    0x26dec80: mov    QWORD PTR [rsp+0x40],rbp
    0x26dec85: mov    QWORD PTR [rsp+0x48],rbx
    0x26dec8a: cmp    DWORD PTR [r13+0x70],0x0
    0x26dec8f: mov    QWORD PTR [rsp+0x10],r12
    0x26dec94: je     26deed8
    0x26dec9a: lea    rbx,[r13+0x50]
    0x26dec9e: mov    rdi,rbx
    0x26deca1: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26deca6: test   rax,rax
    0x26deca9: je     26dece9
    0x26decab: mov    rdi,rbx
    0x26decae: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26decb3: mov    rdi,rax
    0x26decb6: call   1f25470 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26decbb: mov    rdi,rbx
    0x26decbe: call   1eabc90 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26decc3: mov    rbx,rax
    0x26decc6: mov    esi,DWORD PTR [r13+0x70]
    0x26decca: lea    rbp,[rsp+0x20]
    0x26deccf: mov    edx,0xffffffff
    0x26decd4: xor    ecx,ecx
    0x26decd6: mov    rdi,rbp
    0x26decd9: call   1e7fe20 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>::BehaviorTreePriority(GameCore::UnitTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26decde: mov    rdi,rbx
    0x26dece1: mov    rsi,rbp
    0x26dece4: call   1f77780 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>&&)@plt>
    0x26dece9: lea    r15,[r13+0x10]
    0x26deced: mov    rdi,r15
    0x26decf0: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26decf5: mov    r14d,0xffffffff
    0x26decfb: mov    ebp,0xffffffff
    0x26ded00: test   rax,rax
    0x26ded03: je     26ded32
    0x26ded05: mov    rdi,r15
    0x26ded08: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded0d: mov    rdi,rax
    0x26ded10: call   1e2c250 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ded15: mov    ebp,0xffffffff
    0x26ded1a: test   eax,eax
    0x26ded1c: je     26ded32
    0x26ded1e: mov    rdi,r15
    0x26ded21: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded26: xor    esi,esi
    0x26ded28: mov    rdi,rax
    0x26ded2b: call   1e01ae0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26ded30: mov    ebp,DWORD PTR [rax]
    0x26ded32: lea    rbx,[r13+0x20]
    0x26ded36: mov    rdi,rbx
    0x26ded39: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded3e: test   rax,rax
    0x26ded41: je     26ded6c
    0x26ded43: mov    rdi,rbx
    0x26ded46: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded4b: mov    rdi,rax
    0x26ded4e: call   1f501f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ded53: test   eax,eax
    0x26ded55: je     26ded6c
    0x26ded57: mov    rdi,rbx
    0x26ded5a: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded5f: xor    esi,esi
    0x26ded61: mov    rdi,rax
    0x26ded64: call   1ec2a10 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26ded69: mov    r14d,DWORD PTR [rax]
    0x26ded6c: lea    r12,[r13+0x30]
    0x26ded70: mov    rdi,r12
    0x26ded73: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded78: mov    ecx,0xffffffff
    0x26ded7d: test   rax,rax
    0x26ded80: je     26dedaf
    0x26ded82: mov    rdi,r12
    0x26ded85: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26ded8a: mov    rdi,rax
    0x26ded8d: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26ded92: mov    ecx,0xffffffff
    0x26ded97: test   eax,eax
    0x26ded99: je     26dedaf
    0x26ded9b: mov    rdi,r12
    0x26ded9e: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26deda3: xor    esi,esi
    0x26deda5: mov    rdi,rax
    0x26deda8: call   1f882d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26dedad: mov    ecx,DWORD PTR [rax]
    0x26dedaf: mov    eax,r14d
    0x26dedb2: and    eax,ebp
    0x26dedb4: cmp    eax,0xffffffff
    0x26dedb7: jne    26dedf6
    0x26dedb9: cmp    ecx,0xffffffff
    0x26dedbc: jne    26dedf6
    0x26dedbe: mov    rdi,r15
    0x26dedc1: call   1eef7e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dedc6: test   rax,rax
    0x26dedc9: jne    26df39a
    0x26dedcf: mov    rdi,rbx
    0x26dedd2: call   1f5ff80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dedd7: test   rax,rax
    0x26dedda: jne    26df39a
    0x26dede0: mov    rdi,r12
    0x26dede3: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26dede8: test   rax,rax
    0x26dedeb: jne    26df39a
    0x26dedf1: jmp    26df21e
    0x26dedf6: mov    r12d,ecx
    0x26dedf9: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x26dedfe: mov    rdi,rax
    0x26dee01: call   1e198b0 <GameCore::Map::Instance::GetImprovementBuilder()@plt>
    0x26dee06: mov    r15,rax
    0x26dee09: cmp    ebp,0xffffffff
    0x26dee0c: je     26dee67
    0x26dee0e: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dee13: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26dee18: sub    rsp,0x8
    0x26dee1c: mov    r8d,0x0
    0x26dee22: mov    r9d,0x0
    0x26dee28: mov    rdi,r15
    0x26dee2b: mov    rbx,QWORD PTR [rsp+0x50]
    0x26dee30: mov    rsi,rbx
    0x26dee33: mov    edx,ebp
    0x26dee35: mov    ecx,eax
    0x26dee37: push   0x0
    0x26dee39: push   0x0
    0x26dee3b: push   0x0
    0x26dee3d: call   1faffe0 <GameCore::Map::Improvement::Builder::CanHaveDistrict(GameCore::Map::Plot::Instance const*, GameCore::DistrictTypes, GameCore::PlayerTypes, bool, bool, bool, bool, GameCore::City::Instance const*) const@plt>
    0x26dee42: add    rsp,0x20
    0x26dee46: test   al,al
    0x26dee48: jne    26df39a
    0x26dee4e: mov    rax,QWORD PTR [rbx]
    0x26dee51: mov    rdi,rbx
    0x26dee54: call   QWORD PTR [rax+0x38]
    0x26dee57: mov    rdi,rax
    0x26dee5a: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26dee5f: cmp    eax,ebp
    0x26dee61: je     26df39a
    0x26dee67: cmp    r14d,0xffffffff
    0x26dee6b: mov    rbp,QWORD PTR [rsp+0x48]
    0x26dee70: je     26df2ae
    0x26dee76: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26dee7b: mov    rdi,rax
    0x26dee7e: mov    esi,r14d
    0x26dee81: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26dee86: mov    rbx,rax
    0x26dee89: mov    rdi,rbx
    0x26dee8c: call   1eb3090 <GameCore::Definition::Building::IsRequiresPlacement() const@plt>
    0x26dee91: test   al,al
    0x26dee93: je     26df23a
    0x26dee99: mov    rdi,QWORD PTR [rsp+0x10]
    0x26dee9e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26deea3: mov    r8d,0x0
    0x26deea9: mov    r9d,0x0
    0x26deeaf: mov    rdi,r15
    0x26deeb2: mov    rsi,rbp
    0x26deeb5: mov    edx,r14d
    0x26deeb8: mov    ecx,eax
    0x26deeba: push   0x0
    0x26deebc: push   0x0
    0x26deebe: push   0x1
    0x26deec0: push   0x0
    0x26deec2: call   1edde00 <GameCore::Map::Improvement::Builder::CanHaveWonder(GameCore::Map::Plot::Instance const*, GameCore::BuildingTypes, GameCore::PlayerTypes, bool, bool, bool, bool, bool, GameCore::City::Instance const*) const@plt>
    0x26deec7: add    rsp,0x20
    0x26deecb: test   al,al
    0x26deecd: jne    26df39a
    0x26deed3: jmp    26df2ae
    0x26deed8: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26deedd: mov    rbx,rax
    0x26deee0: lea    rbp,[r13+0x30]
    0x26deee4: mov    rdi,rbp
    0x26deee7: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26deeec: test   rax,rax
    0x26deeef: je     26df0a0
    0x26deef5: mov    rdi,rbp
    0x26deef8: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26deefd: mov    rdi,rax
    0x26def00: call   1e09af0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26def05: test   eax,eax
    0x26def07: je     26df0a0
    0x26def0d: mov    rdi,rbp
    0x26def10: call   1e350a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Get()@plt>
    0x26def15: xor    esi,esi
    0x26def17: mov    rdi,rax
    0x26def1a: call   1f882d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::at(unsigned long) const@plt>
    0x26def1f: mov    ebp,DWORD PTR [rax]
    0x26def21: cmp    ebp,0xffffffff
    0x26def24: je     26df0a0
    0x26def2a: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26def2f: mov    rdi,rax
    0x26def32: mov    esi,ebp
    0x26def34: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26def39: mov    rdi,rax
    0x26def3c: call   1e05010 <GameCore::Definition::Improvement::GetValidBuildUnits() const@plt>
    0x26def41: mov    rbx,rax
    0x26def44: mov    rdi,rbx
    0x26def47: call   1e1d6e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::begin() const@plt>
    0x26def4c: mov    rbp,rax
    0x26def4f: mov    rdi,rbx
    0x26def52: call   1f69780 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::end() const@plt>
    0x26def57: mov    r15,rax
    0x26def5a: cmp    rbp,r15
    0x26def5d: je     26df406
    0x26def63: mov    eax,0xffffffff
    0x26def68: mov    DWORD PTR [rsp+0x18],0x0
    0x26def70: lea    r12,[rsp+0x20]
    0x26def75: mov    QWORD PTR [rsp+0x38],r15
    0x26def7a: nop    WORD PTR [rax+rax*1+0x0]
    0x26def80: mov    rdi,QWORD PTR [rbp+0x0]
    0x26def84: test   rdi,rdi
    0x26def87: je     26df081
    0x26def8d: mov    DWORD PTR [rsp+0xc],eax
    0x26def91: call   1f89870 <GameCore::Definition::Improvement_ValidBuildUnit::GetUnitReference() const@plt>
    0x26def96: mov    rdi,rax
    0x26def99: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26def9e: mov    ebx,eax
    0x26defa0: mov    rdi,QWORD PTR [rsp+0x10]
    0x26defa5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26defaa: mov    rdi,rax
    0x26defad: mov    esi,ebx
    0x26defaf: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x26defb4: mov    r14d,eax
    0x26defb7: mov    eax,DWORD PTR [rsp+0xc]
    0x26defbb: cmp    eax,0xffffffff
    0x26defbe: je     26defcb
    0x26defc0: cmp    r14d,DWORD PTR [rsp+0x18]
    0x26defc5: jge    26df081
    0x26defcb: mov    rdi,QWORD PTR [rsp+0x10]
    0x26defd0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26defd5: mov    r15,rax
    0x26defd8: mov    rdi,r15
    0x26defdb: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x26defe0: mov    QWORD PTR [rsp+0x20],rax
    0x26defe5: mov    rdi,r15
    0x26defe8: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x26defed: mov    QWORD PTR [rsp+0x30],rax
    0x26deff2: mov    rdi,r12
    0x26deff5: lea    rsi,[rsp+0x30]
    0x26deffa: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26defff: mov    r15b,0x1
    0x26df002: test   al,al
    0x26df004: je     26df066
    0x26df006: cs nop WORD PTR [rax+rax*1+0x0]
    0x26df010: mov    rdi,r12
    0x26df013: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26df018: mov    rdi,rax
    0x26df01b: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x26df020: sub    rsp,0x8
    0x26df024: mov    edx,0x1
    0x26df029: mov    ecx,0x0
    0x26df02e: xor    r8d,r8d
    0x26df031: xor    r9d,r9d
    0x26df034: mov    rdi,rax
    0x26df037: mov    esi,ebx
    0x26df039: push   0x0
    0x26df03b: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x26df040: add    rsp,0x10
    0x26df044: test   al,al
    0x26df046: jne    26df063
    0x26df048: mov    rdi,r12
    0x26df04b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26df050: mov    rdi,r12
    0x26df053: lea    rsi,[rsp+0x30]
    0x26df058: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26df05d: test   al,al
    0x26df05f: jne    26df010
    0x26df061: jmp    26df066
    0x26df063: xor    r15d,r15d
    0x26df066: test   r15b,r15b
    0x26df069: mov    eax,DWORD PTR [rsp+0xc]
    0x26df06d: cmove  eax,ebx
    0x26df070: mov    ecx,DWORD PTR [rsp+0x18]
    0x26df074: cmove  ecx,r14d
    0x26df078: mov    DWORD PTR [rsp+0x18],ecx
    0x26df07c: mov    r15,QWORD PTR [rsp+0x38]
    0x26df081: add    rbp,0x8
    0x26df085: cmp    rbp,r15
    0x26df088: jne    26def80
    0x26df08e: cmp    eax,0xffffffff
    0x26df091: je     26df406
    0x26df097: mov    DWORD PTR [r13+0x70],eax
    0x26df09b: jmp    26dec9a
    0x26df0a0: mov    rdi,rbx
    0x26df0a3: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x26df0a8: mov    rbp,rax
    0x26df0ab: mov    rdi,rbx
    0x26df0ae: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x26df0b3: mov    r14,rax
    0x26df0b6: cmp    rbp,r14
    0x26df0b9: je     26df228
    0x26df0bf: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x26df0c7: xor    eax,eax
    0x26df0c9: mov    QWORD PTR [rsp+0x18],rax
    0x26df0ce: lea    r15,[rsp+0x20]
    0x26df0d3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26df0e0: mov    rdi,QWORD PTR [rbp+0x0]
    0x26df0e4: call   1ece700 <GameCore::Definition::Unit::GetBuildCharges() const@plt>
    0x26df0e9: test   eax,eax
    0x26df0eb: jle    26df200
    0x26df0f1: mov    rdi,r12
    0x26df0f4: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26df0f9: mov    rbx,rax
    0x26df0fc: mov    rdi,QWORD PTR [rbp+0x0]
    0x26df100: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26df105: mov    rdi,rbx
    0x26df108: mov    esi,eax
    0x26df10a: call   1f9e690 <GameCore::Player::Units::CanEverTrain(GameCore::UnitTypes) const@plt>
    0x26df10f: test   al,al
    0x26df111: je     26df200
    0x26df117: mov    rdi,r12
    0x26df11a: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26df11f: mov    rbx,rax
    0x26df122: mov    rdi,QWORD PTR [rbp+0x0]
    0x26df126: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26df12b: mov    rdi,rbx
    0x26df12e: mov    esi,eax
    0x26df130: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x26df135: cmp    DWORD PTR [rsp+0xc],0xffffffff
    0x26df13a: je     26df146
    0x26df13c: cmp    eax,DWORD PTR [rsp+0x18]
    0x26df140: jge    26df200
    0x26df146: mov    DWORD PTR [rsp+0x38],eax
    0x26df14a: mov    rdi,r12
    0x26df14d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26df152: mov    r12,rax
    0x26df155: mov    rdi,r12
    0x26df158: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x26df15d: mov    QWORD PTR [rsp+0x20],rax
    0x26df162: mov    rdi,r12
    0x26df165: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x26df16a: mov    QWORD PTR [rsp+0x30],rax
    0x26df16f: mov    rdi,r15
    0x26df172: lea    r12,[rsp+0x30]
    0x26df177: jmp    26df18b
    0x26df179: nop    DWORD PTR [rax+0x0]
    0x26df180: mov    rdi,r15
    0x26df183: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26df188: mov    rdi,r15
    0x26df18b: mov    rsi,r12
    0x26df18e: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26df193: test   al,al
    0x26df195: je     26df1f1
    0x26df197: mov    rdi,r15
    0x26df19a: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26df19f: mov    rdi,rax
    0x26df1a2: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x26df1a7: mov    rbx,rax
    0x26df1aa: mov    rdi,QWORD PTR [rbp+0x0]
    0x26df1ae: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26df1b3: sub    rsp,0x8
    0x26df1b7: mov    edx,0x1
    0x26df1bc: mov    ecx,0x0
    0x26df1c1: xor    r8d,r8d
    0x26df1c4: xor    r9d,r9d
    0x26df1c7: mov    rdi,rbx
    0x26df1ca: mov    esi,eax
    0x26df1cc: push   0x0
    0x26df1ce: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x26df1d3: add    rsp,0x10
    0x26df1d7: test   al,al
    0x26df1d9: je     26df180
    0x26df1db: mov    rdi,QWORD PTR [rbp+0x0]
    0x26df1df: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x26df1e4: mov    DWORD PTR [rsp+0xc],eax
    0x26df1e8: mov    eax,DWORD PTR [rsp+0x38]
    0x26df1ec: mov    QWORD PTR [rsp+0x18],rax
    0x26df1f1: mov    r12,QWORD PTR [rsp+0x10]
    0x26df1f6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26df200: add    rbp,0x8
    0x26df204: cmp    rbp,r14
    0x26df207: jne    26df0e0
    0x26df20d: mov    eax,DWORD PTR [rsp+0xc]
    0x26df211: mov    DWORD PTR [r13+0x70],eax
    0x26df215: cmp    eax,0xffffffff
    0x26df218: jne    26dec9a
    0x26df21e: mov    ebx,0x4
    0x26df223: jmp    26df40b
    0x26df228: mov    DWORD PTR [r13+0x70],0xffffffff
    0x26df230: mov    ebx,0x4
    0x26df235: jmp    26df40b
    0x26df23a: mov    rdi,rbx
    0x26df23d: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x26df242: test   rax,rax
    0x26df245: je     26df2ae
    0x26df247: mov    rdi,rbx
    0x26df24a: call   1e9b740 <GameCore::Definition::Building::GetPrereqDistrictReference() const@plt>
    0x26df24f: mov    rdi,rax
    0x26df252: call   1f3df00 <GameCore::Definition::District::GetCollectionIndex() const@plt>
    0x26df257: mov    ebx,eax
    0x26df259: mov    rax,QWORD PTR [rbp+0x0]
    0x26df25d: mov    rdi,rbp
    0x26df260: call   QWORD PTR [rax+0x38]
    0x26df263: mov    rdi,rax
    0x26df266: call   1f985f0 <GameCore::Map::Plot::CityAttributes::GetDistrictType() const@plt>
    0x26df26b: cmp    eax,ebx
    0x26df26d: je     26df39a
    0x26df273: mov    rdi,QWORD PTR [rsp+0x10]
    0x26df278: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26df27d: sub    rsp,0x8
    0x26df281: mov    r8d,0x0
    0x26df287: mov    r9d,0x0
    0x26df28d: mov    rdi,r15
    0x26df290: mov    rsi,rbp
    0x26df293: mov    edx,ebx
    0x26df295: mov    ecx,eax
    0x26df297: push   0x0
    0x26df299: push   0x0
    0x26df29b: push   0x0
    0x26df29d: call   1faffe0 <GameCore::Map::Improvement::Builder::CanHaveDistrict(GameCore::Map::Plot::Instance const*, GameCore::DistrictTypes, GameCore::PlayerTypes, bool, bool, bool, bool, GameCore::City::Instance const*) const@plt>
    0x26df2a2: add    rsp,0x20
    0x26df2a6: test   al,al
    0x26df2a8: jne    26df39a
    0x26df2ae: cmp    r12d,0xffffffff
    0x26df2b2: je     26df2d5
    0x26df2b4: mov    rdi,QWORD PTR [rsp+0x10]
    0x26df2b9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26df2be: xor    r8d,r8d
    0x26df2c1: mov    rdi,r15
    0x26df2c4: mov    rsi,rbp
    0x26df2c7: mov    edx,r12d
    0x26df2ca: mov    ecx,eax
    0x26df2cc: call   1e3fb40 <GameCore::Map::Improvement::Builder::CanHaveImprovement(GameCore::Map::Plot::Instance const*, GameCore::ImprovementTypes, GameCore::PlayerTypes, bool) const@plt>
    0x26df2d1: test   al,al
    0x26df2d3: jne    26df2f6
    0x26df2d5: mov    rdi,rbp
    0x26df2d8: call   1fb8c20 <GameCore::Map::Plot::Instance::IsImprovementPillaged() const@plt>
    0x26df2dd: test   al,al
    0x26df2df: je     26df3a1
    0x26df2e5: mov    rdi,rbp
    0x26df2e8: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26df2ed: cmp    r12d,eax
    0x26df2f0: jne    26df3a1
    0x26df2f6: mov    rdi,rbp
    0x26df2f9: call   1fb9140 <GameCore::Map::Plot::Instance::IsImpassable() const@plt>
    0x26df2fe: cmp    QWORD PTR [rsp+0x40],0x0
    0x26df304: je     26df39a
    0x26df30a: test   al,al
    0x26df30c: mov    ebx,0x1
    0x26df311: je     26df40b
    0x26df317: mov    BYTE PTR [rsp+0x20],0x0
    0x26df31c: mov    rdi,QWORD PTR [rsp+0x10]
    0x26df321: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26df326: mov    ebx,eax
    0x26df328: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x26df32d: mov    rcx,QWORD PTR [rsp+0x40]
    0x26df332: mov    QWORD PTR [rsp+0x58],rcx
    0x26df337: mov    DWORD PTR [rsp+0x60],ebx
    0x26df33b: mov    rbx,rax
    0x26df33e: lea    rax,[rsp+0x20]
    0x26df343: mov    QWORD PTR [rsp+0x68],rax
    0x26df348: sub    rsp,0x20
    0x26df34c: mov    rax,QWORD PTR [rsp+0x88]
    0x26df354: mov    QWORD PTR [rsp+0x10],rax
    0x26df359: movups xmm0,XMMWORD PTR [rsp+0x78]
    0x26df35e: movups XMMWORD PTR [rsp],xmm0
    0x26df362: lea    r14,[rsp+0x90]
    0x26df36a: mov    rdi,r14
    0x26df36d: call   26df480 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::function<GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0, void>(GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0)>
    0x26df372: add    rsp,0x20
    0x26df376: mov    edx,0x1
    0x26df37b: mov    rdi,rbx
    0x26df37e: mov    rsi,rbp
    0x26df381: mov    rcx,r14
    0x26df384: call   1e8b0a0 <GameCore::Map::IInstance::IterateRing(GameCore::Map::Plot::Instance const*, unsigned int, std::__1::function<void (GameCore::Map::Plot::Instance const*)>) const@plt>
    0x26df389: lea    rdi,[rsp+0x70]
    0x26df38e: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26df393: mov    ebx,0x1
    0x26df398: jmp    26df40b
    0x26df39a: mov    ebx,0x1
    0x26df39f: jmp    26df40b
    0x26df3a1: mov    rdi,rbp
    0x26df3a4: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26df3a9: cmp    eax,0xffffffff
    0x26df3ac: jne    26df406
    0x26df3ae: mov    rdi,rbp
    0x26df3b1: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x26df3b6: cmp    eax,0xffffffff
    0x26df3b9: je     26df41f
    0x26df3bb: mov    rdi,rbp
    0x26df3be: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x26df3c3: mov    DWORD PTR [r13+0x74],eax
    0x26df3c7: mov    rdi,QWORD PTR [rsp+0x10]
    0x26df3cc: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26df3d1: test   al,al
    0x26df3d3: jne    26df406
    0x26df3d5: mov    rdi,rbp
    0x26df3d8: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x26df3dd: cmp    eax,0xffffffff
    0x26df3e0: jne    26df406
    0x26df3e2: mov    rdi,QWORD PTR [rsp+0x10]
    0x26df3e7: call   1f32e70 <GameCore::Player::Instance::GetResources() const@plt>
    0x26df3ec: mov    rbx,rax
    0x26df3ef: mov    rdi,rbp
    0x26df3f2: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x26df3f7: mov    rdi,rbx
    0x26df3fa: mov    esi,eax
    0x26df3fc: call   1e0f770 <GameCore::Player::Resources::GetVisibleResource(GameCore::ResourceTypes) const@plt>
    0x26df401: cmp    eax,0xffffffff
    0x26df404: je     26df44d
    0x26df406: mov    ebx,0x3
    0x26df40b: mov    eax,ebx
    0x26df40d: add    rsp,0xa8
    0x26df414: pop    rbx
    0x26df415: pop    r12
    0x26df417: pop    r13
    0x26df419: pop    r14
    0x26df41b: pop    r15
    0x26df41d: pop    rbp
    0x26df41e: ret
    0x26df41f: mov    rdi,rbp
    0x26df422: call   1e21ae0 <GameCore::Map::Plot::Instance::GetResourceType() const@plt>
    0x26df427: cmp    eax,0xffffffff
    0x26df42a: je     26df3c7
    0x26df42c: mov    rdi,QWORD PTR [rsp+0x50]
    0x26df431: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26df436: test   rax,rax
    0x26df439: je     26df3c7
    0x26df43b: mov    rdi,QWORD PTR [rsp+0x50]
    0x26df440: call   1e58590 <GameCore::AI::BehaviorTree::SharedData<bool>::Get()@plt>
    0x26df445: mov    BYTE PTR [rax],0x1
    0x26df448: jmp    26df3c7
    0x26df44d: mov    rdi,rbp
    0x26df450: call   1fb8ff8 <GameCore::Map::Plot::Instance::GetImprovementType() const@plt>
    0x26df455: mov    ebx,0x4
    0x26df45a: cmp    eax,0xffffffff
    0x26df45d: jne    26df40b
    0x26df45f: jmp    26df406
    0x26df461: mov    rbx,rax
    0x26df464: lea    rdi,[rsp+0x70]
    0x26df469: call   1f04790 <std::__1::function<void (GameCore::Map::Plot::Instance const*)>::~function()@plt>
    0x26df46e: mov    rdi,rbx
    0x26df471: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26debc0);
}

// XP2 pending 0x26df4b0
const char * CheckPlotNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26df4b0: push   rbp
    0x26df4b1: push   r15
    0x26df4b3: push   r14
    0x26df4b5: push   rbx
    0x26df4b6: push   rax
    0x26df4b7: mov    rbx,rcx
    0x26df4ba: mov    rbp,rdi
    0x26df4bd: lea    rsi,[rip+0x71d88e]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26df4c4: mov    rdi,rbx
    0x26df4c7: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26df4cc: mov    rdi,rbp
    0x26df4cf: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26df4d4: test   rax,rax
    0x26df4d7: je     26df513
    0x26df4d9: mov    rdi,rbp
    0x26df4dc: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26df4e1: mov    r14d,DWORD PTR [rax]
    0x26df4e4: mov    rdi,rbp
    0x26df4e7: call   1e07be0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Get() const@plt>
    0x26df4ec: mov    r15d,DWORD PTR [rax+0x4]
    0x26df4f0: cmp    DWORD PTR [rbp+0x74],0xffffffff
    0x26df4f4: je     26df524
    0x26df4f6: call   1e9cba0 <GameCore::Definitions::GetFeatureDefinitions()@plt>
    0x26df4fb: mov    esi,DWORD PTR [rbp+0x74]
    0x26df4fe: mov    rdi,rax
    0x26df501: call   1e7a770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Feature>::At(unsigned int) const@plt>
    0x26df506: mov    rdi,rax
    0x26df509: call   1e34400 <GameCore::Definition::Feature::GetFeatureType() const@plt>
    0x26df50e: mov    r8,rax
    0x26df511: jmp    26df52b
    0x26df513: lea    rsi,[rip+0x825d9c]        # 2f052b6 <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x86>
    0x26df51a: mov    rdi,rbx
    0x26df51d: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26df522: jmp    26df542
    0x26df524: lea    r8,[rip+0x71d3b6]        # 2dfc8e1 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x111>
    0x26df52b: lea    rsi,[rip+0x825d9c]        # 2f052ce <typeinfo name for GameCore::AI::BehaviorTree::CheckPlotNode::Update(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::ACTION_STATE, bool, GameCore::Player::Instance const&, GameCore::AI::BehaviorTree::BehaviorTree&)::$_0+0x9e>
    0x26df532: xor    eax,eax
    0x26df534: mov    rdi,rbx
    0x26df537: mov    edx,r14d
    0x26df53a: mov    ecx,r15d
    0x26df53d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26df542: mov    rdi,rbx
    0x26df545: add    rsp,0x8
    0x26df549: pop    rbx
    0x26df54a: pop    r14
    0x26df54c: pop    r15
    0x26df54e: pop    rbp
    0x26df54f: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26df4b0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
