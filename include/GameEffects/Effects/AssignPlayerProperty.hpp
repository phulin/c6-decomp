#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

#include <string>

namespace GameEffects::Effects {

class AssignPlayerProperty : public GameEffects::Effects::PlayerEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AssignPlayerProperty(c6::modifiers::WorldBindings&);
    ~AssignPlayerProperty() override;
    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const Player&) override;
    bool Remove(const Player&) override;
private:
    uint32_t m_Key;  // 0x8
    std::string m_Value;  // 0x10
    std::string m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
