#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameEffects/Effects/UnitEffect.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Effects {

class AdjustTourismBombDistrict final : public GameEffects::Effects::UnitEffect {
    GameCore::DistrictTypes m_eDistrictType;
    int m_iAmount;
public:
    // XP2 declaration 0x23d7080
    static const char * GetTypeName();
    // XP2 declaration 0x23d7090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d70a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7160
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7180
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
