#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/BehaviorTree/DecodeTriggerNode.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Operations/Movement.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26db490
ACTION_STATE DecodeTriggerNode::Update(NodeData& data, ACTION_STATE, bool,
                                       const Player::Instance& owner, BehaviorTree& currentTree) {
    using enum ACTION_STATE;
    using enum BEHAVIOR_TREE_PRIORITY;
    auto& out = data.get<DecodeTriggerData>();
    auto* units = out.OutputUnits.Get();
    auto* buildings = out.OutputBuildings.Get();
    auto* improvements = out.OutputImprovements.Get();
    auto* districts = out.OutputDistricts.Get();
    auto* cityId = out.OutputCity.Get();
    auto* location = out.OutputLocation.Get();
    auto* techs = out.OutputTech.Get();
    auto* civics = out.OutputCivic.Get();
    int local{};
    auto* output = out.OutputPresentValue.Get();
    int& value = output ? *output : local;
    value = 0;
    const auto& trigger = currentTree.GetTrigger();
    auto add = [&](int amount) { value = int(unsigned(value) + unsigned(amount)); };
    add(trigger.ExpectedBonusValue);
    bool decoded = false, cityChosen = false, locationChosen = false;
    const auto* plot = trigger.Plot ? &trigger.Plot->plot : nullptr;
    // A specified city contributes its signed bid. Searches start at zero and
    // compare Q8 values before converting each item separately to an integer.
    auto addBid = [&](auto bid) {
        int best = 0;
        if (trigger.City) best = bid(trigger.City->GetCityBuildAI());
        else for (const auto& [id, city] : owner.GetCities()->GetList()) {
            if (best <= bid(city.GetCityBuildAI()))
                best = bid(city.GetCityBuildAI());
        }
        add(FixedPointT<8>::AsInt(best));
    };
    if (units) {
        units->clear();
        for (auto type : {trigger.Unit1, trigger.Unit2}) {
            if (int(type) == -1) continue;
            const bool owned = owner.GetUnits()->GetNumUnitsOfType(int(type)) > 0;
            units->emplace_back(type, -1, owned ? BTP_LOW_PRIORITY : BTP_HIGH_PRIORITY);
            addBid([&](const CityBuild& ai) { return ai.UnitValue(int(type)); });
            decoded = true;
        }
    }

    if (buildings) {
        buildings->clear();
        if (int(trigger.Building) != -1) {
            if (districts && trigger.City) {
                const auto* row = Definitions::GetBuildingDefinitions().At(unsigned(trigger.Building));
                if (const auto* adjacent = row->GetAdjacentDistrictReference()) {
                    const auto type = DistrictTypes(adjacent->GetCollectionIndex());
                    if (trigger.City->GetDistricts().production->GetNumDistrictsOfType(int(type), false, true)) {
                        districts->emplace_back(type, -1, BTP_NO_PRIORITY);
                        const auto& ai = trigger.City->GetCityBuildAI();
                        if (location && ai.GetBestLocationFor(type, false)) {
                            *location = ai.GetBestLocationFor(type, false)->GetLocation();
                            locationChosen = true;
                        }
                    }
                }
                // Without a trigger plot this branch preserves the existing point.
                if (!plot) locationChosen = true;
                for (const auto* prereq : row->GetPrereqBuildingCollection())
                    if (prereq) buildings->emplace_back(BuildingTypes(prereq->GetCollectionIndex()), -1, BTP_NO_PRIORITY);
            } else {
                buildings->emplace_back(trigger.Building, -1, BTP_NO_PRIORITY);
                if (location && plot) {
                    *location = plot->GetLocation();
                    locationChosen = true;
                }
                decoded = true;
                if (!trigger.Count)
                    addBid([&](const CityBuild& ai) { return ai.BestExpectedYieldFor(trigger.Building).GetRaw(); });
            }
        }
    }

    if (improvements) {
        improvements->clear();
        if (int(trigger.Improvement) != -1) {
            const auto type = int(trigger.Improvement);
            int best = 0;
            if (trigger.City) best = trigger.City->GetCityBuildAI().ImprovementValue(type, plot);
            else for (const auto& [id, city] : owner.GetCities()->GetList()) {
                const auto& ai = city.GetCityBuildAI();
                const int bid = ai.ImprovementValue(type, plot);
                const auto* site = ai.GetBestLocationFor(type, -1, false);
                if (!site) continue;
                best = std::max(best, bid);
                // Explicit improvements replace the city on ties. The location
                // write is nested under the city output in the image.
                if (best == bid && best > Simulation::AICities::invalid_value && cityId) {
                    *cityId = city.GetID();
                    cityChosen = true;
                    if (location) {
                        *location = site->GetLocation();
                        locationChosen = true;
                    }
                }
            }
            add(FixedPointT<8>::AsInt(best));
            improvements->emplace_back(trigger.Improvement, -1, BTP_NO_PRIORITY);
            decoded = true;
        } else if (trigger.BestImprovement) {
            int best = 0, type = -1;
            auto consider = [&](const CityBuild& ai) {
                int candidate = ai.GetBestImprovementToMake();
                const auto* site = ai.GetBestLocationFor(candidate, -1, false);
                if (trigger.City && candidate == -1) return;
                int bid = ai.ImprovementValue(candidate, site);
                if (!trigger.City && (candidate == -1 || !site || bid <= best)) return;
                best = bid;
                type = candidate;
                if (location && site) {
                    *location = site->GetLocation();
                    locationChosen = true;
                }
            };
            if (trigger.City) consider(trigger.City->GetCityBuildAI());
            else for (const auto& [id, city] : owner.GetCities()->GetList()) consider(city.GetCityBuildAI());
            if (type != -1) {
                improvements->emplace_back(ImprovementTypes(type), -1, BTP_NO_PRIORITY);
                add(FixedPointT<8>::AsInt(best));
                decoded = true;
            }
        }
    }

    // Binding a building list suppresses both the district reset and direct bid.
    if (!buildings && districts) {
        districts->clear();
        if (int(trigger.District) != -1) {
            addBid([&](const CityBuild& ai) { return ai.DistrictValue(int(trigger.District), plot); });
            districts->emplace_back(trigger.District, -1, BTP_NO_PRIORITY);
            decoded = true;
        }
    }
    if (cityId && !cityChosen) {
        *cityId = UINT32_MAX;
        if (trigger.City) {
            *cityId = trigger.City->GetID();
            decoded = true;
        }
    }
    if (location && !locationChosen) {
        *location = PlotCoord::Default();
        if (plot) {
            *location = plot->GetLocation();
            decoded = true;
        }
    }
    auto research = [&](auto* list, auto type, auto prereq) {
        if (!list) return;
        list->clear();
        if (int(type) != -1) {
            list->emplace_back(type, -1, BTP_NO_PRIORITY);
            decoded = true;
        }
        if (!districts) return;
        for (const auto& item : *districts) {
            const auto* district = Definitions::GetDistrictDefinitions().At(unsigned(item.Item));
            if (const auto* required = prereq(*district)) {
                list->emplace_back(decltype(type)(required->GetCollectionIndex()), -1, BTP_NO_PRIORITY);
                decoded = true;
            }
        }
    };
    research(techs, trigger.Technology, [](const auto& d) { return d.GetPrereqTechReference(); });
    research(civics, trigger.Civic, [](const auto& d) { return d.GetPrereqCivicReference(); });

    if (!trigger.UnitList.empty()) {
        auto& game = *owner.game;
        Unit::Commands::Request request;
        Unit::Commands::ExitFormation::MakeRequests(*game.commands, request);
        for (unsigned id : trigger.UnitList) {
            auto* unit = owner.roster->grants.FindByID(id);
            if (!unit || unit->operations.IsDelayedDeath()) continue;
            const auto* formation = owner.GetUnits()->movement.GetFormation(id);
            if (formation && Simulation::FormationCommands::GetUnitCount(*formation) >= 2) {
                auto& operations = game.commands->worlds.formation->operations(*unit);
                Simulation::UnitCommands::Actor actor{operations, *unit, nullptr, &game.processor};
                if (game.commands->CanStart(actor, request, false, nullptr))
                    game.commands->Start(actor, request);
            }
            unit->SetAiController(currentTree.GetControlId());
            if (auto* control = owner.ai_control) {
                if (auto* view = control->findUnit(id)) view->controller = unit->GetAiController();
                else control->trackUpgrade(*unit);
            }
            decoded = true;
        }
    }
    if (trigger.Count) add(trigger.Count);
    else if (!decoded && value <= 0) return BT_FAILURE;
    FixedPointT<8> presentValue;
    presentValue = value;
    currentTree.SetPresentValue(presentValue);
    return BT_SUCCESS;
}

