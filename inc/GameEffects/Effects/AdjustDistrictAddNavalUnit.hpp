#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DistrictTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustDistrictAddNavalUnit final : public GameEffects::Effects::PlayerEffect {
    GameCore::DistrictTypes m_eDistrict;
public:
    // XP2 declaration 0x23cfbe0
    static const char * GetTypeName();
    // XP2 declaration 0x23cfbf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23cfc00
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23cfc70
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cfc90
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23cfcb0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
