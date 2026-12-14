#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class AdjustUnitMaxLevel : public GameEffects::Effects::CityEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    AdjustUnitMaxLevel();
    ~AdjustUnitMaxLevel() override;
    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::found_city::Record&) override;
    bool Remove(c6::found_city::Record&) override;
private:
    int m_Amount;  // 0x8
};

} // namespace GameEffects::Effects
