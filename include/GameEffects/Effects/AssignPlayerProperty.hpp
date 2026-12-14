#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/World.hpp"

#include <string>

namespace GameEffects::Effects {

class AssignPlayerProperty : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AssignPlayerProperty(Simulation::Modifiers::WorldBindings&);
    ~AssignPlayerProperty() override;
    using GameEffects::Effects::PlayerEffect::Apply;
    using GameEffects::Effects::PlayerEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    uint32_t m_Key;  // 0x8
    std::string m_Value;  // 0x10
    std::string m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
