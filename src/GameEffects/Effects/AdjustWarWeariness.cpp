#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustWarWeariness.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustWarWeariness.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235c440
const char * AdjustWarWeariness::GetTypeName() { return "EFFECT_ADJUST_WAR_WEARINESS"; }

// Linux XP2 RVA 0x235c450
void AdjustWarWeariness::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x235c460
bool AdjustWarWeariness::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_bEnemy = args.GetBooleanValue("Enemy", false);
    m_bDomestic = args.GetBooleanValue("Domestic", false);
    m_bOverall = args.GetBooleanValue("Overall", false);
    m_iAmount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x235c560
bool AdjustWarWeariness::Apply(GameEffects::PlayerReference object) {
    if (m_bEnemy) object->EditDiplomacy().ChangeEnemyWarWearinessMultiplier(m_iAmount);
    else if (m_bDomestic) object->EditDiplomacy().ChangeDomesticWarWearinessMultiplier(m_iAmount);
    else if (m_bOverall) object->EditDiplomacy().ChangeOverallWarWearinessMultiplier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x235c5c0
bool AdjustWarWeariness::Remove(GameEffects::PlayerReference object) {
    if (m_bEnemy) object->EditDiplomacy().ChangeEnemyWarWearinessMultiplier(-m_iAmount);
    else if (m_bDomestic) object->EditDiplomacy().ChangeDomesticWarWearinessMultiplier(-m_iAmount);
    else if (m_bOverall) object->EditDiplomacy().ChangeOverallWarWearinessMultiplier(-m_iAmount);
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustWarWeariness.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>> autoregAdjustWarWeariness;
}
