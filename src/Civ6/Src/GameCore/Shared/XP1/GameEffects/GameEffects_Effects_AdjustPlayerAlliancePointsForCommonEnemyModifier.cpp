#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustPlayerAlliancePointsForCommonEnemyModifier.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustPlayerAlliancePointsForCommonEnemyModifier.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5700
const char * AdjustPlayerAlliancePointsForCommonEnemyModifier::GetTypeName() { return "EFFECT_ADJUST_ALLIANCE_POINTS_FOR_COMMON_ENEMY_MODIFIER"; }

// Linux XP2 RVA 0x23a5710
void AdjustPlayerAlliancePointsForCommonEnemyModifier::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a5720
bool AdjustPlayerAlliancePointsForCommonEnemyModifier::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_AlliancePoints = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a57a0
bool AdjustPlayerAlliancePointsForCommonEnemyModifier::Apply(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeAlliancePointsForCommonEnemyModifier(m_AlliancePoints);
    return true;
}

// Linux XP2 RVA 0x23a57c0
bool AdjustPlayerAlliancePointsForCommonEnemyModifier::Remove(GameEffects::PlayerReference object) {
    object->EditDiplomacy().ChangeAlliancePointsForCommonEnemyModifier(static_cast<int>(0u - m_AlliancePoints));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>> autoregAdjustPlayerAlliancePointsForCommonEnemyModifier;
}
