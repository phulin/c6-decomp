#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Effects_BaseEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Effects {

class GrantFreeUnitOnPlot final : public GameEffects::Effects::BaseEffect {
    GameCore::UnitTypes m_UnitType;
    bool m_AllowUniqueOverride;
    bool m_AllowAlternative;
    GameEffects::ModifierObjectReference m_Owner;
public:
    // XP2 declaration 0x236b530
    static const char * GetTypeName();
    // XP2 declaration 0x236b540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236b550
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236b670
    virtual bool Apply(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236b980
    virtual bool Remove(const GameEffects::ModifierObjectReference & object, int modifierId);
    // XP2 declaration 0x236b990
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
