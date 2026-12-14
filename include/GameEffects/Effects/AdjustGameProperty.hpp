#pragma once

#include "GameEffects/Effects/World.hpp"

namespace GameEffects::Effects {

class AdjustGameProperty : public GameEffects::Effects::GameEffect {
public:
    explicit AdjustGameProperty(Simulation::Modifiers::WorldBindings&);
    ~AdjustGameProperty() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    bool Apply(Simulation::Initialization::Initializer&);
    bool Remove(Simulation::Initialization::Initializer&);
    bool Apply(Game&) override;
    bool Remove(Game&) override;
private:
    std::uint32_t m_Key{};
    std::int32_t m_Amount{};
};

} // namespace GameEffects::Effects
