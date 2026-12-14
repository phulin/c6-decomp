#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

class GrantCityOwnerInfluenceTokenWonder : public GameEffects::Effects::CityEffect {
public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    GrantCityOwnerInfluenceTokenWonder();
    ~GrantCityOwnerInfluenceTokenWonder() override;
    using GameEffects::Effects::CityEffect::Apply;
    using GameEffects::Effects::CityEffect::Remove;
    bool Initialize(const Simulation::Modifiers::Definition&) override;
    bool Apply(GameCore::City::Instance& city) override;
    bool Remove(GameCore::City::Instance& city) override;
private:
    GameCore::YieldTypes m_Yield;  // 0x8
    int m_Amount;  // 0xc
};

} // namespace GameEffects::Effects
