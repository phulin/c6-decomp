#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/CivicTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/PlayerReference.hpp"

namespace GameEffects::Effects {

class AdjustDistrictPrereq final : public GameEffects::Effects::PlayerEffect {
    GameCore::CivicTypes m_eCivic;
    GameCore::DistrictTypes m_eDistrict;
    GameCore::TechTypes m_eTech;
public:
    // XP2 declaration 0x23d0050
    static const char * GetTypeName();
    // XP2 declaration 0x23d0060
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d0070
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d0150
    virtual bool Apply(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d01a0
    virtual bool Remove(GameEffects::PlayerReference object);
    // XP2 declaration 0x23d01b0
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
