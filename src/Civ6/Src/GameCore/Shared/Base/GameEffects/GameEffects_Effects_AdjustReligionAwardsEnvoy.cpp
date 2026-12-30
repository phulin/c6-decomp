#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustReligionAwardsEnvoy.h"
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

// Linux XP2 RVA 0x23536a0
const char * AdjustReligionAwardsEnvoy::GetTypeName() { return "EFFECT_ENABLE_RELIGION_AWARDS_ENVOY"; }

// Linux XP2 RVA 0x23536b0
void AdjustReligionAwardsEnvoy::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23536c0
bool AdjustReligionAwardsEnvoy::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2353730
bool AdjustReligionAwardsEnvoy::Apply(GameEffects::BeliefReference object) {
    auto  c6b11 = object; auto& beliefType = std::get<0>(c6b11); (void)beliefType; auto& source = std::get<1>(c6b11); (void)source;
    auto  c6b12 = source; auto& player = std::get<0>(c6b12); (void)player; auto& religionType = std::get<1>(c6b12); (void)religionType;
    (void)beliefType;
    (void)player;
    GameCore::Game::Religion * gameReligion = &GameCore::Game::Religion::Edit();
#if defined(_WIN32)
    // Windows queries avoid marking synced religion data dirty.
    const GameCore::Game::Religion& queryReligion = *gameReligion;
    if (queryReligion.GetReligion(religionType) == nullptr) return false;
#else
    if (gameReligion->GetReligion(religionType) == nullptr) return false;
#endif
    gameReligion->GetReligion(religionType)->SetAwardsEnvoy(m_Enable);
    return true;
}

// Linux XP2 RVA 0x2353790
bool AdjustReligionAwardsEnvoy::Remove(GameEffects::BeliefReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>> autoregAdjustReligionAwardsEnvoy;
}