// XP2 pending 0x26dc6a0
const char * DecodeTriggerNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26dc6a0: push   rbp
    0x26dc6a1: push   r15
    0x26dc6a3: push   r14
    0x26dc6a5: push   r13
    0x26dc6a7: push   r12
    0x26dc6a9: push   rbx
    0x26dc6aa: sub    rsp,0x18
    0x26dc6ae: mov    r13,rcx
    0x26dc6b1: mov    r14,rdi
    0x26dc6b4: call   1ed3cd0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26dc6b9: mov    rbp,rax
    0x26dc6bc: lea    rdi,[r14+0x10]
    0x26dc6c0: call   1e71d70 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26dc6c5: mov    rbx,rax
    0x26dc6c8: lea    rdi,[r14+0x20]
    0x26dc6cc: call   1fa61c0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26dc6d1: mov    QWORD PTR [rsp+0x8],rax
    0x26dc6d6: lea    rdi,[r14+0x30]
    0x26dc6da: call   1e51c70 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Get() const@plt>
    0x26dc6df: mov    QWORD PTR [rsp+0x10],rax
    0x26dc6e4: lea    rsi,[rip+0x720667]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x26dc6eb: mov    rdi,r13
    0x26dc6ee: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26dc6f3: mov    rdi,rsp
    0x26dc6f6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x26dc6fb: test   rbp,rbp
    0x26dc6fe: je     26dc771
    0x26dc700: mov    rdi,rbp
    0x26dc703: call   1e07f30 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26dc708: mov    r15,rax
    0x26dc70b: mov    rdi,rbp
    0x26dc70e: call   1e15cb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc713: cmp    r15,rax
    0x26dc716: je     26dc771
    0x26dc718: mov    r12,rsp
    0x26dc71b: nop    DWORD PTR [rax+rax*1+0x0]
    0x26dc720: cmp    DWORD PTR [r15],0xffffffff
    0x26dc724: je     26dc760
    0x26dc726: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26dc72b: mov    esi,DWORD PTR [r15]
    0x26dc72e: mov    rdi,rax
    0x26dc731: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x26dc736: mov    rdi,rax
    0x26dc739: call   1fb4f50 <GameCore::Definition::Unit::GetUnitType() const@plt>
    0x26dc73e: mov    rcx,rax
    0x26dc741: xor    eax,eax
    0x26dc743: mov    rdi,r12
    0x26dc746: lea    rsi,[rip+0x828898]        # 2f04fe5 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x125>
    0x26dc74d: mov    rdx,rcx
    0x26dc750: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dc755: mov    rdi,r13
    0x26dc758: mov    rsi,r12
    0x26dc75b: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dc760: add    r15,0xc
    0x26dc764: mov    rdi,rbp
    0x26dc767: call   1e15cb0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc76c: cmp    r15,rax
    0x26dc76f: jne    26dc720
    0x26dc771: test   rbx,rbx
    0x26dc774: je     26dc7ed
    0x26dc776: mov    rdi,rbx
    0x26dc779: call   1e932e0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26dc77e: mov    rbp,rax
    0x26dc781: mov    rdi,rbx
    0x26dc784: call   1e201d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc789: cmp    rbp,rax
    0x26dc78c: je     26dc7ed
    0x26dc78e: lea    r15,[rip+0x82885b]        # 2f04ff0 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x130>
    0x26dc795: mov    r12,rsp
    0x26dc798: nop    DWORD PTR [rax+rax*1+0x0]
    0x26dc7a0: cmp    DWORD PTR [rbp+0x0],0xffffffff
    0x26dc7a4: je     26dc7dc
    0x26dc7a6: call   1e7c250 <GameCore::Definitions::GetBuildingDefinitions()@plt>
    0x26dc7ab: mov    esi,DWORD PTR [rbp+0x0]
    0x26dc7ae: mov    rdi,rax
    0x26dc7b1: call   1e931b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>::At(unsigned int) const@plt>
    0x26dc7b6: mov    rdi,rax
    0x26dc7b9: call   1e8b210 <GameCore::Definition::Building::GetBuildingType() const@plt>
    0x26dc7be: mov    rcx,rax
    0x26dc7c1: xor    eax,eax
    0x26dc7c3: mov    rdi,r12
    0x26dc7c6: mov    rsi,r15
    0x26dc7c9: mov    rdx,rcx
    0x26dc7cc: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dc7d1: mov    rdi,r13
    0x26dc7d4: mov    rsi,r12
    0x26dc7d7: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dc7dc: add    rbp,0xc
    0x26dc7e0: mov    rdi,rbx
    0x26dc7e3: call   1e201d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc7e8: cmp    rbp,rax
    0x26dc7eb: jne    26dc7a0
    0x26dc7ed: cmp    QWORD PTR [rsp+0x8],0x0
    0x26dc7f3: mov    r15,QWORD PTR [rsp+0x10]
    0x26dc7f8: je     26dc87d
    0x26dc7fe: mov    rbp,QWORD PTR [rsp+0x8]
    0x26dc803: mov    rdi,rbp
    0x26dc806: call   1e07740 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26dc80b: mov    rbx,rax
    0x26dc80e: mov    rdi,rbp
    0x26dc811: call   1e2b010 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc816: cmp    rbx,rax
    0x26dc819: je     26dc87d
    0x26dc81b: lea    rbp,[rip+0x8287dd]        # 2f04fff <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x13f>
    0x26dc822: mov    r12,rsp
    0x26dc825: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26dc830: cmp    DWORD PTR [rbx],0xffffffff
    0x26dc833: je     26dc86a
    0x26dc835: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26dc83a: mov    esi,DWORD PTR [rbx]
    0x26dc83c: mov    rdi,rax
    0x26dc83f: call   1ea5480 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement>::At(unsigned int) const@plt>
    0x26dc844: mov    rdi,rax
    0x26dc847: call   1e05ac0 <GameCore::Definition::Improvement::GetImprovementType() const@plt>
    0x26dc84c: mov    rcx,rax
    0x26dc84f: xor    eax,eax
    0x26dc851: mov    rdi,r12
    0x26dc854: mov    rsi,rbp
    0x26dc857: mov    rdx,rcx
    0x26dc85a: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dc85f: mov    rdi,r13
    0x26dc862: mov    rsi,r12
    0x26dc865: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dc86a: add    rbx,0xc
    0x26dc86e: mov    rdi,QWORD PTR [rsp+0x8]
    0x26dc873: call   1e2b010 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc878: cmp    rbx,rax
    0x26dc87b: jne    26dc830
    0x26dc87d: test   r15,r15
    0x26dc880: je     26dc8fb
    0x26dc882: mov    rdi,r15
    0x26dc885: call   1f6e7d0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26dc88a: mov    rbx,rax
    0x26dc88d: mov    rdi,r15
    0x26dc890: call   1f78ac0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc895: cmp    rbx,rax
    0x26dc898: je     26dc8fb
    0x26dc89a: lea    rbp,[rip+0x82876c]        # 2f0500d <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x14d>
    0x26dc8a1: mov    r12,rsp
    0x26dc8a4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26dc8b0: cmp    DWORD PTR [rbx],0xffffffff
    0x26dc8b3: je     26dc8ea
    0x26dc8b5: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26dc8ba: mov    esi,DWORD PTR [rbx]
    0x26dc8bc: mov    rdi,rax
    0x26dc8bf: call   1ecc450 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>::At(unsigned int) const@plt>
    0x26dc8c4: mov    rdi,rax
    0x26dc8c7: call   1e5d3e0 <GameCore::Definition::District::GetDistrictType() const@plt>
    0x26dc8cc: mov    rcx,rax
    0x26dc8cf: xor    eax,eax
    0x26dc8d1: mov    rdi,r12
    0x26dc8d4: mov    rsi,rbp
    0x26dc8d7: mov    rdx,rcx
    0x26dc8da: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dc8df: mov    rdi,r13
    0x26dc8e2: mov    rsi,r12
    0x26dc8e5: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dc8ea: add    rbx,0xc
    0x26dc8ee: mov    rdi,r15
    0x26dc8f1: call   1f78ac0 <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26dc8f6: cmp    rbx,rax
    0x26dc8f9: jne    26dc8b0
    0x26dc8fb: sub    r14,0xffffffffffffff80
    0x26dc8ff: mov    rdi,r14
    0x26dc902: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26dc907: test   rax,rax
    0x26dc90a: je     26dc934
    0x26dc90c: mov    rdi,r14
    0x26dc90f: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26dc914: mov    edx,DWORD PTR [rax]
    0x26dc916: lea    rsi,[rip+0x828708]        # 2f05025 <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x165>
    0x26dc91d: mov    rdi,rsp
    0x26dc920: xor    eax,eax
    0x26dc922: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26dc927: mov    rsi,rsp
    0x26dc92a: mov    rdi,r13
    0x26dc92d: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x26dc932: jmp    26dc943
    0x26dc934: lea    rsi,[rip+0x8286e1]        # 2f0501c <typeinfo name for GameCore::AI::BehaviorTree::NearestCityJob+0x15c>
    0x26dc93b: mov    rdi,r13
    0x26dc93e: call   1f2b2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=(char const*)@plt>
    0x26dc943: mov    rdi,r13
    0x26dc946: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26dc94b: mov    rbx,rax
    0x26dc94e: mov    rdi,rsp
    0x26dc951: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dc956: mov    rax,rbx
    0x26dc959: add    rsp,0x18
    0x26dc95d: pop    rbx
    0x26dc95e: pop    r12
    0x26dc960: pop    r13
    0x26dc962: pop    r14
    0x26dc964: pop    r15
    0x26dc966: pop    rbp
    0x26dc967: ret
    0x26dc968: jmp    26dc970
    0x26dc96a: jmp    26dc970
    0x26dc96c: jmp    26dc970
    0x26dc96e: jmp    26dc970
    0x26dc970: mov    rbx,rax
    0x26dc973: mov    rdi,rsp
    0x26dc976: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x26dc97b: mov    rdi,rbx
    0x26dc97e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26dc6a0);
}

} // namespace GameCore::AI::BehaviorTree
