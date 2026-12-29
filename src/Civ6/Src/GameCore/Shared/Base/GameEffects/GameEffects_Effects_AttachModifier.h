#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class AttachModifierEffect final : public GameEffects::Effects::BaseEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierId m_ModifierId;
    GameEffects::ArgumentList m_Arguments;
public:
    // XP2 declaration 0x24d0d00
    AttachModifierEffect() = default;
    AttachModifierEffect(const GameEffects::Effects::AttachModifierEffect &);
    AttachModifierEffect(GameEffects::Effects::AttachModifierEffect &&);
    GameEffects::Effects::AttachModifierEffect & operator=(const GameEffects::Effects::AttachModifierEffect &);
    GameEffects::Effects::AttachModifierEffect & operator=(GameEffects::Effects::AttachModifierEffect &&);
    // XP2 declaration 0x2433af0
    // XP2 declaration 0x2433b20
    virtual ~AttachModifierEffect() = default;
    // XP2 declaration 0x235e370
    static const char * GetTypeName();
    // XP2 declaration 0x235e380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235e3d0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235e5b0
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x235e650
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x235e710
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
