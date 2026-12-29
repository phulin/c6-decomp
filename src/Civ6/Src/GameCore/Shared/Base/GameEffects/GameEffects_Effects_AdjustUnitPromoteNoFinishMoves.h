#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitPromoteNoFinishMoves final : public GameEffects::Effects::UnitEffect {
    bool m_NoFinishMoves;
public:
    // XP2 declaration 0x235a840
    static const char * GetTypeName();
    // XP2 declaration 0x235a850
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235a860
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235a8c0
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x235a8f0
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x235a920
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
