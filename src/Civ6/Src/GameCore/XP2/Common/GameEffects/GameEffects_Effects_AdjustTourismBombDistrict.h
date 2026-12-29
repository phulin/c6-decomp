#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustTourismBombDistrict final : public GameEffects::Effects::UnitEffect {
    GameCore::DistrictTypes m_eDistrictType;
    int m_iAmount;
public:
    // XP2 declaration 0x23d7080
    static const char * GetTypeName();
    // XP2 declaration 0x23d7090
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d70a0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x23d7160
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x23d7180
    virtual bool Remove(GameEffects::UnitReference object);
};

} // namespace GameEffects::Effects
