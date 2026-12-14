#include "GameCore/AI/TradeKnowledge.hpp"

#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Quests/Upkeep.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x1fffc90
TradeKnowledge::TradeKnowledge() : m_owner{-1} {}

// Linux XP2 RVA 0x1fffcb0
TradeKnowledge::~TradeKnowledge() = default;

// Linux XP2 RVA 0x1fffcc0
void TradeKnowledge::Initialize(GameCore::PlayerTypes player) {
    m_owner = player;
}

// Linux XP2 RVA 0x1fffcd0
void TradeKnowledge::Uninitialize() {
    m_owner = PlayerTypes{-1};
}

// Linux XP2 RVA 0x1fffce0
void TradeKnowledge::IncrementTurn(const Simulation::Initialization::Initializer& game) {
    CalculateBestTradeRouteValue(game);
}

// Linux XP2 RVA 0x1fffcf0
void TradeKnowledge::CalculateBestTradeRouteValue(const Simulation::Initialization::Initializer& game) {
    m_bestTradeCity.Clear();
    if (unsigned(m_owner) > game.scratch_id) return;
    const auto* player = game.GetPlayer(int(m_owner));
    if (!player || !player->GetCities() || !player->external_targets) return;

    const auto count = Definitions::GetYieldDefinitions().GetCount();
    CityTradeInfo candidate;
    for (const auto& [slot, city] : player->GetCities()->GetList()) {
        if (!city.m_pCityBuildAI) continue;
        const auto& paths = city.GetCityBuildAI().GetTrade();
        const auto& knowledge = player->GetTargets().GetKnowledgeBase();
        for (const auto& known : knowledge.GetKnownCities()) {
            if (!paths.HasTradePathTo(known.GetId())) continue;
            candidate.Clear();
            const bool domestic = int(known.GetOwner()) == player->GetID();
            if (!domestic) {
                if (!knowledge.relations) throw std::logic_error("missing trade war relations");
                if (knowledge.relations->IsAtWar(player->GetID(), int(known.GetOwner()))) continue;
            }
            const auto* active = player->active_upkeep();
            if (!active || !active->trade) throw std::logic_error("missing trade manager");
            auto& rules = active->trade->manager;
            if (unsigned(rules.yield_count) != count) throw std::logic_error("trade yield definition mismatch");
            const auto id = known.GetId();
            const Simulation::Trade::CityID to{id.GetOwner(), id.GetID()};
            const auto origin = rules.CalculateTradeRouteOriginYields(city.key, to, -1, true);
            Simulation::Trade::Amounts destination;
            if (domestic) destination = rules.CalculateTradeRouteDestinationYields(city.key, to, -1, true);

            FixedPointT<8> bestOrigin{}, bestDestination{};
            for (const auto& row : Definitions::GetYieldDefinitions()) {
                const auto index = row->GetCollectionIndex();
                const auto yield = YieldTypes(index);
                auto score = [&](int raw, auto& values, auto& best, auto& bestYield) {
                    const auto value = ValueManager::NormalizeYields(FixedPointT<8>::FromRaw(raw), yield, player);
                    values[index] = value;
                    candidate.m_xTotalValue.raw = int(unsigned(candidate.m_xTotalValue.raw) + unsigned(value.raw));
                    if (value.raw >= best.raw) {
                        best = value;
                        bestYield = yield;
                    }
                };
                score(origin.at(index), candidate.m_kTradeYieldValuesForOriginCity,
                      bestOrigin, candidate.m_eBestYieldForOriginCity);
                if (domestic)
                    score(destination.at(index), candidate.m_kTradeYieldValuesForDestinationCity,
                          bestDestination, candidate.m_eBestYieldForDestinationCity);
            }
            // XP2 moves the yield summary with both city IDs still reset.
            if (m_bestTradeCity.m_xTotalValue.raw < candidate.m_xTotalValue.raw)
                m_bestTradeCity = std::move(candidate);
        }
    }
}

// Linux XP2 RVA 0x2000340
void TradeKnowledge::DoTurnActivate(const Simulation::Initialization::Initializer& game) {
    CalculateBestTradeRouteValue(game);
}

// Linux XP2 RVA 0x2000350
void TradeKnowledge::Reset() {
    m_bestTradeCity.Clear();
}

// XP2 pending 0x2000360
AutoVariableString TradeKnowledge::toString() const {
    /* XP2 assembly
    0x2000360: push   rbx
    0x2000361: mov    rbx,rdi
    0x2000364: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2000369: mov    rax,rbx
    0x200036c: pop    rbx
    0x200036d: ret
    */
    xp2::unimplemented(0x2000360);
}

// Linux XP2 RVA 0x2004750
const GameCore::AI::CityTradeInfo & TradeKnowledge::GetBestTradeCity() const {
    return m_bestTradeCity;
}

// XP2 pending 0x21b1070
GameCore::AI::TradeKnowledge & TradeKnowledge::operator=(const GameCore::AI::TradeKnowledge &) {
    /* XP2 assembly
    0x21b1070: push   r14
    0x21b1072: push   rbx
    0x21b1073: push   rax
    0x21b1074: mov    r14,rsi
    0x21b1077: mov    rbx,rdi
    0x21b107a: call   1f4d8a0 <GameCore::AI::CityTradeInfo::operator=(GameCore::AI::CityTradeInfo const&)@plt>
    0x21b107f: mov    eax,DWORD PTR [r14+0x60]
    0x21b1083: mov    DWORD PTR [rbx+0x60],eax
    0x21b1086: mov    rax,rbx
    0x21b1089: add    rsp,0x8
    0x21b108d: pop    rbx
    0x21b108e: pop    r14
    0x21b1090: ret
    */
    xp2::unimplemented(0x21b1070);
}

} // namespace GameCore::AI
