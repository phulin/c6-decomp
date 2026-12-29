#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustBoostAllSpies final : public GameEffects::Effects::UnitEffect {
    int m_iAmount;
    bool m_bDefense;
public:
    // XP2 declaration 0x23ce190
    static const char * GetTypeName();
    // XP2 declaration 0x23ce1a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ce1b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23ce270
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23ce2b0
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
