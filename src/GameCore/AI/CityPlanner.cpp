#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/AI/CityPlanner.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include <algorithm>
#include <array>
#include "GameCore/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/AI/GlobalAi.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fe2510
GameCore::AI::BuildingPreference CityPlanner::GetDistrictPreference(GameCore::DistrictTypes district) const {
    const int value = m_districtPreferences[static_cast<unsigned>(district)];
    return BuildingPreference{(value > 0) - (value < 0)};
}

// Linux XP2 RVA 0x1fe5030
GameCore::AI::BuildingPreference CityPlanner::GetWonderPreference(GameCore::BuildingTypes wonder) const {
    const int value = m_wonderPreferences[static_cast<unsigned>(wonder)];
    return BuildingPreference{(value > 0) - (value < 0)};
}

// Linux XP2 RVA 0x21127e0
::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & CityPlanner::EditDistrictPreferences() {
    return m_districtPreferences;
}

// Linux XP2 RVA 0x21135a0
CityPlanner::CityEvaluation & CityPlanner::GetSettlePreferences() {
    return m_settlePreferences;
}

// Linux XP2 RVA 0x211ea90
void CityPlanner::Initialize(Player::Instance* player) {
    Uninitialize();
    m_player = player;
    m_turnsSinceCityFounding = 0;
    if (GlobalAi::HasAiPersonality(player)) {
        const auto leader = GlobalAi::GetLeaderType(player);
        if (leader != LeaderTypes{-1}) {
            const auto* name = Definitions::GetLeaderDefinitions().At(static_cast<unsigned>(leader))->GetLeaderType();
            auto& ai = Context::Globals::GetGame()->GetGlobalAi();
            const auto apply = [&](auto& handler, auto& list) {
                handler.ExecuteLeaderQuery(list, name, CivilizationTypes{player->GetCivilizationType(player->game->config)},
                                           HandicapTypes{player->difficulty});
            };
            apply(ai.GetWondersHandler(), m_wonderPreferences);
            apply(ai.GetDistrictsHandler(), m_districtPreferences);
            apply(ai.GetCitySpecializationHandler(), m_defaultCitySpecializationOffsets);
            apply(ai.GetCitySiteHandler(), m_settlePreferences);
        } else {
            m_wonderPreferences.clear();
            m_wonderPreferences.resize(Definitions::GetBuildingDefinitions().GetCount());
            m_districtPreferences.clear();
            m_districtPreferences.resize(Definitions::GetDistrictDefinitions().GetCount());
        }
    }
    m_expansionScore = 0;
}

