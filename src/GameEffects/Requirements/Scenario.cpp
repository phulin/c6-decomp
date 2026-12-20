#include "GameEffects/Requirements/Scenario.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Requirements/ScenarioVictory.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/CityLocationMatches.hpp"
#include "GameEffects/Requirements/CityIsOriginalCapital.hpp"
#include "GameEffects/Requirements/Met.hpp"
#include "GameEffects/Requirements/NotMet.hpp"
#include <type_traits>
#include "GameEffects/Requirements/GameIsMultiplayer.hpp"
#include "GameEffects/Requirements/PlayerLeaderTagMatches.hpp"
#include "GameEffects/Requirements/PlayerLeaderTypeMatches.hpp"
#include "GameEffects/Requirements/PlayerHasAtLeastNumBuildings.hpp"
#include "GameEffects/Requirements/PlayerHasGreatPerson.hpp"
#include "GameEffects/Requirements/PlayerMeetsScoreThreshold.hpp"
#include "GameEffects/Requirements/PlotPropertyMatches.hpp"
#include "GameEffects/Requirements/SpecificLeaderEliminated.hpp"
#include "GameEffects/Requirements/UnitHasAbility.hpp"

namespace Simulation::Requirements {

Initialization::Initializer& Scenario::Game() const { return objects.world.grants.game; }

Modifiers::Object Scenario::Resolve(const Object& ref) const {
    if (!ref) return {};
    auto object = objects.pool.FindObject(ref->GetInstanceId());
    return object.get() == ref.get() ? object : nullptr;
}

GameEffects::ArgumentProcessor Scenario::Arguments(const Parameters& parameters) const {
    GameEffects::ArgumentProcessor args(parameters, [this](const Object& ref) { return Resolve(ref); });
    args.functions = functions;
    return args;
}

bool Scenario::Register(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    auto bind = [&]<class T>() {
        if (name != T::GetTypeName()) return false;
        system.leaf_types[type].create = [this] {
            if constexpr (std::is_constructible_v<T, Scenario&>) return std::make_shared<T>(*this);
            else return std::make_shared<T>();
        };
        return true;
    };
    return bind.operator()<GameEffects::Requirements::Met>() ||
           bind.operator()<GameEffects::Requirements::NotMet>() ||
           bind.operator()<GameEffects::Requirements::CityIsOriginalCapital>() ||
           bind.operator()<GameEffects::Requirements::CityLocationMatches>() ||
           bind.operator()<GameEffects::Requirements::GameIsMultiplayer>() ||
           bind.operator()<GameEffects::Requirements::PlayerLeaderTagMatches>() ||
           bind.operator()<GameEffects::Requirements::PlayerLeaderTypeMatches>() ||
           bind.operator()<GameEffects::Requirements::PlayerHasAtLeastNumBuildings>() ||
           bind.operator()<GameEffects::Requirements::PlayerHasGreatPerson>() ||
           bind.operator()<GameEffects::Requirements::PlayerMeetsScoreThreshold>() ||
           bind.operator()<GameEffects::Requirements::PlotPropertyMatches>() ||
           bind.operator()<GameEffects::Requirements::SpecificLeaderEliminated>() ||
           bind.operator()<GameEffects::Requirements::UnitHasAbility>() ||
           (victories && victories->Register(system, type, name));
}

} // namespace Simulation::Requirements
