#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class AdjustReligionAmenitiesForMinimumFollowers final : public GameEffects::Effects::CityEffect {
    int m_Amenities;
    int m_Followers;
public:
    // XP2 declaration 0x23d64f0
    static const char * GetTypeName();
    // XP2 declaration 0x23d6500
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d6510
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d65e0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x23d6620
    virtual bool Remove(GameEffects::CityReference object);
};

} // namespace GameEffects::Effects
