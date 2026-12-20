#include "GameCore/AI/NearCultureBorderRequirement.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "Hex/EnumerateNeighborhood.hpp"

#include <cstdlib>
#include <memory>

namespace GameCore::AI {

// Linux XP2 RVA 0x20ef590
GameRequirementAnalysis::DataPtr NearCultureBorderRequirement::InitializeData(
    const GameEffects::Arguments& arguments, const GameEffects::ArgumentList&) const {
    const auto distance = arguments.find("AllowedDistance");
    const auto units = arguments.find("NumUnits");
    if (distance == arguments.end() || units == arguments.end()) return nullptr;
    auto data = std::make_unique<CultureBorderData>();
    data->m_rangeToBorder = int(std::strtol(distance->second.c_str(), nullptr, 10));
    data->m_numberNeeded = int(std::strtol(units->second.c_str(), nullptr, 10));
    return data.release();
}

// Linux XP2 RVA 0x20ef700
bool NearCultureBorderRequirement::MeetsRequirement(
    GameModifierAnalysis& analysis, DataPtr baseData, AiMapChanges&) const {
    const auto* data = static_cast<const CultureBorderData*>(baseData);
    if (!analysis.Player || !data || analysis.Opponent == PlayerTypes{-1}) return false;
    const auto* map = Context::Globals::GetMap();
    if (!map || !analysis.Player->external_targets) return false;
    const auto owner = analysis.Player->GetID();
    const auto& army = analysis.Player->GetTargets().GetKnowledgeBase().GetArmyKnowledge(analysis.Opponent);
    int count = 0;
    for (const auto& units : army) {
        for (const auto& unit : units) {
            if (unit.TurnsSinceObservation > 2) continue;
            const HEXVec_i center(unit.Location.x, unit.Location.y);
            bool near = false;
            // Linux XP2 RVA 0x20f2e30
            auto visit = [&near, map, owner](const HEXVec_i& point) {
                if (map->grid.GetPlot(point.i, point.j)) {
                    const auto* plot = map->grid.GetPlot(point.i, point.j);
                    near |= map->BorrowPlot(plot->index)->tile().GetOwner() == owner;
                }
            };
            Hex::EnumerateNeighborhood(center, unsigned(data->m_rangeToBorder), visit);
            count += near;
        }
    }
    return count >= data->m_numberNeeded;
}

// Linux XP2 RVA 0x20ef9e0
GameRequirementAnalysis::DataPtr NearCultureBorderRequirement::clone(DataPtr data) const {
    auto copy = std::make_unique<CultureBorderData>();
    copy->m_rangeToBorder = static_cast<const CultureBorderData*>(data)->m_rangeToBorder;
    copy->m_numberNeeded = static_cast<const CultureBorderData*>(data)->m_numberNeeded;
    return copy.release();
}

// Linux XP2 RVA 0x20f3370
NearCultureBorderRequirement::CultureBorderData::CultureBorderData() = default;

// Linux XP2 RVA 0x20f3a80
NearCultureBorderRequirement::CultureBorderData::~CultureBorderData() = default;

} // namespace GameCore::AI
