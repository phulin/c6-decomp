#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class GrantFreeUnitByDomain final : public GameEffects::Effects::UnitEffect {
    std::string m_Domain;
public:
    // XP2 declaration 0x236b100
    static const char * GetTypeName();
    // XP2 declaration 0x236b110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x236b120
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x236b210
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x236b360
    virtual bool Remove(GameEffects::UnitReference object);
    // XP2 declaration 0x236b370
    virtual bool SupportsRemove() const;
};

} // namespace GameEffects::Effects
