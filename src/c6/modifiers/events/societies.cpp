#include "c6/modifiers/events/societies.hpp"

#include "GameEffects/Collections/PlayerImprovements.hpp"
#include "GameEffects/Requirements/PlayerIsMajor.hpp"
#include "c6/requirements/requirement_system.hpp"
#include "c6/requirements/requirements_city_has_counterspy.hpp"
#include "c6/requirements/requirements_city_is_producing_project.hpp"

namespace c6::modifiers::events {

Object SocietyBindings::Resolve(const requirements::Object& ref) const {
    if (!ref) return {};
    auto object = objects.pool.FindObject(ref->GetInstanceId());
    return object.get() == ref.get() ? object : Object{};
}

initialization::GameSignals& SocietyBindings::Signals() const {
    return objects.world.grants.game.GetSignals();
}

std::optional<CollectionFactory> SocietyBindings::Collection(Hash type, std::string_view name) {
    using GameEffects::Collections::PlayerImprovements;
    if (name != PlayerImprovements::GetTypeName()) return {};
    return CollectionFactory{type, [this](const Object& owner) {
        auto collection = std::make_shared<PlayerImprovements>(*this);
        return collection->Initialize(owner) ? collection : nullptr;
    }};
}

bool SocietyBindings::Register(RequirementSystem& system, Hash type, std::string_view name) {
    auto bind = [&]<class T>() {
        if (name != T::GetTypeName()) return false;
        system.leaf_types[type].create = [this] { return std::make_shared<T>(*this); };
        return true;
    };
    return bind.operator()<GameEffects::Requirements::PlayerIsMajor>() ||
           bind.operator()<requirements::CityHasCounterspy>() ||
           bind.operator()<requirements::CityIsProducingProject>();
}

} // namespace c6::modifiers::events
