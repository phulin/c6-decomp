#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/City/Transfer.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/Trade/Player.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "ASL/StdLib/Sort.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Trade/TradeAiRecruiter.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definition/DiplomaticVisibilitySource_XP1.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"

namespace GameCore::AI::Trade {

// XP2 pending 0x21b4880
bool Player::InitializeSignals() {
    /* XP2 assembly
    0x21b4880: mov    al,0x1
    0x21b4882: ret
    */
    xp2::unimplemented(0x21b4880);
}

// XP2 pending 0x21b49b0
AutoVariableString Player::toString() const {
    /* XP2 assembly
    0x21b49b0: push   rbx
    0x21b49b1: mov    rbx,rdi
    0x21b49b4: lea    rsi,[rip+0xc48397]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x21b49bb: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21b49c0: mov    rax,rbx
    0x21b49c3: pop    rbx
    0x21b49c4: ret
    */
    xp2::unimplemented(0x21b49b0);
}

// Linux XP2 RVA 0x21b50b0
Player::Player() {
    m_Initialized = false;
    m_player = nullptr;
    m_controlId = UINT32_MAX;
    m_turnsSinceRailroadTree = -1;
    m_bestTechDrivenRoad = RouteTypes{-1};
}

// Linux XP2 RVA 0x21b50d0
Player::~Player() = default;

// Linux XP2 RVA 0x21b50e0
bool Player::Initialize(GameCore::Player::Instance * player, GameCore::IDType econControlId) {
    if (!m_Initialized) {
        m_player = player;
        m_controlId = econControlId;
        m_turnsSinceRailroadTree = -1;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x21b5100
void Player::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_player = nullptr;
    m_controlId = UINT32_MAX;
}

// Linux XP2 RVA 0x21b5120
void Player::AddNewTradeUnit(GameCore::Unit::Instance * unit) {
    auto& grants = *m_player->game->grants;
    const auto* definition = unit->GetDefinition(grants);
    if (!definition || !definition->IsMakeTradeRoute()) return;
    unit->SetAiController(m_controlId);
    if (auto* control = m_player->ai_control)
        if (auto* view = control->findUnit(unit->GetID()); view && view->record == unit)
            view->controller = m_controlId;
    // The final positive-moves comparison has no consumer in this build.
    (void)grants.players.at(unit->GetOwner()).movement.units.at(unit->GetID()).GetMovesRemaining();
}

// Linux XP2 RVA 0x21b51a0
void Player::UnlockNewRoute(GameCore::RouteTypes route) {
    if (m_bestTechDrivenRoad < route) m_bestTechDrivenRoad = route;
}

// Linux XP2 RVA 0x21b51b0
void Player::ManageTradeRoutes(GameCore::AI::Economic*) {
    auto& game = *m_player->game;
    const int owner = m_player->GetID();
    if (game.GetConfiguration(owner).IsHuman()) return;
    const auto* upkeep = m_player->active_upkeep();
    auto* routes = upkeep && upkeep->trade ? &upkeep->trade->manager : nullptr;

    std::vector<unsigned> units;
    if (m_player->ai_control && game.grants && routes) {
        TradeAiRecruiter recruiter;
        recruiter.grants = game.grants;
        recruiter.routes = routes;
        auto& control = m_player->GetAiControlManager();
        control.RecruitUnits(*m_player, *game.grants, Control::ControlPriority{1}, m_controlId, &recruiter, 0, false);
        control.GetMyUnits(m_controlId, units);
    }

    unsigned visibility = 0;
    const auto* diplomacy = m_player->GetDiplomacy();
    if (diplomacy && Context::Globals::GetContext() && Context::Globals::GetDefinitions()) {
        const auto& extensions = Definitions::GetDiplomaticVisibilitySource_XP1Definitions();
        for (const auto& source : Definitions::GetDiplomaticVisibilitySourceDefinitions()) {
            const auto* extension = extensions.Find(source->GetTypeHash());
            if (!extension || !extension->GetTradePostTraitReference()) continue;
            for (const auto& addition : diplomacy->GetDynamicVisibility(source->GetCollectionIndex()))
                visibility += unsigned(addition.amount);
        }
    }

    struct TradeRanking {
        GameCore::Player::CityID CityId;
        FixedPoint Value;

        // Linux XP2 RVA 0x21b5dd0
        TradeRanking(GameCore::Player::CityID city, FixedPoint value) : CityId(city), Value(value) {}
        // Linux XP2 RVA 0x21b60e0
        TradeRanking(TradeRanking&&) = default;
        // Linux XP2 RVA 0x21b6740
        TradeRanking& operator=(TradeRanking&&) = default;
        // Linux XP2 RVA 0x21b6900
        TradeRanking(const TradeRanking&) = default;
        // Linux XP2 RVA 0x21b6930
        TradeRanking& operator=(const TradeRanking&) = default;
    };
    for (auto id : units) {
        if (!m_player->roster) break;
        auto* unit = m_player->roster->grants.FindByID(id);
        if (!unit || unit->operations.IsDelayedDeath()) continue;
        const auto* plot = routes->map.GetPlot(unit->GetLocation());
        if (!plot) continue;
        const auto* at = routes->CityTradeAt(plot->index);
        if (!at) continue;
        auto& cities = m_player->roster->player.world;
        const auto* origin = cities.Find(at->key);
        if (!origin || unit->GetTrade().IsOnActiveRoute(routes)) continue;
        if (!origin->m_pCityBuildAI || !m_player->external_targets)
            throw std::logic_error("trade planning requires city AI and player targets");
        const auto& paths = origin->GetCityBuildAI().GetTrade();
        const auto& knowledge = m_player->GetTargets().GetKnowledgeBase();
        ::Types::Vector<TradeRanking, ::Types::LinearAlloc::Default<1, 0>> rankings;
        rankings.reserve(knowledge.GetKnownCities().size());
        for (const auto& known : knowledge.GetKnownCities()) {
            const auto key = known.GetId();
            if (!paths.HasTradePathTo(key)) continue;
            const auto other = known.GetOwner();
            const bool domestic = int(other) == owner;
            if (domestic) {
                if (key == origin->GetComponentID()) continue;
            } else {
                if (!knowledge.relations) throw std::logic_error("missing trade war relations");
                if (knowledge.relations->IsAtWar(owner, int(other))) continue;
            }

            const Simulation::Trade::CityID to{int(key.GetOwner()), key.GetID()};
            const auto count = Definitions::GetYieldDefinitions().GetCount();
            if (count != unsigned(routes->yield_count)) throw std::logic_error("trade yield definition mismatch");
            const auto out = routes->CalculateTradeRouteOriginYields(origin->key, to, -1, false);
            Simulation::Trade::Amounts in;
            if (domestic) in = routes->CalculateTradeRouteDestinationYields(origin->key, to, -1, false);
            FixedPoint score{};
            for (unsigned i = 0; i < count; ++i) {
                const auto yield = YieldTypes(i);
                score += ValueManager::NormalizeYields(FixedPoint::FromRaw(out.at(i)), yield, m_player);
                if (domestic) score += ValueManager::NormalizeYields(FixedPoint::FromRaw(in.at(i)), yield, m_player);
            }
            if (domestic) {
                if (!routes->BestPathConnectingValue(origin->key, to)) score *= FixedPoint{3};
            } else {
                const bool befriend = m_player->GetDiplomaticAI().WantsToBefriend(other);
                const bool post = Simulation::Contact::HasTradingPostInOpponentCity(*routes, owner, int(other), false);
                score *= FixedPoint{int(1u + 2u * befriend + (post ? 0u : visibility + 1u))};
            }
            rankings.emplace_back(key, score);
        }

        Simulation::Detail::AslSort(std::span{rankings.begin(), rankings.size()}, rankings.size(),
            // Linux XP2 RVA 0x21b6670
            [](const TradeRanking& a, const TradeRanking& b) { return a.Value > b.Value; });
        for (const auto& candidate : rankings) {
            const Simulation::Trade::CityID to{int(candidate.CityId.GetOwner()), candidate.CityId.GetID()};
            if (!routes->CanStartRoute(origin->key, to, false)) continue;
            const auto* destination = cities.Find(to);
            if (!destination || !game.grants->formations || !game.grants->formations->operations)
                throw std::logic_error("trade order requires a live destination and unit operations");
            auto& orders = game.grants->formations->operations(*unit);
            if (!orders.context.registry) throw std::logic_error("missing trade operation registry");
            Simulation::SkipTurn::Request request;
            Unit::Operations::MakeTradeRoute::MakeRequest(*orders.context.registry, origin->GetLocation(),
                destination->GetLocation(), -1, request);
            orders.Add(request);
            break;
        }
        m_player->roster->manager.SetProcessedTurn(id, true);
    }

    const int previous = m_turnsSinceRailroadTree;
    m_turnsSinceRailroadTree = int(unsigned(previous) - 1);
    if (previous > 0 || !GlobalAi::IsInstanced() || !routes || !m_player->GetCities()) return;
    const auto& indices = GlobalAi::Get().indices;
    if (m_bestTechDrivenRoad < indices.ROUTE_RAILROAD) return;
    // Linux XP2 RVA 0x21b5e50
    const auto bestRailConnection = [](const City& paths) {
        return std::max_element(paths.begin(), paths.end(),
            // Linux XP2 RVA 0x21b5eb0
            [](const CityTradeConnection& a, const CityTradeConnection& b) { return a.RailValue < b.RailValue; });
    };
    GameModifierAnalysis analysis;
    for (const auto& [slot, city] : m_player->GetCities()->GetList()) {
        if (!city.m_pCityBuildAI) continue;
        const auto& paths = city.GetCityBuildAI().GetTrade();
        const auto best = bestRailConnection(paths);
        if (best == paths.end() || !(FixedPoint{analysis.Count} < best->RailValue)) continue;
        analysis.Count = best->RailValue.AsInt();
        analysis.City = &city;
        analysis.CityId = best->TradeCity;
    }
    if (analysis.Count > 0) {
        m_player->GetSignals().unit_event.Emit(indices.events.AI_EVENT_NEEDS_RAILROAD, &analysis);
        m_turnsSinceRailroadTree = Simulation::AdjustWholeForGameSpeed(routes->economic, 10);
    }
}

GameCore::RouteTypes Player::bestRoad() const { return m_bestTechDrivenRoad; }

} // namespace GameCore::AI::Trade
