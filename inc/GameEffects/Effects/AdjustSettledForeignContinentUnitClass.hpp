#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustSettledForeignContinentUnitClass final : public GameEffects::Effects::PlayerEffect {
    GameCore::UnitPromotionClassTypes m_eClass;
public:
    // XP2 declaration 0x23d6b40
    static const char * GetTypeName();
    // XP2 declaration 0x23d6b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d6b60
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d6bd0
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d6bf0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d6c10
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
