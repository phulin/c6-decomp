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
    /* XP2 assembly
    0x211f6e0: push   rbp
    0x211f6e1: push   r15
    0x211f6e3: push   r14
    0x211f6e5: push   r13
    0x211f6e7: push   r12
    0x211f6e9: push   rbx
    0x211f6ea: sub    rsp,0x88
    0x211f6f1: mov    r12,rcx
    0x211f6f4: mov    r15,rdx
    0x211f6f7: mov    QWORD PTR [rsp+0x28],rsi
    0x211f6fc: mov    r14,rdi
    0x211f6ff: lea    rbx,[rsp+0x80]
    0x211f707: xor    esi,esi
    0x211f709: mov    rdi,rbx
    0x211f70c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f711: lea    rbp,[rsp+0x78]
    0x211f716: xor    esi,esi
    0x211f718: mov    rdi,rbp
    0x211f71b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f720: xor    esi,esi
    0x211f722: mov    rdi,r14
    0x211f725: mov    rdx,rbx
    0x211f728: mov    rcx,rbp
    0x211f72b: call   1fa8c80 <GameAttribute::GameAttribute(bool, FixedPointT<8u>, FixedPointT<8u>)@plt>
    0x211f730: mov    rdi,r14
    0x211f733: call   1ee7720 <GameAttribute::Base()@plt>
    0x211f738: mov    rbx,rax
    0x211f73b: lea    rdi,[rsp+0x18]
    0x211f740: xor    esi,esi
    0x211f742: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f747: lea    rsi,[rsp+0x18]
    0x211f74c: mov    rdi,rbx
    0x211f74f: call   1f06990 <TrackedValue::SetMinValue(FixedPointT<8u> const&)@plt>
    0x211f754: call   1e4e520 <GameCore::Definitions::GetPlotEvalConditionDefinitions()@plt>
    0x211f759: mov    QWORD PTR [rsp+0x70],rax
    0x211f75e: cmp    BYTE PTR [r15+0x82],0x0
    0x211f766: je     211fa1c
    0x211f76c: mov    QWORD PTR [rsp+0x20],r12
    0x211f771: mov    QWORD PTR [rsp+0x60],r15
    0x211f776: mov    QWORD PTR [rsp+0x8],r14
    0x211f77b: mov    rax,QWORD PTR [rsp+0x28]
    0x211f780: lea    rbx,[rax+0x10]
    0x211f784: mov    rdi,rbx
    0x211f787: call   1e25080 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x211f78c: mov    rbp,rax
    0x211f78f: mov    rdi,rbx
    0x211f792: call   1e32490 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x211f797: mov    QWORD PTR [rsp+0x68],rax
    0x211f79c: cmp    rbp,rax
    0x211f79f: je     211f9de
    0x211f7a5: mov    rcx,QWORD PTR [rsp+0x20]
    0x211f7aa: lea    rax,[rcx+0x8]
    0x211f7ae: mov    QWORD PTR [rsp+0x58],rax
    0x211f7b3: lea    rax,[rcx+0x20]
    0x211f7b7: mov    QWORD PTR [rsp+0x50],rax
    0x211f7bc: lea    rax,[rcx+0x38]
    0x211f7c0: mov    QWORD PTR [rsp+0x48],rax
    0x211f7c5: mov    r13,QWORD PTR [rip+0x19eaf14]        # 3b0a6e0 <GameCore::AI::SiteEvaluators::evalFunctions-0xf6470>
    0x211f7cc: xor    r14d,r14d
    0x211f7cf: lea    r12,[rsp+0x18]
    0x211f7d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x211f7e0: cmp    DWORD PTR [rbp+0x4],0x0
    0x211f7e4: jne    211f7f0
    0x211f7e6: cmp    DWORD PTR [rbp+0x8],0x0
    0x211f7ea: je     211f991
    0x211f7f0: mov    rdi,QWORD PTR [rsp+0x70]
    0x211f7f5: mov    esi,r14d
    0x211f7f8: call   1ef23d0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::PlotEvalCondition>::At(unsigned int) const@plt>
    0x211f7fd: mov    r15,rax
    0x211f800: mov    rax,QWORD PTR [rsp+0x28]
    0x211f805: mov    r8,QWORD PTR [rax]
    0x211f808: lea    rdi,[rsp+0x10]
    0x211f80d: mov    rsi,r13
    0x211f810: mov    rdx,rbp
    0x211f813: mov    rcx,QWORD PTR [rsp+0x60]
    0x211f818: call   1f528a0 <std::__1::function<FixedPointT<8u> (GameCore::AI::CitySiteEvaluation const&, GameCore::AI::PlotEvaluation const&, GameCore::Player::Instance const&)>::operator()(GameCore::AI::CitySiteEvaluation const&, GameCore::AI::PlotEvaluation const&, GameCore::Player::Instance const&) const@plt>
    0x211f81d: mov    esi,0xffffd8f1
    0x211f822: mov    rbx,r12
    0x211f825: mov    rdi,rbx
    0x211f828: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f82d: lea    rdi,[rsp+0x10]
    0x211f832: mov    rsi,rbx
    0x211f835: call   1f24c70 <FixedPointT<8u>::operator==(FixedPointT<8u> const&) const@plt>
    0x211f83a: test   al,al
    0x211f83c: je     211f860
    0x211f83e: mov    rax,QWORD PTR [rsp+0x28]
    0x211f843: mov    rdi,QWORD PTR [rax]
    0x211f846: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x211f84b: test   al,al
    0x211f84d: jne    211f991
    0x211f853: jmp    211f9aa
    0x211f858: nop    DWORD PTR [rax+rax*1+0x0]
    0x211f860: cmp    QWORD PTR [rsp+0x20],0x0
    0x211f866: je     211f95c
    0x211f86c: mov    rdi,r15
    0x211f86f: call   1e963f0 <GameCore::Definition::PlotEvalCondition::GetPoorValue() const@plt>
    0x211f874: mov    rdi,rbx
    0x211f877: mov    esi,eax
    0x211f879: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f87e: lea    rdi,[rsp+0x10]
    0x211f883: mov    rsi,rbx
    0x211f886: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x211f88b: test   al,al
    0x211f88d: je     211f8e1
    0x211f88f: mov    rdi,r15
    0x211f892: call   1eb9b20 <GameCore::Definition::PlotEvalCondition::GetPoorTooltipString() const@plt>
    0x211f897: test   rax,rax
    0x211f89a: je     211f8e1
    0x211f89c: mov    BYTE PTR [rsp+0x18],0x0
    0x211f8a1: mov    rdi,QWORD PTR [rsp+0x58]
    0x211f8a6: mov    rsi,rbx
    0x211f8a9: call   1fafa00 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::push_back(bool&&)@plt>
    0x211f8ae: lea    rsi,[rbp+0x70]
    0x211f8b2: mov    rdi,QWORD PTR [rsp+0x50]
    0x211f8b7: call   1f928b0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x211f8bc: mov    rdi,r15
    0x211f8bf: call   1eb9b20 <GameCore::Definition::PlotEvalCondition::GetPoorTooltipString() const@plt>
    0x211f8c4: mov    rbx,r12
    0x211f8c7: mov    rdi,rbx
    0x211f8ca: mov    rsi,rax
    0x211f8cd: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x211f8d2: mov    rdi,QWORD PTR [rsp+0x48]
    0x211f8d7: mov    rsi,rbx
    0x211f8da: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x211f8df: jmp    211f954
    0x211f8e1: mov    rdi,r15
    0x211f8e4: call   1f6b110 <GameCore::Definition::PlotEvalCondition::GetGoodValue() const@plt>
    0x211f8e9: mov    rdi,rbx
    0x211f8ec: mov    esi,eax
    0x211f8ee: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f8f3: lea    rdi,[rsp+0x10]
    0x211f8f8: mov    rsi,rbx
    0x211f8fb: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x211f900: test   al,al
    0x211f902: je     211f95c
    0x211f904: mov    rdi,r15
    0x211f907: call   1e93ad0 <GameCore::Definition::PlotEvalCondition::GetGoodTooltipString() const@plt>
    0x211f90c: test   rax,rax
    0x211f90f: je     211f95c
    0x211f911: mov    BYTE PTR [rsp+0x18],0x1
    0x211f916: mov    rdi,QWORD PTR [rsp+0x58]
    0x211f91b: mov    rsi,rbx
    0x211f91e: call   1fafa00 <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >::push_back(bool&&)@plt>
    0x211f923: lea    rsi,[rbp+0x70]
    0x211f927: mov    rdi,QWORD PTR [rsp+0x50]
    0x211f92c: call   1f928b0 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x211f931: mov    rdi,r15
    0x211f934: call   1e93ad0 <GameCore::Definition::PlotEvalCondition::GetGoodTooltipString() const@plt>
    0x211f939: mov    rbx,r12
    0x211f93c: mov    rdi,rbx
    0x211f93f: mov    rsi,rax
    0x211f942: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x211f947: mov    rdi,QWORD PTR [rsp+0x48]
    0x211f94c: mov    rsi,rbx
    0x211f94f: call   1fadf20 <Types::Vector<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, Types::LinearAlloc::Default<1u, 0u> >::push_back(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x211f954: mov    rdi,rbx
    0x211f957: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x211f95c: mov    rdi,QWORD PTR [rsp+0x8]
    0x211f961: call   1ee7720 <GameAttribute::Base()@plt>
    0x211f966: mov    rbx,rax
    0x211f969: lea    rdi,[rsp+0x38]
    0x211f96e: lea    rsi,[rsp+0x10]
    0x211f973: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x211f978: lea    rdi,[rbp+0x70]
    0x211f97c: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x211f981: mov    rdi,rbx
    0x211f984: lea    rsi,[rsp+0x38]
    0x211f989: mov    rdx,rax
    0x211f98c: call   1f8c750 <TrackedValue::AddStep(FixedPointT<8u>, char const*)@plt>
    0x211f991: add    r13,0x30
    0x211f995: add    r14d,0x1
    0x211f999: add    rbp,0x78
    0x211f99d: cmp    QWORD PTR [rsp+0x68],rbp
    0x211f9a2: jne    211f7e0
    0x211f9a8: jmp    211f9de
    0x211f9aa: mov    rdi,QWORD PTR [rsp+0x8]
    0x211f9af: call   1e65ab0 <GameAttribute::Modifier()@plt>
    0x211f9b4: mov    rbp,rax
    0x211f9b7: lea    rdi,[rsp+0x40]
    0x211f9bc: mov    esi,0xffffff9c
    0x211f9c1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211f9c6: mov    rdi,r15
    0x211f9c9: call   1eb9b20 <GameCore::Definition::PlotEvalCondition::GetPoorTooltipString() const@plt>
    0x211f9ce: lea    rsi,[rsp+0x40]
    0x211f9d3: mov    rdi,rbp
    0x211f9d6: mov    rdx,rax
    0x211f9d9: call   1f8c750 <TrackedValue::AddStep(FixedPointT<8u>, char const*)@plt>
    0x211f9de: mov    r14,QWORD PTR [rsp+0x8]
    0x211f9e3: mov    rdi,r14
    0x211f9e6: call   1ee7720 <GameAttribute::Base()@plt>
    0x211f9eb: mov    rbx,rax
    0x211f9ee: xor    esi,esi
    0x211f9f0: mov    r15,QWORD PTR [rsp+0x60]
    0x211f9f5: sub    esi,DWORD PTR [r15+0x78]
    0x211f9f9: lea    rdi,[rsp+0x30]
    0x211f9fe: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x211fa03: mov    r12,QWORD PTR [rsp+0x20]
    0x211fa08: lea    rdx,[rip+0xd084d6]        # 2e27ee5 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0xa5>
    0x211fa0f: lea    rsi,[rsp+0x30]
    0x211fa14: mov    rdi,rbx
    0x211fa17: call   1f8c750 <TrackedValue::AddStep(FixedPointT<8u>, char const*)@plt>
    0x211fa1c: test   r12,r12
    0x211fa1f: je     211fa53
    0x211fa21: call   1eef550 <GameCore::Map::GetInstance()@plt>
    0x211fa26: mov    rdi,rax
    0x211fa29: mov    rsi,r15
    0x211fa2c: call   1ebe460 <GameCore::Map::IInstance::GetPlotIndex(GameCore::PlotCoord const&) const@plt>
    0x211fa31: mov    DWORD PTR [r12],eax
    0x211fa35: lea    rdi,[rsp+0x18]
    0x211fa3a: mov    rsi,r14
    0x211fa3d: call   1f54110 <GameAttribute::Value() const@plt>
    0x211fa42: add    r12,0x4
    0x211fa46: lea    rsi,[rsp+0x18]
    0x211fa4b: mov    rdi,r12
    0x211fa4e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x211fa53: mov    rax,r14
    0x211fa56: add    rsp,0x88
    0x211fa5d: pop    rbx
    0x211fa5e: pop    r12
    0x211fa60: pop    r13
    0x211fa62: pop    r14
    0x211fa64: pop    r15
    0x211fa66: pop    rbp
    0x211fa67: ret
    0x211fa68: jmp    211fa96
    0x211fa6a: jmp    211fa70
    0x211fa6c: jmp    211fa70
    0x211fa6e: jmp    211fa70
    0x211fa70: mov    rbx,rax
    0x211fa73: jmp    211fa9e
    0x211fa75: jmp    211fa79
    0x211fa77: jmp    211fa96
    0x211fa79: mov    rbx,rax
    0x211fa7c: lea    rdi,[rsp+0x18]
    0x211fa81: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x211fa86: jmp    211fa99
    0x211fa88: jmp    211fa96
    0x211fa8a: jmp    211fa96
    0x211fa8c: jmp    211fa96
    0x211fa8e: jmp    211fa96
    0x211fa90: jmp    211fa96
    0x211fa92: jmp    211fa96
    0x211fa94: jmp    211fa96
    0x211fa96: mov    rbx,rax
    0x211fa99: mov    r14,QWORD PTR [rsp+0x8]
    0x211fa9e: mov    rdi,r14
    0x211faa1: call   1e5eba0 <GameAttribute::~GameAttribute()@plt>
    0x211faa6: mov    rdi,rbx
    0x211faa9: call   1f76d40 <_Unwind_Resume@plt>
    */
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
                result.Modifier().AddStep(TrackedValue(false, FixedPoint{-100}), 0, 0, {});
                break;
            }
            result.Base().AddStep(TrackedValue(false, value), 0, 0, {});
        }
        result.Base().AddStep(TrackedValue(false, FixedPoint{int(0u - plotEval.Danger)}), 0, 0, {});
    }
    if (info) {
        info->PlotIndex = Context::Globals::GetMap()->grid.GetPlotIndex(plotEval.Location);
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

// XP2 pending 0x2127d70
void CityPlanner::ChangeExpansionScore(int delta) {
    /* XP2 assembly
    0x2127d70: add    DWORD PTR [rdi+0x8],esi
    0x2127d73: ret
    */
    xp2::unimplemented(0x2127d70);
}

// XP2 pending 0x212e920
GameCore::AI::CityPlanner & CityPlanner::operator=(const GameCore::AI::CityPlanner &) {
    /* XP2 assembly
    0x212e920: push   r14
    0x212e922: push   rbx
    0x212e923: push   rax
    0x212e924: mov    rbx,rsi
    0x212e927: mov    r14,rdi
    0x212e92a: movups xmm0,XMMWORD PTR [rbx]
    0x212e92d: movups XMMWORD PTR [r14],xmm0
    0x212e931: lea    rdi,[r14+0x10]
    0x212e935: lea    rsi,[rbx+0x10]
    0x212e939: call   1e861a0 <Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::CitySiteEvaluation, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212e93e: lea    rdi,[r14+0x28]
    0x212e942: lea    rsi,[rbx+0x28]
    0x212e946: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212e94b: lea    rdi,[r14+0x40]
    0x212e94f: lea    rsi,[rbx+0x40]
    0x212e953: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212e958: lea    rdi,[r14+0x58]
    0x212e95c: add    rbx,0x58
    0x212e960: mov    rsi,rbx
    0x212e963: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x212e968: mov    rax,r14
    0x212e96b: add    rsp,0x8
    0x212e96f: pop    rbx
    0x212e970: pop    r14
    0x212e972: ret
    */
    xp2::unimplemented(0x212e920);
}

// Linux XP2 RVA 0x21d6600
int CityPlanner::GetTurnsSinceLastCityFounding() const { return m_turnsSinceCityFounding; }

::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& CityPlanner::wonderPreferences() { return m_wonderPreferences; }

bool CityPlanner::hasWonderPreference(unsigned type) const { return type < m_wonderPreferences.size(); }

bool CityPlanner::hasDistrictPreference(unsigned type) const { return type < m_districtPreferences.size(); }

} // namespace GameCore::AI
