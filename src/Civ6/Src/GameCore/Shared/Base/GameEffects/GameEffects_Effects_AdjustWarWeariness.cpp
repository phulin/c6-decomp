#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustWarWeariness.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustWarWeariness>> autoregAdjustWarWeariness;
}
