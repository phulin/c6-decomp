#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/Identifier.hpp"
#include "GameEffects/ModifierId.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AttachModifierIfPromotionClassMatches final : public GameEffects::Effects::UnitEffect {
    GameEffects::Instance * m_pGameEffects;
    GameCore::UnitPromotionClassTypes m_UnitPromotionClassType;
    GameEffects::ModifierId m_ModifierId;
public:
    // XP2 declaration 0x23d8c00
    static const char * GetTypeName();
    // XP2 declaration 0x23d8c10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8c90
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d8dc0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d8e90
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
