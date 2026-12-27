#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/ArgumentNumeric.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class GrantYieldBasedOnCurrentYieldRate final : public GameEffects::Effects::PlayerEffect {
    GameCore::YieldTypes m_YieldToGrant;
    GameCore::YieldTypes m_YieldToBaseOn;
    GameEffects::ArgumentNumeric m_Multiplier;
public:
    // XP2 declaration 0x236ed60
    static const char * GetTypeName();
    // XP2 declaration 0x236ed70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236ed80
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236ee80
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x236eef0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x236ef00
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
