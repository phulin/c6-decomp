#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameEffects/Collections/PlayerUnitCombatResults.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Objects/PlotEvents.hpp"
#include "GameEffects/Collections/AllArtifactExtractions.hpp"
#include "GameEffects/Collections/AllUnitDeaths.hpp"
#include "GameEffects/Effects/GrantFreeUnitOnPlot.hpp"
#include "GameEffects/Effects/StealPopOnPlotToCreateUnit.hpp"
#include "GameEffects/Requirements/UnitFormationClassMatches.hpp"
#include "GameEffects/Requirements/CombatOtherPlayerIsHuman.hpp"
#include "GameEffects/Requirements/CombatResultsAttackingUnitHasTag.hpp"
#include "GameEffects/Requirements/CombatResultsDefenderIsDistrict.hpp"
#include "GameEffects/Requirements/PlayerIsBarbarian.hpp"
#include "GameEffects/Requirements/RandomValueLessThan.hpp"
#include "GameEffects/Requirements/UnitDeathKilledBySpecificUnitType.hpp"
#include "GameEffects/Requirements/UnitDeathKilledByUnit.hpp"
#include "GameEffects/Requirements/UnitDeathSpecificUnitType.hpp"
#include "GameEffects/Requirements/UnitDeathXTurnsAgo.hpp"
#include "GameEffects/Collections/CombatResults.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"

namespace Simulation::Modifiers::Events {

Initialization::StartingGrants& PlotEvents::Grants() const { return objects.world.grants; }

const GameCore::Game::Stats* PlotEvents::Stats() const {
    const auto* registry = Grants().game.components;
    return registry ? GameCore::Game::Stats::Get(*registry) : standalone_stats;
}

Object PlotEvents::Resolve(const Requirements::Object& ref) const {
    if (!ref) return {};
    auto object = objects.pool.FindObject(ref->GetInstanceId());
    if (object.get() == ref.get()) return object;
    // CombatProposals owns its own serials, which can collide with pool IDs.
    if (proposals)
        for (const auto& proposal : proposals->GetCollection())
            if (proposal.get() == ref.get()) return proposal;
    return {};
}

GameEffects::ArgumentProcessor PlotEvents::Arguments(const Requirements::Parameters& p) const {
    GameEffects::ArgumentProcessor args(p, [this](const auto& ref) { return Resolve(ref); });
    args.functions = functions;
    return args;
}

Id PlotEvents::UnitType(const GameEffects::ArgumentProcessor& args) const {
    std::string type;
    return args.TryGetValue("UnitType", type) ? Grants().FindIndex(type.c_str()) : -1;
}

City* PlotEvents::OwningCity(const GameEffects::IPlotInterface& view) const {
    const auto* plot = objects.plots.map.GetPlot(view.GetPlotIndex());
    if (!plot) return nullptr;
    return objects.FindCity(TeleportOperations::GetOwningCity(objects.plots.plots.at(plot->index)));
}

Id PlotEvents::Scale(Id value, Hash type) const {
    if (type != UINT32_MAX && Grants().duration_speed)
        return Grants().duration_speed->AdjustForGameSpeed(value, type);
    return Grants().AdjustForGameSpeed(value);
}

bool PlotEvents::Spawn(const Object& context, const Object& subject, Id type, bool unique,
                       bool alternative, std::optional<Id> population_cost) const {
    auto* owner = dynamic_cast<PlayerInterface*>(context.get());
    auto* plot = subject ? subject->QueryInterface<GameEffects::IPlotInterface>() : nullptr;
    if (!owner || !plot || !owner->GetPlayer()) return false;
    const auto id = owner->GetPlayer()->GetID();
    auto& grants = Grants();
    const auto build = unique ? grants.State(id).GetBuildUnit(type) : type;
    // XP2 checks the original definition and treats an unusable target as handled.
    if (type == -1 || !grants.FindUnitDefinition(type) || !plot->GetPlotLocation().IsValid()) return true;
    if (population_cost) {
        auto* city = OwningCity(*plot);
        if (!city || city->city.GetPopulation() <= *population_cost) return false;
        city->city.ChangePopulation(Id(0u - *population_cost), population ? population(*city) : nullptr);
    }
    // A failed creation does not refund the population.
    auto* player = owner->EditPlayer();
    if (!player) return true;
    auto* unit = grants.InitUnit(player->GetID(), build, plot->GetPlotLocation());
    if (!unit) return true;
    if (alternative) {
        auto destination = PlotCoord::Default();
        if (grants.IsValidLocation(*unit, plot->GetPlotLocation(), 16, &destination, INT32_MAX) == 2) {
            grants.Set(*unit, destination, 1, 0);
        } else {
            const auto layer = unit->GetLocationLayer(grants.occupants);
            const auto& occupants = grants.occupants.GetUnits(unit->GetLocation(), layer);
            if (std::ranges::count(occupants, GameCore::PlayerTypes(unit->GetOwner()), &GameCore::Player::ComponentID::GetOwner) > 1)
                if (const auto* other = grants.FindAlternateLocation(*unit, plot->GetPlotLocation(), 3, true))
                    grants.Set(*unit, other->location, 1, 0);
        }
    }
    if (!unit->GetLocation().IsValid()) units.DestroyUnit(unit, false);
    return true;
}

std::optional<CollectionFactory> PlotEvents::Collection(Hash type, std::string_view name) {
    using namespace GameEffects::Collections;
    auto make = [this, type]<class T>() {
        return CollectionFactory{type, [this](const Object& owner) {
            auto collection = std::make_shared<T>(*this);
            return collection->Initialize(owner) ? collection : nullptr;
        }};
    };
    if (name == AllArtifactExtractions::GetTypeName()) return make.operator()<AllArtifactExtractions>();
    if (name == AllUnitDeaths::GetTypeName()) return make.operator()<AllUnitDeaths>();
    if (name == PlayerUnitCombatResults::GetTypeName()) return make.operator()<PlayerUnitCombatResults>();
    if (name == CombatResults::GetTypeName()) return make.operator()<CombatResults>();
    return {};
}

std::optional<EffectFactory> PlotEvents::Effect(Hash type, std::string_view name) {
    using namespace GameEffects::Effects;
    if (name == GrantFreeUnitOnPlot::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GrantFreeUnitOnPlot>(*this); });
    if (name == StealPopOnPlotToCreateUnit::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<StealPopOnPlotToCreateUnit>(*this); });
    return {};
}

bool PlotEvents::Register(GameEffects::RequirementSystem& system, Hash type, std::string_view name) {
    using namespace GameEffects::Requirements;
    auto bind = [&]<class T>() {
        if (name != T::GetTypeName()) return false;
        system.leaf_types[type].create = [this] { return std::make_shared<T>(*this); };
        return true;
    };
    return bind.operator()<PlayerIsBarbarian>() || bind.operator()<CombatOtherPlayerIsHuman>() ||
           bind.operator()<CombatResultsAttackingUnitHasTag>() || bind.operator()<CombatResultsDefenderIsDistrict>() ||
           bind.operator()<UnitFormationClassMatches>() ||
           bind.operator()<RandomValueLessThan>() || bind.operator()<UnitDeathSpecificUnitType>() ||
           bind.operator()<UnitDeathKilledByUnit>() || bind.operator()<UnitDeathKilledBySpecificUnitType>() ||
           bind.operator()<GameEffects::Requirements::UnitDeathXTurnsAgo>();
}

} // namespace Simulation::Modifiers::Events
