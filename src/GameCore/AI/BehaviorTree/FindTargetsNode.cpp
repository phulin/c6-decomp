#include "GameCore/AI/BehaviorTree/FindTargetsNode.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/BehaviorTree/NearestCityJob.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d5c80
GameCore::AI::BehaviorTree::ACTION_STATE FindTargetsNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d5c80: push   rbp
    0x26d5c81: push   r15
    0x26d5c83: push   r14
    0x26d5c85: push   r13
    0x26d5c87: push   r12
    0x26d5c89: push   rbx
    0x26d5c8a: sub    rsp,0xf8
    0x26d5c91: mov    r15,r8
    0x26d5c94: mov    QWORD PTR [rsp+0x18],rcx
    0x26d5c99: mov    rbx,rdi
    0x26d5c9c: lea    rdi,[rbx+0x10]
    0x26d5ca0: call   1ede540 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5ca5: mov    r13,rax
    0x26d5ca8: test   r13,r13
    0x26d5cab: je     26d5cb5
    0x26d5cad: mov    rdi,r13
    0x26d5cb0: call   1e348c0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26d5cb5: lea    rdi,[rbx+0x20]
    0x26d5cb9: call   1f713b0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get()@plt>
    0x26d5cbe: mov    r14,rax
    0x26d5cc1: test   r14,r14
    0x26d5cc4: je     26d5cce
    0x26d5cc6: mov    rdi,r14
    0x26d5cc9: call   1f5d240 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x26d5cce: lea    rbp,[rbx+0x30]
    0x26d5cd2: mov    rdi,rbp
    0x26d5cd5: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d5cda: test   rax,rax
    0x26d5cdd: je     26d5ced
    0x26d5cdf: mov    rdi,rbp
    0x26d5ce2: call   1f4cd10 <GameCore::AI::BehaviorTree::SharedData<int>::Get()@plt>
    0x26d5ce7: mov    DWORD PTR [rax],0x64
    0x26d5ced: mov    rdi,rbx
    0x26d5cf0: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d5cf5: mov    ebp,0x3
    0x26d5cfa: test   rax,rax
    0x26d5cfd: je     26d6172
    0x26d5d03: mov    rdi,rbx
    0x26d5d06: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26d5d0b: cmp    BYTE PTR [rax],0x0
    0x26d5d0e: je     26d6172
    0x26d5d14: mov    QWORD PTR [rsp+0x40],r14
    0x26d5d19: lea    rdi,[rsp+0x98]
    0x26d5d21: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d5d26: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d5d2b: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d5d30: mov    rbx,rax
    0x26d5d33: mov    rdi,r15
    0x26d5d36: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d5d3b: lea    rdx,[rsp+0x98]
    0x26d5d43: mov    rdi,rbx
    0x26d5d46: mov    esi,eax
    0x26d5d48: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d5d4d: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26d5d52: mov    rdi,rax
    0x26d5d55: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x26d5d5a: mov    r12,rax
    0x26d5d5d: lea    rdi,[rsp+0x80]
    0x26d5d65: call   1f46b20 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d5d6a: mov    QWORD PTR [rsp+0x68],r13
    0x26d5d6f: lea    rdi,[rsp+0x98]
    0x26d5d77: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d5d7c: mov    esi,eax
    0x26d5d7e: lea    rdi,[rsp+0x80]
    0x26d5d86: call   1f051b0 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x26d5d8b: lea    rbp,[rsp+0x98]
    0x26d5d93: mov    rdi,rbp
    0x26d5d96: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5d9b: mov    rbx,rax
    0x26d5d9e: mov    rdi,rbp
    0x26d5da1: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d5da6: mov    rbp,rax
    0x26d5da9: cmp    rbx,rbp
    0x26d5dac: je     26d5dfe
    0x26d5dae: lea    r13,[rsp+0x80]
    0x26d5db6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26d5dc0: mov    r15d,DWORD PTR [rbx]
    0x26d5dc3: mov    rdi,r13
    0x26d5dc6: call   1f7b4b0 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::emplace_back()@plt>
    0x26d5dcb: mov    r14,rax
    0x26d5dce: mov    ecx,0xffffffff
    0x26d5dd3: mov    rdi,r14
    0x26d5dd6: mov    rsi,QWORD PTR [rsp+0x18]
    0x26d5ddb: mov    edx,r15d
    0x26d5dde: call   1f82100 <GameCore::AI::BehaviorTree::NearestCityJob::Initialize(GameCore::Player::Instance const&, unsigned int, GameCore::DistrictTypes)@plt>
    0x26d5de3: mov    rdi,r12
    0x26d5de6: mov    rsi,r14
    0x26d5de9: lea    rdx,[rip+0x82ee7e]        # 2f04c6e <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x72e>
    0x26d5df0: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x26d5df5: add    rbx,0x4
    0x26d5df9: cmp    rbp,rbx
    0x26d5dfc: jne    26d5dc0
    0x26d5dfe: mov    rdi,r12
    0x26d5e01: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x26d5e06: mov    rdi,r12
    0x26d5e09: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x26d5e0e: lea    rdi,[rsp+0x10]
    0x26d5e13: xor    esi,esi
    0x26d5e15: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x26d5e1a: lea    rbx,[rsp+0x80]
    0x26d5e22: mov    rdi,rbx
    0x26d5e25: call   1ee06b0 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26d5e2a: mov    rbp,rax
    0x26d5e2d: mov    rdi,rbx
    0x26d5e30: call   1e3ba90 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26d5e35: mov    QWORD PTR [rsp+0x70],rax
    0x26d5e3a: cmp    rbp,rax
    0x26d5e3d: je     26d614b
    0x26d5e43: mov    DWORD PTR [rsp+0x14],0xffffffff
    0x26d5e4b: xor    eax,eax
    0x26d5e4d: mov    QWORD PTR [rsp+0x38],rax
    0x26d5e52: lea    r12,[rsp+0xb0]
    0x26d5e5a: lea    r14,[rsp+0x78]
    0x26d5e5f: mov    DWORD PTR [rsp+0xc],0x0
    0x26d5e67: nop    WORD PTR [rax+rax*1+0x0]
    0x26d5e70: mov    rdi,r12
    0x26d5e73: mov    rsi,rbp
    0x26d5e76: call   1ed52a0 <GameCore::AI::BehaviorTree::NearestCityJob::NearestCityJob(GameCore::AI::BehaviorTree::NearestCityJob const&)@plt>
    0x26d5e7b: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d5e80: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26d5e85: mov    rbx,rax
    0x26d5e88: mov    rdi,r12
    0x26d5e8b: call   1f1d9e0 <GameCore::AI::BehaviorTree::NearestCityJob::GetUnit() const@plt>
    0x26d5e90: mov    rdi,rbx
    0x26d5e93: mov    esi,eax
    0x26d5e95: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26d5e9a: mov    rbx,rax
    0x26d5e9d: test   rbx,rbx
    0x26d5ea0: je     26d60f0
    0x26d5ea6: mov    r15,r14
    0x26d5ea9: lea    r13,[rsp+0x28]
    0x26d5eae: mov    rdi,r13
    0x26d5eb1: mov    rsi,r12
    0x26d5eb4: call   1f8ab30 <GameCore::AI::BehaviorTree::NearestCityJob::GetPlot() const@plt>
    0x26d5eb9: mov    rdi,r13
    0x26d5ebc: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26d5ec1: test   al,al
    0x26d5ec3: je     26d5ef0
    0x26d5ec5: mov    rdi,r13
    0x26d5ec8: mov    rsi,r12
    0x26d5ecb: call   1f8ab30 <GameCore::AI::BehaviorTree::NearestCityJob::GetPlot() const@plt>
    0x26d5ed0: mov    rdi,rbx
    0x26d5ed3: mov    rsi,r13
    0x26d5ed6: call   1e96040 <GameCore::Unit::Instance::SetAiGoal(GameCore::PlotCoord const&)@plt>
    0x26d5edb: mov    al,0x1
    0x26d5edd: mov    DWORD PTR [rsp+0xc],eax
    0x26d5ee1: mov    r14,r15
    0x26d5ee4: jmp    26d60f0
    0x26d5ee9: nop    DWORD PTR [rax+0x0]
    0x26d5ef0: mov    rdi,r12
    0x26d5ef3: call   1f853b0 <GameCore::AI::BehaviorTree::NearestCityJob::GetNeededDistrict() const@plt>
    0x26d5ef8: cmp    eax,0xffffffff
    0x26d5efb: je     26d5f49
    0x26d5efd: mov    esi,0x1
    0x26d5f02: mov    rdi,rbx
    0x26d5f05: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d5f0a: mov    r14,r15
    0x26d5f0d: mov    r15,QWORD PTR [rsp+0x68]
    0x26d5f12: test   r15,r15
    0x26d5f15: je     26d60f0
    0x26d5f1b: mov    rdi,r12
    0x26d5f1e: call   1f853b0 <GameCore::AI::BehaviorTree::NearestCityJob::GetNeededDistrict() const@plt>
    0x26d5f23: mov    edx,0xffffffff
    0x26d5f28: xor    ecx,ecx
    0x26d5f2a: lea    rbx,[rsp+0x28]
    0x26d5f2f: mov    rdi,rbx
    0x26d5f32: mov    esi,eax
    0x26d5f34: call   1ea33e0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>::BehaviorTreePriority(GameCore::DistrictTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d5f39: mov    rdi,r15
    0x26d5f3c: mov    rsi,rbx
    0x26d5f3f: call   1fb39f0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>&&)@plt>
    0x26d5f44: jmp    26d60f0
    0x26d5f49: mov    rdi,r12
    0x26d5f4c: call   1f57db0 <GameCore::AI::BehaviorTree::NearestCityJob::GetNeedsGreatWorkBuilding() const@plt>
    0x26d5f51: test   al,al
    0x26d5f53: mov    r14,r15
    0x26d5f56: je     26d60f0
    0x26d5f5c: mov    esi,0x1
    0x26d5f61: mov    rdi,rbx
    0x26d5f64: call   1f0b140 <GameCore::Unit::Instance::SetProcessedTurn(bool)@plt>
    0x26d5f69: mov    al,0x1
    0x26d5f6b: mov    QWORD PTR [rsp+0x38],rax
    0x26d5f70: cmp    QWORD PTR [rsp+0x40],0x0
    0x26d5f76: je     26d60f0
    0x26d5f7c: mov    rdi,rbx
    0x26d5f7f: call   1ef9b20 <GameCore::Unit::Instance::GetGreatPerson() const@plt>
    0x26d5f84: mov    rdi,rax
    0x26d5f87: call   1f03bd0 <GameCore::Unit::GreatPerson::GetIndividualDefinition() const@plt>
    0x26d5f8c: mov    rdi,rax
    0x26d5f8f: call   1f9ad70 <GameCore::Definition::GreatPersonIndividual::GetGreatWorkCollection() const@plt>
    0x26d5f94: mov    r13,rax
    0x26d5f97: mov    rdi,r13
    0x26d5f9a: call   1e7a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::begin() const@plt>
    0x26d5f9f: mov    rbx,rax
    0x26d5fa2: mov    rdi,r13
    0x26d5fa5: call   1e59a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GreatWork>::end() const@plt>
    0x26d5faa: mov    QWORD PTR [rsp+0x60],rax
    0x26d5faf: cmp    rbx,rax
    0x26d5fb2: je     26d60f0
    0x26d5fb8: mov    rdi,QWORD PTR [rbx]
    0x26d5fbb: test   rdi,rdi
    0x26d5fbe: je     26d60d8
    0x26d5fc4: call   1f2aae0 <GameCore::Definition::GreatWork::GetBuildingCollection() const@plt>
    0x26d5fc9: mov    r13,rax
    0x26d5fcc: mov    rdi,r13
    0x26d5fcf: call   1f385e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::begin() const@plt>
    0x26d5fd4: mov    QWORD PTR [rsp+0x20],rax
    0x26d5fd9: mov    rdi,r13
    0x26d5fdc: call   1fb3a90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::end() const@plt>
    0x26d5fe1: mov    rcx,QWORD PTR [rsp+0x20]
    0x26d5fe6: cmp    rcx,rax
    0x26d5fe9: je     26d60d8
    0x26d5fef: mov    QWORD PTR [rsp+0x58],rbx
    0x26d5ff4: mov    QWORD PTR [rsp+0x50],rax
    0x26d5ff9: mov    rdi,QWORD PTR [rcx]
    0x26d5ffc: test   rdi,rdi
    0x26d5fff: je     26d60cb
    0x26d6005: mov    QWORD PTR [rsp+0x20],rcx
    0x26d600a: call   1e58e50 <GameCore::Definition::Building::GetCollectionIndex() const@plt>
    0x26d600f: mov    r13d,eax
    0x26d6012: mov    rdi,QWORD PTR [rsp+0x18]
    0x26d6017: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x26d601c: mov    rbx,rax
    0x26d601f: mov    rdi,rbx
    0x26d6022: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x26d6027: mov    QWORD PTR [rsp+0x28],rax
    0x26d602c: mov    rdi,rbx
    0x26d602f: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x26d6034: mov    QWORD PTR [rsp+0x48],rax
    0x26d6039: lea    rbx,[rsp+0x28]
    0x26d603e: jmp    26d604d
    0x26d6040: lea    rbx,[rsp+0x28]
    0x26d6045: mov    rdi,rbx
    0x26d6048: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26d604d: mov    rdi,rbx
    0x26d6050: lea    rsi,[rsp+0x48]
    0x26d6055: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26d605a: test   al,al
    0x26d605c: je     26d60b9
    0x26d605e: mov    rdi,rbx
    0x26d6061: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26d6066: mov    rdi,rax
    0x26d6069: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26d606e: mov    rbx,rax
    0x26d6071: xor    edx,edx
    0x26d6073: xor    ecx,ecx
    0x26d6075: mov    rdi,rbx
    0x26d6078: mov    esi,r13d
    0x26d607b: call   1efeff0 <GameCore::AI::CityBuild::GetBestLocationFor(GameCore::BuildingTypes, GameCore::PlotCoord*, FixedPointT<8u>*) const@plt>
    0x26d6080: mov    r14,r15
    0x26d6083: mov    rdi,r14
    0x26d6086: mov    rsi,rbx
    0x26d6089: mov    edx,r13d
    0x26d608c: mov    rcx,rax
    0x26d608f: call   1e52ca0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::BuildingTypes, GameCore::Map::Plot::Instance const*) const@plt>
    0x26d6094: mov    rdi,r14
    0x26d6097: lea    rsi,[rsp+0x10]
    0x26d609c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x26d60a1: test   al,al
    0x26d60a3: je     26d6040
    0x26d60a5: lea    rdi,[rsp+0x10]
    0x26d60aa: mov    rsi,r15
    0x26d60ad: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x26d60b2: mov    DWORD PTR [rsp+0x14],r13d
    0x26d60b7: jmp    26d6040
    0x26d60b9: mov    r14,r15
    0x26d60bc: mov    rbx,QWORD PTR [rsp+0x58]
    0x26d60c1: mov    rcx,QWORD PTR [rsp+0x20]
    0x26d60c6: mov    rax,QWORD PTR [rsp+0x50]
    0x26d60cb: add    rcx,0x8
    0x26d60cf: cmp    rcx,rax
    0x26d60d2: jne    26d5ff9
    0x26d60d8: add    rbx,0x8
    0x26d60dc: cmp    rbx,QWORD PTR [rsp+0x60]
    0x26d60e1: jne    26d5fb8
    0x26d60e7: nop    WORD PTR [rax+rax*1+0x0]
    0x26d60f0: mov    rdi,r12
    0x26d60f3: call   1e147b0 <Platform::Job::~Job()@plt>
    0x26d60f8: add    rbp,0x48
    0x26d60fc: cmp    rbp,QWORD PTR [rsp+0x70]
    0x26d6101: jne    26d5e70
    0x26d6107: mov    esi,DWORD PTR [rsp+0x14]
    0x26d610b: cmp    esi,0xffffffff
    0x26d610e: je     26d6145
    0x26d6110: mov    rbp,QWORD PTR [rsp+0x40]
    0x26d6115: test   rbp,rbp
    0x26d6118: je     26d6145
    0x26d611a: mov    rax,QWORD PTR [rsp+0x38]
    0x26d611f: and    al,0x1
    0x26d6121: je     26d6145
    0x26d6123: lea    rbx,[rsp+0xb0]
    0x26d612b: mov    edx,0xffffffff
    0x26d6130: xor    ecx,ecx
    0x26d6132: mov    rdi,rbx
    0x26d6135: call   1f77ac0 <GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>::BehaviorTreePriority(GameCore::BuildingTypes, int, GameCore::AI::BehaviorTree::BEHAVIOR_TREE_PRIORITY)@plt>
    0x26d613a: mov    rdi,rbp
    0x26d613d: mov    rsi,rbx
    0x26d6140: call   1ea0db0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>&&)@plt>
    0x26d6145: mov    ecx,DWORD PTR [rsp+0xc]
    0x26d6149: jmp    26d614d
    0x26d614b: xor    ecx,ecx
    0x26d614d: add    cl,cl
    0x26d614f: and    cl,0x2
    0x26d6152: xor    cl,0x3
    0x26d6155: movzx  ebp,cl
    0x26d6158: lea    rdi,[rsp+0x80]
    0x26d6160: call   1ea5990 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6165: lea    rdi,[rsp+0x98]
    0x26d616d: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d6172: mov    eax,ebp
    0x26d6174: add    rsp,0xf8
    0x26d617b: pop    rbx
    0x26d617c: pop    r12
    0x26d617e: pop    r13
    0x26d6180: pop    r14
    0x26d6182: pop    r15
    0x26d6184: pop    rbp
    0x26d6185: ret
    0x26d6186: jmp    26d61b8
    0x26d6188: jmp    26d61b8
    0x26d618a: mov    rbx,rax
    0x26d618d: jmp    26d61c8
    0x26d618f: mov    rbx,rax
    0x26d6192: jmp    26d61c8
    0x26d6194: jmp    26d61b8
    0x26d6196: jmp    26d61a6
    0x26d6198: jmp    26d61a6
    0x26d619a: jmp    26d61a6
    0x26d619c: jmp    26d61a6
    0x26d619e: jmp    26d61a6
    0x26d61a0: jmp    26d61a6
    0x26d61a2: jmp    26d61a6
    0x26d61a4: jmp    26d61b8
    0x26d61a6: mov    rbx,rax
    0x26d61a9: lea    rdi,[rsp+0xb0]
    0x26d61b1: call   1e147b0 <Platform::Job::~Job()@plt>
    0x26d61b6: jmp    26d61bb
    0x26d61b8: mov    rbx,rax
    0x26d61bb: lea    rdi,[rsp+0x80]
    0x26d61c3: call   1ea5990 <Types::Vector<GameCore::AI::BehaviorTree::NearestCityJob, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d61c8: lea    rdi,[rsp+0x98]
    0x26d61d0: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d61d5: mov    rdi,rbx
    0x26d61d8: call   1f76d40 <_Unwind_Resume@plt>
    */
    using enum ACTION_STATE;
    auto& request = data.get<FindTargetsData>();
    auto* districts = request.District.Get();
    if (districts) districts->clear();
    auto* buildings = request.Buildings.Get();
    if (buildings) buildings->clear();
    if (request.ContractValue.Get()) *request.ContractValue.Get() = 100;
    if (!request.NearestOwnedCity.Get() || !*request.NearestOwnedCity.Get()) return BT_FAILURE;

    std::vector<unsigned> ids;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ids);
    auto& manager = currentTree.manager();
    if (!manager.game || !manager.game->global_ai || !manager.grants)
        throw std::logic_error("target search needs global AI and a live unit roster");
    auto& ai = manager.game->GetGlobalAi();
    std::vector<NearestCityJob> jobs;
    jobs.reserve(ids.size());
    for (auto id : ids) {
        auto& job = jobs.emplace_back();
        job.Initialize(owner, id, DistrictTypes{-1});
        ai.SubmitJob(job, "Nearest City Search");
    }
    ai.RunJobs();
    ai.WaitForJobs();

    bool found = false;
    const auto roster = manager.grants->players.find(owner.GetID());
    if (roster == manager.grants->players.end()) return BT_FAILURE;
    for (auto job : jobs) {
        auto* unit = roster->second.FindByID(job.GetUnit());
        if (!unit) continue;
        if (job.GetPlot().IsValid()) {
            unit->SetAiGoal(job.GetPlot());
            found = true;
        } else if (job.GetNeededDistrict() != DistrictTypes{-1} || job.GetNeedsGreatWorkBuilding()) {
            // Only the pending Great Person search produces these results.
            xp2::unimplemented(0x26d5c80);
        }
    }
    return found ? BT_SUCCESS : BT_FAILURE;
}

// XP2 pending 0x26d61e0
const char * FindTargetsNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d61e0: lea    rax,[rip+0x726b6b]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d61e7: ret
    */
    xp2::unimplemented(0x26d61e0);
}

} // namespace GameCore::AI::BehaviorTree
