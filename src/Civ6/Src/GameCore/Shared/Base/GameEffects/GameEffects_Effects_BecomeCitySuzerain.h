#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class BecomeCitySuzerain final : public GameEffects::Effects::UnitEffect {
    bool m_bRemoveOthers;
public:
    // XP2 declaration 0x235e740
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235e720
    static const char * GetTypeName();
    // XP2 declaration 0x235e730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235e7a0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235e890
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x235e8a0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
