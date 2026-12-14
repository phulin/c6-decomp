#pragma once

#include "xp2/types.hpp"
#include "c6/modifiers/attachment_effects.hpp"

namespace GameEffects::Effects {

class GrantCityOwnerInfluenceTokenWonder : public GameEffects::Effects::CityEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    GrantCityOwnerInfluenceTokenWonder();
    ~GrantCityOwnerInfluenceTokenWonder() override;
    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const c6::modifiers::Definition&) override;
    bool Apply(c6::found_city::Record& city) override;
    bool Remove(c6::found_city::Record& city) override;
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace GameEffects::Effects
