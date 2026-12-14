#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/world_effects.hpp"

namespace GameEffects::Effects {

class AdjustDistrictProperty : public GameEffects::Effects::DistrictEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    explicit AdjustDistrictProperty(c6::modifiers::WorldBindings& bindings);
    ~AdjustDistrictProperty() override;
    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::DistrictWork& district) override;
    bool Remove(c6::DistrictWork& district) override;
private:
    c6::modifiers::WorldBindings& data_;
    uint32_t m_Key;  // 0x8
    int32_t m_Amount;  // 0xc
};

} // namespace GameEffects::Effects
