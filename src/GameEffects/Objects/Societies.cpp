#include "GameEffects/Objects/Societies.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"

#include "GameEffects/Collections/PlayerImprovements.hpp"
#include "GameEffects/Requirements/PlayerIsMajor.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/CityHasCounterspy.hpp"
#include "GameEffects/Requirements/CityIsProducingProject.hpp"

namespace Simulation::Modifiers::Events {

Object SocietyBindings::Resolve(const Requirements::Object& ref) const {
    if (!ref) return {};
    auto object = objects.pool.FindObject(ref->GetInstanceId());
    return object.get() == ref.get() ? object : Object{};
}

GameCore::Game::Signals& SocietyBindings::Signals() const {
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

bool SocietyBindings::Register(GameEffects::RequirementSystem& system, Hash type, std::string_view name) {
    auto bind = [&]<class T>() {
        if (name != T::GetTypeName()) return false;
        system.leaf_types[type].create = [this] { return std::make_shared<T>(*this); };
        return true;
    };
    return bind.operator()<GameEffects::Requirements::PlayerIsMajor>() ||
           bind.operator()<GameEffects::Requirements::CityHasCounterspy>() ||
           bind.operator()<GameEffects::Requirements::CityIsProducingProject>();
}

} // namespace Simulation::Modifiers::Events
