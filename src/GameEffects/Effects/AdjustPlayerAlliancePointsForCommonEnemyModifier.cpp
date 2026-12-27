#include "FixedPointT.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/Effects/AdjustPlayerAlliancePointsForCommonEnemyModifier.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustPlayerAlliancePointsForCommonEnemyModifier.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustPlayerAlliancePointsForCommonEnemyModifier>> autoregAdjustPlayerAlliancePointsForCommonEnemyModifier;
}
