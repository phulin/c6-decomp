#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantPlot final : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x236c540
    static const char * GetTypeName();
    // XP2 declaration 0x236c550
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c560
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236c600
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236c610
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
