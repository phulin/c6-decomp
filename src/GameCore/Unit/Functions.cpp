#include "GameCore/Unit/Functions.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"

#include "GameCore/City/Districts.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Rebase.hpp"

#include <algorithm>
#include <stdexcept>

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c41200
void AdjustParent(Instance* unit, const PlotCoord& location,
                  Simulation::DistrictConstruction::World& districts, Simulation::Rebase& bases) {
    auto& builder = districts.terrain.builder;
    auto& grants = builder.game.grants;
    const auto owner = unit->GetOwner();
    auto& roster = grants.players.at(owner);
    if (roster.movement.units.at(unit->id).GetDomain() != 1 ||
        Simulation::Harvest::GetFormationClass(grants, *unit) != 4) return;

    auto& sites = bases.owner;
    auto& pairs = sites.pairing;
    if (districts.pairing != &pairs || sites.player != owner || &sites.map != &builder.yields.map ||
        &bases.occupants != &grants.occupants)
        throw std::logic_error("air bases must share district map, pairing and owner");
    const auto* plot = sites.map.GetPlot(location);
    if (!plot) throw std::invalid_argument("air parent requires a placed unit");
    const auto child = Simulation::UnitLifetime::GetComponentID(*unit);
    if (const auto* district = districts.EditDistrictAt(location);
        district && district->GetOwner(builder.yields) == owner) {
        const auto parent = district->GetComponentID(builder.yields);
        const auto site = std::ranges::find(sites.districts, parent, &Simulation::CaptureDistrict::key);
        if (site == sites.districts.end() || site->district != district || !district->native)
            throw std::logic_error("missing live district air capacity");
        if (site->GetAirSlots() > 0 && district->native->GetAirUnitCount() < site->GetAirSlots()) {
            pairs.MoveChild(parent, child);
            return;
        }
    }

    if (const auto it = sites.plots.find(plot->index); it != sites.plots.end()) {
        const auto& site = it->second;
        if (site.type != -1 && site.improvement_owner == owner) {
            const int slots = sites.definitions.at(site.type).GetAirSlots();
            const auto parent = site.GetImprovementID(plot->index);
            if (slots > 0 && slots > pairs.GetNumChildren(parent) && pairs.MoveChild(parent, child)) return;
        }
    }

    // No early return in the layer-zero loop. Each later carrier can take the child.
    for (const auto& key : grants.occupants.GetUnits(location, 0u)) {
        if (!key.IsValid() || int(key.GetOwner()) != owner) continue;
        const auto* candidate = roster.FindByID(key.GetID());
        if (!candidate) continue;
        const auto parent = Simulation::UnitLifetime::GetComponentID(*candidate);
        const auto* carrier = bases.Find(parent);
        if (carrier && carrier->GetAirSlots() > 0 && carrier->GetAirSlots() > pairs.GetNumChildren(parent))
            pairs.MoveChild(parent, child);
    }
}

} // namespace GameCore::Unit
