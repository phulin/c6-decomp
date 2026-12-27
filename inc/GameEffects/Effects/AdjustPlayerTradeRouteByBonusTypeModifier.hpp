#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/MinorCivBonusTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustPlayerTradeRouteByBonusTypeModifier final : public GameEffects::Effects::PlayerEffect {
    GameCore::MinorCivBonusTypes m_eMinorCivType;
    int m_iAmount;
public:
    // XP2 declaration 0x23d5650
    static const char * GetTypeName();
    // XP2 declaration 0x23d5660
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d5670
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d5730
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d5760
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d5790
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
