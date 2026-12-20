#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/AI/BehaviorTree/AddGoalTechNode.hpp"
#include "GameCore/Player/Instance.hpp"

#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/Resource_Harvest.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"

namespace GameCore::AI::BehaviorTree {

namespace {
template<class T>
T researchGoal(PriorityList<T>& choices) {
    if (choices.empty()) return T{-1};
    std::sort(choices.begin(), choices.end());
    return choices.front().Item;
}
} // namespace

// Linux XP2 RVA 0x26d0000
ACTION_STATE AddGoalTechNode::Update(NodeData& data, const Player::Instance& owner, BehaviorTree& tree) {
    using enum ACTION_STATE;
    using enum BEHAVIOR_TREE_PRIORITY;
    using Simulation::AICities::Progress;
    auto& state = data.get<AddGoalTechData>();
    const auto* units = state.GoalUnits.Get();
    const auto* buildings = state.GoalBuildings.Get();
    const auto* improvements = state.GoalImprovements.Get();
    const auto* point = state.GoalPlot.Get();
    const auto* techs = state.GoalTechs.Get();
    const auto* civics = state.GoalCivics.Get();
    const bool all = !state.PassAll.Get() || *state.PassAll.Get();
    state.PresentValueAlreadyIncluded = false;
    state.ContractOwner = PlayerTypes{owner.GetID()};
    for (auto* id : {&state.TechContract, &state.CivicContract}) {
        auto handle = tree.GetContract(*id);
        if (handle == nullptr) continue;
        switch (handle->GetProgress()) {
        case Progress::CP_INVALID: case Progress::CP_SUBMITTED: case Progress::CP_FAILED: case Progress::CP_COMPLETED:
            tree.RemoveContract(handle->GetId());
            handle.Release();
            *id = 0;
            break;
        case Progress::CP_IN_PROGRESS: return BT_RUNNING;
        default: break;
        }
    }
    if (state.TechToResearch == TechTypes{0}) state.TechToResearch = TechTypes{-1};
    if (state.CivicToResearch == CivicTypes{0}) state.CivicToResearch = CivicTypes{-1};
    if (!units && !buildings && !improvements && !point && !techs) return BT_ERROR;

    const auto& grants = *tree.manager().grants;
    PriorityList<TechTypes> science;
    PriorityList<CivicTypes> culture;
    if (techs) for (const auto& item : *techs)
        if (!owner.GetTechs()->HasTech(grants.techs, int(item.Item))) science.push_back(item);
    if (civics) for (const auto& item : *civics)
        if (!owner.GetCulture()->HasCivic(grants.civics, int(item.Item))) culture.push_back(item);
    auto requireTech = [&](const Definition::Technology* tech, int turns, BEHAVIOR_TREE_PRIORITY priority) {
        if (!tech || tech->GetCollectionIndex() == UINT32_MAX ||
            owner.GetTechs()->HasTech(grants.techs, tech->GetCollectionIndex())) return false;
        science.emplace_back(TechTypes(tech->GetCollectionIndex()), turns, priority);
        return true;
    };
    auto prerequisites = [&](const auto* row, const auto& item) {
        const bool missing = requireTech(row->GetPrereqTechReference(), item.NumTurns, item.Priority);
        const auto* civic = row->GetPrereqCivicReference();
        if (!civic || civic->GetCollectionIndex() == UINT32_MAX ||
            owner.GetCulture()->HasCivic(grants.civics, civic->GetCollectionIndex())) return missing;
        culture.emplace_back(CivicTypes(civic->GetCollectionIndex()), item.NumTurns, item.Priority);
        return true;
    };
    if (units) for (const auto& item : *units)
        if (prerequisites(Definitions::GetUnitDefinitions().At(unsigned(item.Item)), item) && !all) return BT_SUCCESS;
    if (buildings) for (const auto& item : *buildings)
        if (item.Item != BuildingTypes{-1} &&
            prerequisites(Definitions::GetBuildingDefinitions().At(unsigned(item.Item)), item) && !all)
            return BT_SUCCESS;

    const Definition::Resource* resource = nullptr;
    const Definition::Feature* feature = nullptr;
    if (point && point->IsValid()) {
        const auto& map = *Context::Globals::GetMap();
        const auto* site = map.grid.GetPlot(*point);
        if (!site) return BT_FAILURE;
        const auto& yields = map.GetImprovementYields();
        const auto& tile = yields.plots.at(site->index);
        const int visible = yields.GetVisibleResource(owner.GetID(), tile.resource);
        if (visible != -1) resource = Definitions::GetResourceDefinitions().At(visible);
        if (tile.feature != -1) feature = Definitions::GetFeatureDefinitions().At(tile.feature);
    }
    if (improvements) for (const auto& item : *improvements) {
        const auto* row = Definitions::GetImprovementDefinitions().At(unsigned(item.Item));
        bool missing = prerequisites(row, item);
        bool removeFeature = true;
        if (resource) {
            bool harvest = true;
            for (const auto* link : row->GetValidResources()) {
                if (!link || link->GetResourceReference() != resource) continue;
                harvest = false;
                removeFeature = link->IsMustRemoveFeature();
                break;
            }
            if (harvest) {
                if (resource->GetHarvests().GetCount() == 0) return BT_FAILURE;
                for (const auto* yield : resource->GetHarvests())
                    if (yield && requireTech(yield->GetPrereqTechReference(), item.NumTurns, item.Priority)) missing = true;
            }
        }
        if (feature && removeFeature && !row->GetValidFeatures().Contains(feature)) {
            if (!feature->IsRemovable()) return BT_FAILURE;
            if (requireTech(feature->GetRemoveTechReference(), item.NumTurns, item.Priority)) missing = true;
        }
        if (missing && !all) return BT_SUCCESS;
    }

    // The plot itself contributes goals even without an improvement list.
    // XP2 uses the last valid resource link for this feature-removal test.
    bool removeFeature = true;
    if (resource) for (const auto* link : resource->GetImprovementCollection()) {
        const auto* row = link->GetImprovementReference();
        if (row->GetPrereqTech()) requireTech(row->GetPrereqTechReference(), -1, BTP_NO_PRIORITY);
        removeFeature = link->IsMustRemoveFeature();
    }
    if (feature && removeFeature && feature->IsRemovable())
        requireTech(feature->GetRemoveTechReference(), -1, BTP_NO_PRIORITY);
    state.TechToResearch = researchGoal(science);
    state.CivicToResearch = researchGoal(culture);
    return state.TechToResearch == TechTypes{-1} && state.CivicToResearch == CivicTypes{-1} ? BT_SUCCESS : BT_RUNNING;
}

// XP2 pending 0x26d0cb0
const char * AddGoalTechNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d0cb0: push   r15
    0x26d0cb2: push   r14
    0x26d0cb4: push   r13
    0x26d0cb6: push   r12
    0x26d0cb8: push   rbx
    0x26d0cb9: sub    rsp,0x10
    0x26d0cbd: mov    r12,rcx
    0x26d0cc0: mov    r14,rdx
    0x26d0cc3: mov    r15,rdi
    0x26d0cc6: mov    edx,DWORD PTR [r15+0x94]
    0x26d0ccd: mov    rbx,rsp
    0x26d0cd0: mov    rdi,rbx
    0x26d0cd3: mov    rsi,r14
    0x26d0cd6: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26d0cdb: mov    rdi,rbx
    0x26d0cde: call   1fb4f70 <GameCore::AI::Control::TechResearchContract const* GameCore::AI::Control::Handle::As<GameCore::AI::Control::TechResearchContract>() const@plt>
    0x26d0ce3: mov    rbx,rax
    0x26d0ce6: mov    rdi,rsp
    0x26d0ce9: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0cee: lea    rsi,[rip+0x72c05d]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26d0cf5: mov    rdi,r12
    0x26d0cf8: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d0cfd: test   rbx,rbx
    0x26d0d00: je     26d0d94
    0x26d0d06: mov    rdi,rbx
    0x26d0d09: call   1f69270 <GameCore::AI::Control::TechResearchContract::GetTech() const@plt>
    0x26d0d0e: cmp    eax,0xffffffff
    0x26d0d11: je     26d0d5c
    0x26d0d13: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x26d0d18: mov    r13,rax
    0x26d0d1b: mov    rdi,rbx
    0x26d0d1e: call   1f69270 <GameCore::AI::Control::TechResearchContract::GetTech() const@plt>
    0x26d0d23: mov    rdi,r13
    0x26d0d26: mov    esi,eax
    0x26d0d28: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x26d0d2d: test   rax,rax
    0x26d0d30: je     26d0d5c
    0x26d0d32: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x26d0d37: mov    r13,rax
    0x26d0d3a: mov    rdi,rbx
    0x26d0d3d: call   1f69270 <GameCore::AI::Control::TechResearchContract::GetTech() const@plt>
    0x26d0d42: mov    rdi,r13
    0x26d0d45: mov    esi,eax
    0x26d0d47: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x26d0d4c: mov    rdi,rax
    0x26d0d4f: call   1fb7a60 <GameCore::Definition::Technology::GetTechnologyType() const@plt>
    0x26d0d54: mov    rdi,r12
    0x26d0d57: mov    rsi,rax
    0x26d0d5a: jmp    26d0d66
    0x26d0d5c: lea    rsi,[rip+0x833d61]        # 2f04ac4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x584>
    0x26d0d63: mov    rdi,r12
    0x26d0d66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d0d6b: mov    rdi,rbx
    0x26d0d6e: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26d0d73: add    eax,0xfffffffe
    0x26d0d76: cmp    eax,0x5
    0x26d0d79: ja     26d0db7
    0x26d0d7b: lea    rcx,[rip+0x833d12]        # 2f04a94 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x554>
    0x26d0d82: movsxd rax,DWORD PTR [rcx+rax*4]
    0x26d0d86: add    rax,rcx
    0x26d0d89: jmp    rax
    0x26d0d8b: lea    rsi,[rip+0x833d44]        # 2f04ad6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x596>
    0x26d0d92: jmp    26d0dc7
    0x26d0d94: lea    rsi,[rip+0x833d75]        # 2f04b10 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5d0>
    0x26d0d9b: mov    rdi,r12
    0x26d0d9e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d0da3: jmp    26d0dcf
    0x26d0da5: lea    rsi,[rip+0x833d36]        # 2f04ae2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5a2>
    0x26d0dac: jmp    26d0dc7
    0x26d0dae: lea    rsi,[rip+0x833d38]        # 2f04aed <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5ad>
    0x26d0db5: jmp    26d0dc7
    0x26d0db7: lea    rsi,[rip+0x833d41]        # 2f04aff <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5bf>
    0x26d0dbe: jmp    26d0dc7
    0x26d0dc0: lea    rsi,[rip+0x833d31]        # 2f04af8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5b8>
    0x26d0dc7: mov    rdi,r12
    0x26d0dca: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d0dcf: mov    edx,DWORD PTR [r15+0x9c]
    0x26d0dd6: mov    rbx,rsp
    0x26d0dd9: mov    rdi,rbx
    0x26d0ddc: mov    rsi,r14
    0x26d0ddf: call   1fb6410 <GameCore::AI::BehaviorTree::BehaviorTree::GetContract(unsigned int) const@plt>
    0x26d0de4: mov    rdi,rbx
    0x26d0de7: call   1e6b860 <GameCore::AI::Control::CivicResearchContract const* GameCore::AI::Control::Handle::As<GameCore::AI::Control::CivicResearchContract>() const@plt>
    0x26d0dec: mov    rbx,rax
    0x26d0def: mov    rdi,rsp
    0x26d0df2: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0df7: lea    rsi,[rip+0x7c4f41]        # 2e95d3f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60f>
    0x26d0dfe: mov    rdi,r12
    0x26d0e01: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d0e06: test   rbx,rbx
    0x26d0e09: je     26d0e42
    0x26d0e0b: mov    rdi,rbx
    0x26d0e0e: call   1f90040 <GameCore::AI::Control::CivicResearchContract::GetCivic() const@plt>
    0x26d0e13: cmp    eax,0xffffffff
    0x26d0e16: je     26d0e4b
    0x26d0e18: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x26d0e1d: mov    r14,rax
    0x26d0e20: mov    rdi,rbx
    0x26d0e23: call   1f90040 <GameCore::AI::Control::CivicResearchContract::GetCivic() const@plt>
    0x26d0e28: mov    rdi,r14
    0x26d0e2b: mov    esi,eax
    0x26d0e2d: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x26d0e32: mov    rdi,rax
    0x26d0e35: call   1e2ccc0 <GameCore::Definition::Civic::GetCivicType() const@plt>
    0x26d0e3a: mov    rdi,r12
    0x26d0e3d: mov    rsi,rax
    0x26d0e40: jmp    26d0e55
    0x26d0e42: lea    rsi,[rip+0x833cd9]        # 2f04b22 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5e2>
    0x26d0e49: jmp    26d0ea5
    0x26d0e4b: lea    rsi,[rip+0x833c72]        # 2f04ac4 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x584>
    0x26d0e52: mov    rdi,r12
    0x26d0e55: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d0e5a: mov    rdi,rbx
    0x26d0e5d: call   1fae220 <GameCore::AI::Control::Contract::GetProgress() const@plt>
    0x26d0e62: add    eax,0xfffffffe
    0x26d0e65: cmp    eax,0x5
    0x26d0e68: ja     26d0e95
    0x26d0e6a: lea    rcx,[rip+0x833c3b]        # 2f04aac <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x56c>
    0x26d0e71: movsxd rax,DWORD PTR [rcx+rax*4]
    0x26d0e75: add    rax,rcx
    0x26d0e78: jmp    rax
    0x26d0e7a: lea    rsi,[rip+0x833c55]        # 2f04ad6 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x596>
    0x26d0e81: jmp    26d0ea5
    0x26d0e83: lea    rsi,[rip+0x833c58]        # 2f04ae2 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5a2>
    0x26d0e8a: jmp    26d0ea5
    0x26d0e8c: lea    rsi,[rip+0x833c5a]        # 2f04aed <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5ad>
    0x26d0e93: jmp    26d0ea5
    0x26d0e95: lea    rsi,[rip+0x833c63]        # 2f04aff <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5bf>
    0x26d0e9c: jmp    26d0ea5
    0x26d0e9e: lea    rsi,[rip+0x833c53]        # 2f04af8 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x5b8>
    0x26d0ea5: mov    rdi,r12
    0x26d0ea8: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26d0ead: mov    rdi,r12
    0x26d0eb0: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26d0eb5: add    rsp,0x10
    0x26d0eb9: pop    rbx
    0x26d0eba: pop    r12
    0x26d0ebc: pop    r13
    0x26d0ebe: pop    r14
    0x26d0ec0: pop    r15
    0x26d0ec2: ret
    0x26d0ec3: jmp    26d0ec5
    0x26d0ec5: mov    rbx,rax
    0x26d0ec8: mov    rdi,rsp
    0x26d0ecb: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x26d0ed0: mov    rdi,rbx
    0x26d0ed3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d0cb0);
}

