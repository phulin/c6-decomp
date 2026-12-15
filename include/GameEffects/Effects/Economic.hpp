#pragma once

#include "GameCore/Game/Economic/Manager.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <string_view>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433bc0
struct CityGrantRandomResourceProduct final : Simulation::Modifiers::ObjectEffectAdapter {
    explicit CityGrantRandomResourceProduct(GameCore::Game::Economic::Manager& manager) : manager(manager) {}
    GameCore::Game::Economic::Manager& manager;
    Simulation::Monopolies::Int resource = -1;
    static std::string_view GetTypeName();
    [[nodiscard]] Simulation::Monopolies::Int GetDefinitionIndex(const GameEffects::ArgumentProcessor&, std::string_view, Simulation::Monopolies::Int fallback) const;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Apply(GameCore::City::Instance*);
    bool Remove(const Simulation::Modifiers::Object&) override;
    bool SupportsRemove() const override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24d2510
    static void Construct();
};

} // namespace GameEffects::Effects
