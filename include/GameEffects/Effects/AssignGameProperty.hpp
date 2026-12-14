#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

#include <string>

namespace GameEffects::Effects {

class AssignGameProperty : public GameEffects::Effects::GameEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AssignGameProperty(Simulation::Modifiers::WorldBindings&);
    ~AssignGameProperty() override;
    using GameEffects::Effects::GameEffect::Apply;
    using GameEffects::Effects::GameEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(Simulation::Initialization::Initializer&);
    bool Remove(Simulation::Initialization::Initializer&);
    bool Apply(const Simulation::Modifiers::Object&) override;
    bool Remove(const Simulation::Modifiers::Object&) override;
    bool Apply(Game&) override;
    bool Remove(Game&) override;
private:
    uint32_t m_Key;  // 0x8
    std::string m_Value;  // 0x10
    std::string m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
