#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_CityEffect.h"

namespace GameEffects::Effects {

class GrantProductionInCity final : public GameEffects::Effects::CityEffect {
    int m_Amount;
    bool m_KeepOverflow;
public:
    // XP2 declaration 0x236c620
    static const char * GetTypeName();
    // XP2 declaration 0x236c630
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236c640
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236c6f0
    virtual bool Apply(GameEffects::CityReference object);
    // XP2 declaration 0x236c750
    virtual bool Remove(GameEffects::CityReference object);
    // XP2 declaration 0x236c760
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
