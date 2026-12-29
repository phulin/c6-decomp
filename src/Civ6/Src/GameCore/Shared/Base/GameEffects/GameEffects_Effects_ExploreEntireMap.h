#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_PlayerEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class ExploreEntireMap final : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2369810
    static const char * GetTypeName();
    // XP2 declaration 0x2369820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369830
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x2369860
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x2369870
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
