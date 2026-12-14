#include "c6/requirements/scenario.hpp"
#include "c6/requirements/scenario_victory.hpp"
#include "c6/requirements/requirement_system.hpp"
#include "GameEffects/Requirements/CityLocationMatches.hpp"
#include "GameEffects/Requirements/CityIsOriginalCapital.hpp"
#include "GameEffects/Requirements/Met.hpp"
#include "GameEffects/Requirements/NotMet.hpp"
#include <type_traits>
#include "GameEffects/Requirements/GameIsMultiplayer.hpp"
#include "GameEffects/Requirements/PlayerLeaderTagMatches.hpp"
#include "GameEffects/Requirements/PlayerLeaderTypeMatches.hpp"
#include "c6/requirements/requirements_player_has_at_least_num_buildings.hpp"
#include "c6/requirements/requirements_player_has_great_person.hpp"
#include "c6/requirements/requirements_player_meets_score_threshold.hpp"
#include "c6/requirements/requirements_plot_property_matches.hpp"
#include "c6/requirements/requirements_specific_leader_eliminated.hpp"
#include "c6/requirements/requirements_unit_has_ability.hpp"

namespace c6::requirements {

modifiers::Object Scenario::Resolve(const Object& ref) const {
    if (!ref) return {};
    auto object = objects.pool.FindObject(ref->GetInstanceId());
    return object.get() == ref.get() ? object : nullptr;
}

modifiers::ArgumentProcessor Scenario::Arguments(const Parameters& parameters) const {
    modifiers::ArgumentProcessor args(parameters, [this](const Object& ref) { return Resolve(ref); });
    args.functions = functions;
    return args;
}

bool Scenario::Register(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) {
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
           bind.operator()<PlayerHasAtLeastNumBuildings>() ||
           bind.operator()<PlayerHasGreatPerson>() ||
           bind.operator()<PlayerMeetsScoreThreshold>() ||
           bind.operator()<PlotPropertyMatches>() ||
           bind.operator()<SpecificLeaderEliminated>() ||
           bind.operator()<UnitHasAbility>() ||
           (victories && victories->Register(system, type, name));
}

} // namespace c6::requirements
