#pragma once

#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustGameProperty : public GameEffects::Effects::GameEffect {
public:
    explicit AdjustGameProperty(c6::modifiers::WorldBindings&);
    ~AdjustGameProperty() override;
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(const c6::modifiers::Object&) override;
    bool Remove(const c6::modifiers::Object&) override;
    bool Apply(c6::initialization::Initializer&);
    bool Remove(c6::initialization::Initializer&);
    bool Apply(Game&) override;
    bool Remove(Game&) override;
private:
    std::uint32_t m_Key{};
    std::int32_t m_Amount{};
};

} // namespace GameEffects::Effects
