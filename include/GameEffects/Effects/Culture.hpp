#pragma once

#include "GameCore/Player/Culture.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Effects {

// Argument processor results. Missing definition references resolve to -1.
// Linux XP2 RVA 0x2430e50
struct AddCultureBombTrigger {
    Simulation::Civics::CultureBombTrigger trigger{};
    bool Initialize(const Simulation::Civics::CultureBombTrigger& arguments = {});
    bool Apply(GameCore::Player::Culture&) const;
    bool Remove(GameCore::Player::Culture&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2468ff0
    static void Construct();
};

// Linux XP2 RVA 0x2438720
struct AllDistrictsCultureBomb {
    bool Initialize();
    bool Apply(GameCore::Player::Culture&, std::span<const Simulation::ZoningDefinition>) const;
    bool Remove(GameCore::Player::Culture&, std::span<const Simulation::ZoningDefinition>) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2616910
    static void Construct();
};

} // namespace GameEffects::Effects
