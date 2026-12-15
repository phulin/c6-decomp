#pragma once

#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Factories/RequirementFactory.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"

namespace Simulation::Requirements {

void RegisterCombatRequirements(GameEffects::RequirementLibrary&);
void RegisterEmergencyRequirements(GameEffects::RequirementLibrary&);
void RegisterPlayerRequirements(GameEffects::RequirementLibrary&);
void RegisterReligionRequirements(GameEffects::RequirementLibrary&);
void RegisterVictoryRequirements(GameEffects::RequirementLibrary&);
void RegisterPhysicalRequirements(GameEffects::RequirementLibrary&);
void RegisterUnitRequirements(GameEffects::RequirementLibrary&);
void RegisterCityHistoryRequirements(GameEffects::RequirementLibrary&);
void RegisterCollectionRequirements(GameEffects::RequirementLibrary&);
void RegisterGameRequirements(GameEffects::RequirementLibrary&);
void RegisterTradeRequirements(GameEffects::RequirementLibrary&);

template<class... Leaves>
struct NativeRequirements {
    static void Register(GameEffects::RequirementLibrary& library) {
        const auto bind = [&]<class T>() {
            const auto type = GameCore::Utilities::MakeHash(T::GetTypeName());
            if (!library.GetRequirementFactoryByType(type))
                library.Register(type, std::make_unique<GameEffects::Factories::RequirementFactory<T>>());
        };
        (bind.template operator()<Leaves>(), ...);
    }
    static bool Contains(std::uint32_t type, std::string_view name) {
        return ((name == Leaves::GetTypeName() && type == GameCore::Utilities::MakeHash(Leaves::GetTypeName())) || ...);
    }
};

template<class... Leaves, class Data>
bool RegisterLeaf(GameEffects::RequirementSystem& system, std::uint32_t type, std::string_view name, Data& data) {
    const auto bind = [&]<class T>() {
        if (name != T::GetTypeName()) return false;
        system.leaf_types[type].create = [&data] { return std::make_shared<T>(data); };
        return true;
    };
    return (bind.template operator()<Leaves>() || ...);
}

} // namespace Simulation::Requirements
