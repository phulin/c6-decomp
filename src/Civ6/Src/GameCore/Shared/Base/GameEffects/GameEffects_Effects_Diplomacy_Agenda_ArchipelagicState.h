#pragma once

namespace GameEffects { struct EffectParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_Diplomacy_SimpleEffect.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Effects {

class DiplomacyAgendaArchipelagicState final : public GameEffects::Effects::DiplomacySimpleEffect {
    GameCore::FixedPoint m_fAcceptableIslandPercentage;
    int m_iMaxTilesSmallIsland;
    int m_iMaxTilesMediumIsland;
    int m_iMaxTilesLargeIsland;
    int m_iMaxPositiveModifier;
    int m_iMaxNegativeModifier;
public:
    // XP2 declaration 0x2360100
    static const char * GetTypeName();
    // XP2 declaration 0x2360110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23603a0
    virtual bool Apply(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23606e0
    virtual bool Remove(const GameEffects::PlayerReference & object, int modifierId);
    // XP2 declaration 0x23606f0
    virtual bool SupportsRemove() const;
    // XP2 declaration 0x2360700
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
protected:
    // XP2 declaration 0x2433ca0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
private:
    // XP2 declaration 0x23605b0
#ifdef _MSC_VER
    GameCore::FixedPoint GetIslandPercentage(const GameCore::Player::Instance * object);
#else
    GameCore::FixedPoint GetIslandPercentage(const GameEffects::PlayerReference & object);
#endif
    // XP2 declaration 0x2360120
    virtual bool DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters);
};

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433ca0
inline const char * DiplomacyAgendaArchipelagicState::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ARCHIPELAGIC_STATE";
}

} // namespace GameEffects::Effects