// XP2 pending 0x211ecc0
AutoVariableString CityPlanner::toString() const {
    /* XP2 assembly
    0x211ecc0: push   r14
    0x211ecc2: push   rbx
    0x211ecc3: push   rax
    0x211ecc4: mov    r14,rsi
    0x211ecc7: mov    rbx,rdi
    0x211ecca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x211eccf: mov    esi,0x40
    0x211ecd4: mov    rdi,rbx
    0x211ecd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x211ecdc: mov    edx,DWORD PTR [r14+0x8]
    0x211ece0: mov    ecx,DWORD PTR [r14+0xc]
    0x211ece4: lea    rsi,[rip+0xd0921f]        # 2e27f0a <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0xca>
    0x211eceb: xor    eax,eax
    0x211eced: mov    rdi,rbx
    0x211ecf0: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x211ecf5: lea    rsi,[r14+0x28]
    0x211ecf9: mov    rdi,rbx
    0x211ecfc: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211ed01: lea    rsi,[rip+0xcdeeea]        # 2dfdbf2 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0xc2>
    0x211ed08: mov    rdi,rbx
    0x211ed0b: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x211ed10: lea    rsi,[r14+0x40]
    0x211ed14: mov    rdi,rbx
    0x211ed17: call   1e1e620 <AutoVariableString& AutoVariable::toStringVec<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > >(AutoVariableString&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211ed1c: lea    rsi,[rip+0xd0921b]        # 2e27f3e <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0xfe>
    0x211ed23: mov    rdi,rbx
    0x211ed26: call   1f84650 <eastl::basic_string<char, eastl::allocator>::append(char const*)@plt>
    0x211ed2b: add    r14,0x10
    0x211ed2f: mov    rdi,rbx
    0x211ed32: mov    rsi,r14
    0x211ed35: call   1f631c0 <AutoVariableString& operator<< <GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >(AutoVariableString&, Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x211ed3a: mov    rax,rbx
    0x211ed3d: add    rsp,0x8
    0x211ed41: pop    rbx
    0x211ed42: pop    r14
    0x211ed44: ret
    0x211ed45: mov    r14,rax
    0x211ed48: mov    rdi,rbx
    0x211ed4b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x211ed50: mov    rdi,r14
    0x211ed53: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x211ecc0);
}

// Linux XP2 RVA 0x211ee60
CityPlanner::CityPlanner() : m_player(nullptr) {}

// Linux XP2 RVA 0x211eee0
CityPlanner::~CityPlanner() {
    Uninitialize();
}

// Linux XP2 RVA 0x211ef20
void CityPlanner::Uninitialize() {
    m_settlePreferences.clear();
}

// Linux XP2 RVA 0x211ef30
void CityPlanner::AddPlayerAgenda(AgendaTypes agenda) {
    auto& ai = Context::Globals::GetGame()->GetGlobalAi();
    const auto apply = [&](auto& handler, auto& list) {
        handler.ExecuteAgendaQuery(list, agenda, HandicapTypes{m_player->difficulty});
    };
    apply(ai.GetWondersHandler(), m_wonderPreferences);
    apply(ai.GetDistrictsHandler(), m_districtPreferences);
    apply(ai.GetCitySpecializationHandler(), m_defaultCitySpecializationOffsets);
    apply(ai.GetCitySiteHandler(), m_settlePreferences);
}

// Linux XP2 RVA 0x211f030
void CityPlanner::DoTurnActivate(int turnLimit, int settlementDecrement) {
    const int previous = m_turnsSinceCityFounding;
    m_turnsSinceCityFounding = int(unsigned(previous) + 1);
    if (previous >= turnLimit) {
        m_expansionScore = std::max(int(unsigned(m_expansionScore) - settlementDecrement), settlementDecrement);
        m_turnsSinceCityFounding = 0;
    }
}

// Linux XP2 RVA 0x211f060
void CityPlanner::InitializeCityPriorities(const YieldPreferences & yieldAdvantages, YieldPreferences & yieldPreferences) const {
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> ranks;
    ranks.reserve(yieldAdvantages.size());
    for (const auto& advantage : yieldAdvantages) {
        int& rank = ranks.emplace_back(0);
        for (const auto& other : yieldAdvantages)
            if (other.GetRaw() > advantage.GetRaw()) ++rank;
    }
    yieldPreferences.resize(ranks.size());
    for (unsigned i = 0; i < ranks.size(); ++i) {
        yieldPreferences[i] = 0;
        if (!ranks[i]) yieldPreferences[i] = 0.1f;
        else if (static_cast<unsigned>(ranks[i]) == ranks.size() - 1) yieldPreferences[i] = -0.1f;
    }
}

// Linux XP2 RVA 0x211f220
bool CityPlanner::EvaluateSettleLocation(const GameCore::Map::Plot::Instance * plot, GameCore::AI::CitySettleSiteEvaluation & evaluation, GameCore::AI::PlotEvaluation & scratchpad) const {
    scratchpad.Reset();
    evaluation.Location = plot->plot.GetLocation();
    evaluation.Score = 0;
    const auto owner = m_player->GetID();
    const auto& visibility = Context::Globals::GetPlayerVisibility(PlayerTypes{owner});
    if (!visibility.IsRevealed(evaluation.Location)) return false;
    const auto& map = *Context::Globals::GetMap();
    const auto& placement = map.GetImprovementBuilder().game;
    if (!placement.IsValidFoundLocation(owner, evaluation.Location)) return false;

    scratchpad.Continent = ContinentTypes{plot->tile().GetContinentType()};
    scratchpad.IsCoastal = placement.IsCoastalLand(plot->plot, -1);
    scratchpad.HasFreshWater = plot->IsFreshWater();
    bool first = true;
    for (const auto& [slot, city] : m_player->GetCities()->GetList()) {
        const auto distance = map.grid.GetPlotDistance(city.GetLocation(), evaluation.Location);
        if (first || distance < scratchpad.MyNearestCity) scratchpad.MyNearestCity = distance;
        first = false;
    }
    const auto* diplomacy = m_player->GetDiplomacy();
    const auto* parameters = Context::Globals::GetParameters();
    if (diplomacy && m_player->external_targets) {
        for (const auto& city : m_player->GetTargets().GetKnowledgeBase().GetKnownCities()) {
            if (diplomacy->IsPromiseMade(int(city.GetOwner()), 0xfadf5055u) &&
                map.grid.GetPlotDistance(evaluation.Location, city.GetLocation()) < parameters->CITY_MIN_DISTANCE_FOR_INCURSION())
                return false;
        }
    }
    if (m_player->influence_map)
        scratchpad.Danger = m_player->GetInfluenceMap().GetInfluence(plot->plot.index);
    if (placement.identities && placement.identities->find(owner)) {
        const int pressure = City::CulturalIdentity::CalculateLoyaltyPerTurnAtPlot(
            *placement.identities, owner, evaluation.Location, false);
        scratchpad.CulturalPressure = FixedPoint::FromRaw(pressure).AsInt();
    }

    const auto& yields = map.build.yields;
    map.grid.IterateNeighbors(&plot->plot, 5,
        // Linux XP2 RVA 0x2124190
        [&](const Map::IInstance::Plot* cell) {
            if (!visibility.IsRevealed(cell->GetLocation())) return;
            const int distance = map.grid.GetPlotDistance(cell->GetLocation(), evaluation.Location);
            const auto& tile = yields.plots.at(cell->index);
            if (tile.GetOwner() != -1 && tile.GetOwner() != owner) {
                if (tile.IsCity(yields.defs))
                    scratchpad.NearestEnemyCity = std::min(scratchpad.NearestEnemyCity, distance);
                return;
            }
            if (!distance || distance > parameters->CITY_MIN_RANGE()) return;
            ++scratchpad.NumTerrains[tile.GetTerrainType()];
            for (const auto& row : Definitions::GetYieldDefinitions()) {
                const int index = row->GetCollectionIndex();
                const int amount = yields.GetYield(*cell, index, owner, true);
                scratchpad.FullCityYield[index] += amount;
                if (distance == 1) scratchpad.InnerRingYield[index] += amount;
            }
            if (distance <= 2 && tile.feature != -1) ++scratchpad.NumFeatures.at(tile.feature);
            const int resource = yields.GetVisibleResource(owner, tile.resource);
            if (resource == -1) return;
            const int count = map.build.tiles.at(cell->index).GetResourceCount();
            scratchpad.NumResources.at(resource) += count;
            if (distance != 1) return;
            const auto* resources = m_player->GetResources();
            if (resources && !resources->GetResourceAmount(resource, Simulation::ResourceOwnership::Owned, true) &&
                !Definition::Utility::IsResourceBonus(resource, yields.defs))
                ++scratchpad.NewResourcesInInnerRing;
            scratchpad.NumResourcesInnerRing.at(resource) += count;
        });
    scratchpad.IsValid = true;
    evaluation.Score = ScorePlot(scratchpad, nullptr).Value();
    return evaluation.Score.raw > 0;
}

// Linux XP2 RVA 0x211f6e0
::GameAttribute CityPlanner::ScorePlot(const GameCore::AI::PlotEvaluation & plotEval, GameCore::AI::SettleScoreInformation * info) const {
    using Site = CitySiteEvaluation;
    using Plot = PlotEvaluation;
    using Player = GameCore::Player::Instance;
    using Evaluator = int (*)(const Site&, const Plot&, const Player&);
    constexpr int reject = -9999;
    // SiteEvaluators::evalFunctions at 0x3c00b50 is indexed by collection
    // position, including inactive rows. Each callback returns an integer.
    static constexpr std::array<Evaluator, 12> evaluators{{
        // Linux XP2 RVA 0x21244a0
        [](const Site& e, const Plot& p, const Player&) {
            if (e.ThresholdValue > 0) return p.NearestEnemyCity < e.ThresholdValue ? reject : 0;
            return int(unsigned(p.NearestEnemyCity) * e.Value);
        },
        // Linux XP2 RVA 0x2124590
        [](const Site& e, const Plot& p, const Player&) {
            if (e.ThresholdValue > 0) return p.MyNearestCity < e.ThresholdValue ? reject : 0;
            return int(unsigned(p.MyNearestCity) * e.Value);
        },
        // Linux XP2 RVA 0x2124680
        [](const Site& e, const Plot& p, const Player&) {
            if (e.ThresholdValue > 0) return p.NewResourcesInInnerRing < e.ThresholdValue ? reject : 0;
            return int(unsigned(p.NewResourcesInInnerRing) * e.Value);
        },
        // Linux XP2 RVA 0x2124780
        [](const Site& e, const Plot& p, const Player&) {
            unsigned total = 0;
            for (const auto& row : Definitions::GetYieldDefinitions()) {
                const int i = row->GetCollectionIndex();
                total += unsigned(e.YieldValues.at(i)) * p.InnerRingYield[i];
            }
            return int(total);
        },
        // Linux XP2 RVA 0x2124900
        [](const Site& e, const Plot& p, const Player&) {
            unsigned total = 0;
            for (const auto& row : Definitions::GetYieldDefinitions()) {
                const int i = row->GetCollectionIndex();
                total += unsigned(e.YieldValues.at(i)) * p.FullCityYield[i];
            }
            return int(total);
        },
        // Linux XP2 RVA 0x2124a80
        [](const Site& e, const Plot& p, const Player&) {
            if (e.ThresholdValue > 0) return p.IsCoastal ? 0 : reject;
            return p.IsCoastal && !p.HasFreshWater ? e.Value : 0;
        },
        // Linux XP2 RVA 0x2124b80
        [](const Site& e, const Plot& p, const Player&) {
            if (e.ThresholdValue > 0) return p.HasFreshWater ? 0 : reject;
            return p.HasFreshWater ? e.Value : 0;
        },
        // Linux XP2 RVA 0x2124c70
        [](const Site& e, const Plot& p, const Player&) {
            unsigned total = 0;
            for (const auto& row : Definitions::GetResourceDefinitions()) {
                const auto i = row->GetCollectionIndex();
                total += unsigned(e.ResourceValues.at(i)) * p.NumResources.at(i);
            }
            return int(total);
        },
        // Linux XP2 RVA 0x2124df0
        [](const Site& e, const Plot& p, const Player&) {
            unsigned total = 0;
            for (const auto& row : Definitions::GetFeatureDefinitions()) {
                const auto i = row->GetCollectionIndex();
                total += unsigned(e.FeatureValues.at(i)) * p.NumFeatures.at(i);
            }
            return int(total);
        },
        // Linux XP2 RVA 0x2124f70
        [](const Site& e, const Plot& p, const Player&) {
            const std::array classes{Utilities::MakeHash("RESOURCECLASS_BONUS"),
                Utilities::MakeHash("RESOURCECLASS_LUXURY"), Utilities::MakeHash("RESOURCECLASS_STRATEGIC")};
            unsigned total = 0;
            for (const auto& row : Definitions::GetResourceDefinitions()) {
                const int count = p.NumResources.at(row->GetCollectionIndex());
                if (count <= 0) continue;
                const auto found = std::ranges::find(classes, Utilities::MakeHash(row->GetResourceClassType()));
                if (found != classes.end()) total += unsigned(count) * e.ResourceClassValues.at(found - classes.begin());
            }
            return int(total);
        },
        // Linux XP2 RVA 0x2125190
        [](const Site& e, const Plot& p, const Player& player) {
            const int continent = int(p.Continent);
            if (continent == -1) return 0;
            const auto& cities = *player.GetCities();
            unsigned total = 0;
            if (e.ThresholdValue > 0 && std::ranges::find(cities.continents, continent) == cities.continents.end())
                total = e.ThresholdValue;
            if (cities.home_continent != -1 && cities.home_continent != continent) total += e.Value;
            return int(total);
        },
        // Linux XP2 RVA 0x21252e0
        [](const Site& e, const Plot& p, const Player&) {
            if (e.ThresholdValue < 0) return p.CulturalPressure <= e.ThresholdValue ? reject : 0;
            return int(unsigned(p.CulturalPressure) * e.Value);
        }
    }};
    ::GameAttribute result(false, FixedPoint{0}, FixedPoint{0});
    result.Base().SetMinValue(FixedPoint{0});
    if (plotEval.IsValid) {
        for (unsigned i = 0; i < m_settlePreferences.size(); ++i) {
            const auto& site = m_settlePreferences[i];
            if (!site.ThresholdValue && !site.Value) continue;
            const FixedPoint value{evaluators.at(i)(site, plotEval, *m_player)};
            if (value == FixedPoint{reject}) {
                if (m_player->game->IsHuman(m_player->GetID())) continue;
                result.Modifier().AddStep(FixedPoint{-100}, "");
                break;
            }
            result.Base().AddStep(value, site.TooltipString.c_str());
        }
        result.Base().AddStep(FixedPoint{int(0u - plotEval.Danger)}, "LOC_SETTLEMENT_RECOMMENDATION_DANGER");
    }
    if (info) {
        info->PlotIndex = m_player->game->map->GetPlotIndex(plotEval.Location);
        info->Score = result.Value();
    }
    return result;
}

// XP2 pending 0x211fab0
bool CityPlanner::DesiresTradeUnit() const {
    /* XP2 assembly
    0x211fab0: push   rbp
    0x211fab1: push   r15
    0x211fab3: push   r14
    0x211fab5: push   rbx
    0x211fab6: sub    rsp,0x18
    0x211faba: mov    r14,rdi
    0x211fabd: mov    rdi,QWORD PTR [r14]
    0x211fac0: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x211fac5: mov    rdi,rax
    0x211fac8: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x211facd: mov    QWORD PTR [rsp+0x10],rax
    0x211fad2: mov    rdi,QWORD PTR [r14]
    0x211fad5: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x211fada: mov    rdi,rax
    0x211fadd: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x211fae2: mov    QWORD PTR [rsp+0x8],rax
    0x211fae7: lea    rdi,[rsp+0x10]
    0x211faec: lea    rsi,[rsp+0x8]
    0x211faf1: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x211faf6: test   al,al
    0x211faf8: je     211fb64
    0x211fafa: lea    rbx,[rsp+0x10]
    0x211faff: lea    r15,[rsp+0x8]
    0x211fb04: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x211fb10: mov    rdi,rbx
    0x211fb13: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x211fb18: mov    rdi,rax
    0x211fb1b: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x211fb20: mov    rdi,rax
    0x211fb23: call   1eb2170 <GameCore::AI::CityBuild::GetTrade() const@plt>
    0x211fb28: mov    rdi,rax
    0x211fb2b: call   1ec8360 <GameCore::AI::Trade::City::HasAvailableTradeRoute() const@plt>
    0x211fb30: test   al,al
    0x211fb32: jne    211fbc6
    0x211fb38: mov    rdi,rbx
    0x211fb3b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x211fb40: mov    rdi,QWORD PTR [r14]
    0x211fb43: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x211fb48: mov    rdi,rax
    0x211fb4b: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x211fb50: mov    QWORD PTR [rsp+0x8],rax
    0x211fb55: mov    rdi,rbx
    0x211fb58: mov    rsi,r15
    0x211fb5b: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x211fb60: test   al,al
    0x211fb62: jne    211fb10
    0x211fb64: mov    rdi,QWORD PTR [r14]
    0x211fb67: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x211fb6c: mov    rdi,rax
    0x211fb6f: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x211fb74: mov    rdi,rax
    0x211fb77: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x211fb7c: mov    r15,rax
    0x211fb7f: mov    rdi,r15
    0x211fb82: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x211fb87: mov    rbx,rax
    0x211fb8a: mov    rdi,r15
    0x211fb8d: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x211fb92: mov    r15,rax
    0x211fb95: cmp    rbx,r15
    0x211fb98: je     211fbc2
    0x211fb9a: nop    WORD PTR [rax+rax*1+0x0]
    0x211fba0: mov    rdi,rbx
    0x211fba3: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x211fba8: mov    ebp,eax
    0x211fbaa: mov    rdi,QWORD PTR [r14]
    0x211fbad: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x211fbb2: cmp    ebp,eax
    0x211fbb4: jne    211fbca
    0x211fbb6: add    rbx,0xe0
    0x211fbbd: cmp    r15,rbx
    0x211fbc0: jne    211fba0
    0x211fbc2: xor    eax,eax
    0x211fbc4: jmp    211fbcc
    0x211fbc6: mov    al,0x1
    0x211fbc8: jmp    211fbcc
    0x211fbca: mov    al,0x1
    0x211fbcc: add    rsp,0x18
    0x211fbd0: pop    rbx
    0x211fbd1: pop    r14
    0x211fbd3: pop    r15
    0x211fbd5: pop    rbp
    0x211fbd6: ret
    */
    xp2::unimplemented(0x211fab0);
}

