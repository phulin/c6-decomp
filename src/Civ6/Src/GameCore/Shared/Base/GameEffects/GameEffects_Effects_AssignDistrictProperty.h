#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_DistrictEffect.h"

namespace GameEffects::Effects {

class AssignDistrictProperty final : public GameEffects::Effects::DistrictEffect {
    uint32_t m_Key;
    std::string m_Value;
    std::string m_RemoveValue;
public:
    // XP2 declaration 0x235d390
    static const char * GetTypeName();
    // XP2 declaration 0x235d3a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235d3b0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x235d5c0
    virtual bool Apply(GameEffects::DistrictReference object);
    // XP2 declaration 0x235d690
    virtual bool Remove(GameEffects::DistrictReference object);
};

} // namespace GameEffects::Effects
