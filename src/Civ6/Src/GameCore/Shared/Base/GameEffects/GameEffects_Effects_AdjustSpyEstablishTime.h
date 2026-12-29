#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustSpyEstablishTime final : public GameEffects::Effects::UnitEffect {
    int m_iReductionPercent;
public:
    // XP2 declaration 0x2354250
    static const char * GetTypeName();
    // XP2 declaration 0x2354260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2354270
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2354310
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2354330
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
