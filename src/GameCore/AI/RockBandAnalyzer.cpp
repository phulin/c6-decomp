#include "GameCore/AI/RockBandAnalyzer.hpp"

#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"

#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x202b690
RockBandAnalyzer::RockBandAnalyzer() : m_analyzers(nullptr), m_isUpdated(false) {}

// Linux XP2 RVA 0x202b6c0
void RockBandAnalyzer::Initialize(RockBandAnalysis::Rows & analyzers, GameCore::PlayerTypes owner) {
    m_analyzers = &analyzers;
    m_owner = owner;
}

namespace {

void collectVenues(RockBandAnalysis::Rows& rows, const Map::Instance& map, int owner,
                   const Simulation::CultureOperations::Tourism* tourism) {
    const auto& visibility = map.GetPlayerVisibility(owner);
    const auto& yields = map.GetImprovementYields();
    const auto* parks = tourism ? &tourism->parks : map.parks;
    for (unsigned index = 0; index < map.GetPlotCount(); ++index) {
        if (!visibility.IsRevealed(index)) continue;
        const auto& tile = yields.plots.at(index);
        const int opponent = tile.GetOwner();
        if (opponent == -1 || opponent == owner || !map.game.IsMajor(opponent)) continue;
        const auto* city = City::CManager::GetCity(Simulation::TeleportOperations::GetOwningCity(tile), map.build);
        if (!city) continue;

        FixedPoint value{0};
        std::vector<int> buildings;
        (void)yields.GetBuildingsAtLocation(city->GetBuildings(), index, buildings);
        if (tourism) {
            for (int type : buildings) value += FixedPoint{tourism->GetTourismBombValueBuilding(type)};
            if (!tile.IsDistrictPillaged() && yields.IsWonderComplete(tile))
                value += FixedPoint{tourism->GetTourismBombValueWonders()};
        }
        const auto* districts = city->GetDistricts().production;
        const auto* placed = districts ? districts->GetDistrictAt(static_cast<int>(index)) : nullptr;
        const int district = placed ? placed->GetType() : -1;
        const int improvement = tile.GetImprovementType();
        const auto location = map.GetPlotXY(index);
        const bool park = parks && parks->IsNationalPark(location);
        if (value > FixedPoint{0} || district != -1 || improvement != -1 || park)
            rows.emplace_back().Initialize(PlayerTypes{opponent}, location, value, DistrictTypes{district},
                                           ImprovementTypes{improvement}, park);
    }
}

void assignBands(RockBandAnalysis::Rows& rows, const Map::Instance& map, const Player::Instance& player,
                 const Simulation::CultureOperations::Tourism& tourism) {
    using namespace GENERALIZEDASSIGNMENT_ALGORITHM;
    const auto* units = player.GetUnits();
    if (!units) return;
    ::Types::Vector<const Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> bands;
    bands.reserve(units->GetCount());
    for (const auto& unit : units->GetList().Native())
        if (tourism.CanEverTourismBomb(&unit)) bands.push_back(&unit);
    if (bands.empty()) return;

    // Linux XP2 RVA 0x2031b40
    const auto profit = [&](unsigned i, unsigned j, int) -> unsigned {
        const auto& row = rows.at(j);
        const auto location = row.Location();
        if (!location.IsValid()) return 0;
        const auto* plot = map.GetPlot(location);
        Simulation::CultureOperations::Requirement requirement;
        if (!tourism.CanTourismBomb(plot, bands[i], requirement)) return 0;
        auto value = row.BaseValue();
        const auto& band = bands[i]->GetRockBand();
        if (row.District() != DistrictTypes{-1})
            value += FixedPoint{band.GetModifiedTourismBombValueDistrict(int(row.District()))};
        if (row.Improvement() != ImprovementTypes{-1})
            value += FixedPoint{band.GetModifiedRockbandLevelImprovement(int(row.Improvement()))};
        if (row.IsNationalPark()) value += FixedPoint{band.GetModifiedRockbandLevelNationaPark()};
        const auto& yields = map.GetImprovementYields();
        if (yields.plots.at(plot->index).IsNaturalWonder(yields.defs))
            value += FixedPoint{band.GetModifiedRockbandLevelNaturalWonder()};
        const auto* culture = map.game.GetPlayer(int(row.Opponent()))->GetCulture();
        if (culture) value += FixedPoint{culture->GetStaycationers()};
        value -= FixedPoint{2 * map.GetPlotDistance(bands[i]->GetLocation(), location)};
        return value.AsInt();
    };
    // Linux XP2 RVA 0x2031fe0
    const auto assign = [&](unsigned i, int destination, int previous, int) {
        if (previous >= 0) rows.at(previous).BestUnit() = UINT32_MAX;
        rows.at(destination).BestUnit() = bands[i]->GetID();
        return -1;
    };
    // Linux XP2 RVA 0x2032180
    const auto select = [](IntVector weights, IntVector profits, unsigned capacity) {
        IntVector selected(weights.size(), 0);
        if (capacity) {
            const auto best = std::max_element(profits.begin(), profits.end());
            if (best != profits.end() && *best > 0) selected[best - profits.begin()] = 1;
        }
        return selected;
    };
    generalized_assignment(bands.size(), rows.size(), [](IntVector&) {}, profit,
        [](unsigned, unsigned) { return 1u; }, [](unsigned) { return 1u; }, assign, select, 1);
}

} // namespace

// Linux XP2 RVA 0x202b6d0
void RockBandAnalyzer::Execute(const uint32_t) {
    const auto* map = Context::Globals::GetMap();
    if (m_analyzers) {
        m_analyzers->clear();
        if (map) {
            const auto* worlds = map->game.operation_worlds;
            const auto* tourism = worlds ? worlds->culture : nullptr;
            collectVenues(*m_analyzers, *map, int(m_owner), tourism);
            const auto* player = map->game.GetPlayer(int(m_owner));
            if (tourism && player) assignBands(*m_analyzers, *map, *player, *tourism);
        }
    }
    m_isUpdated = true;
}

// Linux XP2 RVA 0x20362a0
void RockBandAnalyzer::ResetTurn() {
    m_isUpdated = false;
}

// Linux XP2 RVA 0x203bc80
RockBandAnalyzer::~RockBandAnalyzer() = default;

} // namespace GameCore::AI
