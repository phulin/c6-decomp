#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustUnitCombatStrength.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_UnitEffect.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class AdjustUnitCombatStrengthForEra final : public GameEffects::Effects::UnitEffect {
    GameEffects::Effects::StrengthTypes m_eType;
    int m_iAncientEraAmount;
    int m_iMedievalEraAmount;
    int m_iClassicalEraAmount;
    int m_iRenaissanceEraAmount;
    int m_iIndustrialEraAmount;
    int m_iModernEraAmount;
    int m_iAtomicEraAmount;
    int m_iInformationEraAmount;
    int m_iFutureEraAmount;
public:
    // XP2 declaration 0x23561a0
    static const char * GetTypeName();
    // XP2 declaration 0x23561b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23561c0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);
    // XP2 declaration 0x2356690
    virtual bool Apply(GameEffects::UnitReference object);
    // XP2 declaration 0x2356810
    virtual bool Remove(GameEffects::UnitReference object);
private:
    // XP2 declaration 0x2356720
    int GetEraAmount(GameEffects::UnitReference object) const;
};

} // namespace GameEffects::Effects
