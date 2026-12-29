#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitProperty final : public GameEffects::Effects::UnitEffect {
    uint32_t m_Key;
    int32_t m_Amount;
public:
    // XP2 declaration 0x235a930
    static const char * GetTypeName();
    // XP2 declaration 0x235a940
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a950
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235aa40
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235aa90
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
