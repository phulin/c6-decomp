#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameEffects/Effects/BaseEffect.hpp"
#include "GameEffects/Identifier.hpp"
#include "GameEffects/ModifierId.hpp"
#include "GameEffects/ModifierObjectReference.hpp"

namespace GameEffects::Effects {

class GrantUnitByClassAndApplyAbility final : public GameEffects::Effects::BaseEffect {
    GameCore::UnitPromotionClassTypes m_eClass;
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierObjectReference m_Owner;
    GameEffects::ModifierId m_ModifierId;
public:
    // XP2 declaration 0x236d8e0
    static const char * GetTypeName();
    // XP2 declaration 0x236d8f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236d900
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236da80
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236dd60
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236dd70
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