// Linux XP2 RVA 0x26d0ee0
void AddGoalTechNode::Execute(NodeData& data, BehaviorTree& tree, Manager&, Player::Instance& player) {
    auto& state = data.get<AddGoalTechData>();
    const int value = state.PresentValue.Get() ? *state.PresentValue.Get() : 0;
    const PlayerTypes owner{player.GetID()};
    auto submit = [&](Control::Handle& handle, IDType& id) {
        tree.ManageContract(handle);
        player.GetAiControlManager().SubmitContract(handle);
        id = handle->GetId();
        if (auto* ids = state.ContractIds.Get()) ids->emplace_back(id, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY);
    };
    const auto* tech = tree.GetContract(state.TechContract).As<Control::TechResearchContract>();
    if (state.TechToResearch != TechTypes{-1} && (!tech || tech->GetTech() != state.TechToResearch)) {
        auto& factory = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory();
        auto handle = factory.CreateContract(Control::ContractType::ResearchTech);
        if (auto* request = handle.As<Control::TechResearchContract>()) {
            handle = request->Initialize(state.TechToResearch, int(tree.GetRequestPriority()), value, owner);
            request->Claim(tree.GetControlId());
            submit(handle, state.TechContract);
        }
    }
    const auto* civic = tree.GetContract(state.CivicContract).As<Control::CivicResearchContract>();
    if (state.CivicToResearch != CivicTypes{-1} && (!civic || civic->GetCivic() != state.CivicToResearch)) {
        auto& factory = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory();
        auto handle = factory.CreateContract(Control::ContractType::ResearchCivic);
        if (auto* request = handle.As<Control::CivicResearchContract>()) {
            handle = request->Initialize(state.CivicToResearch, int(tree.GetRequestPriority()), value, owner);
            submit(handle, state.CivicContract);
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
