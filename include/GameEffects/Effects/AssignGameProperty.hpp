#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

#include <string>

namespace GameEffects::Effects {

class AssignGameProperty : public GameEffects::Effects::GameEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AssignGameProperty(c6::modifiers::WorldBindings&);
    ~AssignGameProperty() override;
    using GameEffect::Apply;
    using GameEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::initialization::Initializer&);
    bool Remove(c6::initialization::Initializer&);
    bool Apply(const c6::modifiers::Object&) override;
    bool Remove(const c6::modifiers::Object&) override;
    bool Apply(Game&) override;
    bool Remove(Game&) override;
private:
    uint32_t m_Key;  // 0x8
    std::string m_Value;  // 0x10
    std::string m_RemoveValue;  // 0x28
};

} // namespace GameEffects::Effects
