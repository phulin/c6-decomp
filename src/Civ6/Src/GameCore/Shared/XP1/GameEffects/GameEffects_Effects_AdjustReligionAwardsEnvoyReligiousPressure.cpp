#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Effects_AdjustReligionAwardsEnvoyReligiousPressure.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a8610
const char * AdjustReligionAwardsEnvoyReligiousPressure::GetTypeName() { return "EFFECT_ENABLE_RELIGION_AWARDS_ENVOY_RELIGIOUS_PRESSURE"; }

// Linux XP2 RVA 0x23a8620
void AdjustReligionAwardsEnvoyReligiousPressure::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23a8630
bool AdjustReligionAwardsEnvoyReligiousPressure::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23a86b0
bool AdjustReligionAwardsEnvoyReligiousPressure::Apply(GameEffects::BeliefReference object) {
    auto  c6b13 = object; auto& beliefType = std::get<0>(c6b13); (void)beliefType; auto& source = std::get<1>(c6b13); (void)source;
    auto  c6b14 = source; auto& player = std::get<0>(c6b14); (void)player; auto& religionType = std::get<1>(c6b14); (void)religionType;
    (void)beliefType;
    (void)player;
    GameCore::Game::Religion * religion = &GameCore::Game::Religion::Edit();
#if defined(_WIN32)
    // Windows queries avoid marking synced religion data dirty.
    const GameCore::Game::Religion& queryReligion = *religion;
    if (queryReligion.GetReligion(religionType) == nullptr) return false;
#else
    if (religion->GetReligion(religionType) == nullptr) return false;
#endif
    religion->GetReligion(religionType)->SetAwardsEnvoyReligiousPressure(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a8710
bool AdjustReligionAwardsEnvoyReligiousPressure::Remove(GameEffects::BeliefReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoyReligiousPressure>> autoregAdjustReligionAwardsEnvoyReligiousPressure;
}
