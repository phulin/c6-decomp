#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustRockBandLevelDistrict final : public GameEffects::Effects::UnitEffect {
    GameCore::DistrictTypes m_eDistrictType;
    int m_iAmount;
public:
    // XP2 declaration 0x23d6660
    static const char * GetTypeName();
    // XP2 declaration 0x23d6670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d6680
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d6740
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d6760
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
