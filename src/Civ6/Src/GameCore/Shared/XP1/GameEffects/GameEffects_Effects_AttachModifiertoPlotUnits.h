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

class AttachModifierPlotUnitsEffect final : public GameEffects::Effects::BaseEffect {
    GameEffects::Instance * m_pGameEffects;
    GameEffects::ModifierId m_ModifierId;
    GameEffects::ArgumentList m_Arguments;
public:
    // XP2 declaration 0x259af80
    AttachModifierPlotUnitsEffect() = default;
    AttachModifierPlotUnitsEffect(const GameEffects::Effects::AttachModifierPlotUnitsEffect &);
    AttachModifierPlotUnitsEffect(GameEffects::Effects::AttachModifierPlotUnitsEffect &&);
    GameEffects::Effects::AttachModifierPlotUnitsEffect & operator=(const GameEffects::Effects::AttachModifierPlotUnitsEffect &);
    GameEffects::Effects::AttachModifierPlotUnitsEffect & operator=(GameEffects::Effects::AttachModifierPlotUnitsEffect &&);
    // XP2 declaration 0x24369d0
    // XP2 declaration 0x2436a00
    virtual ~AttachModifierPlotUnitsEffect() = default;
    // XP2 declaration 0x23ab240
    static const char * GetTypeName();
    // XP2 declaration 0x23ab250
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ab2a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ab480
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23ab6d0
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x23ab6e0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
