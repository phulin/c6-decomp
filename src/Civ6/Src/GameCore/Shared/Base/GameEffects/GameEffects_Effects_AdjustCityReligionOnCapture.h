#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustCityReligionOnCapture final : public GameEffects::Effects::UnitEffect {
    int m_bReligionCapture;
public:
    // XP2 declaration 0x2347a60
    static const char * GetTypeName();
    // XP2 declaration 0x2347a70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2347a80
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2347af0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2347b10
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x2347b20
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
