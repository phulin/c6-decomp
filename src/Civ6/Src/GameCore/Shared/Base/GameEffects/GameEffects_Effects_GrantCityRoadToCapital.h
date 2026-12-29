#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class GrantCityRoadToCapital final : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2369cb0
    static const char * GetTypeName();
    // XP2 declaration 0x2369cc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369cd0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x2369d40
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x2369d50
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