// Linux XP2 RVA 0x211fdf0
void CityPlanner::ResetExpansionScore(int baseScore, int perCity) {
    const unsigned count = m_player->GetCities()->Size();
    m_expansionScore = static_cast<int>(static_cast<unsigned>(baseScore) + count * static_cast<unsigned>(perCity));
    m_turnsSinceCityFounding = 0;
}

// Linux XP2 RVA 0x2127bc0
void CityPlanner::SetBaseExpansionScore(int baseScore) {
    m_expansionScore = std::min(m_expansionScore, baseScore);
}

// Linux XP2 RVA 0x2127bd0
int CityPlanner::GetExpansionScore() const { return m_expansionScore; }

// Linux XP2 RVA 0x2127d70
void CityPlanner::ChangeExpansionScore(int delta) {
    m_expansionScore = static_cast<int>(unsigned(m_expansionScore) + unsigned(delta));
}

// Linux XP2 RVA 0x212e920
GameCore::AI::CityPlanner & CityPlanner::operator=(const GameCore::AI::CityPlanner &) = default;

// Linux XP2 RVA 0x21d6600
int CityPlanner::GetTurnsSinceLastCityFounding() const { return m_turnsSinceCityFounding; }

::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& CityPlanner::wonderPreferences() { return m_wonderPreferences; }

bool CityPlanner::hasWonderPreference(unsigned type) const { return type < m_wonderPreferences.size(); }

bool CityPlanner::hasDistrictPreference(unsigned type) const { return type < m_districtPreferences.size(); }

} // namespace GameCore::AI
