#include "GameEffects/Effects/AdjustReligionAwardsEnvoy.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustReligionAwardsEnvoy.cpp.h"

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
    if (gameReligion->GetReligion(religionType) == nullptr) return false;
    gameReligion->GetReligion(religionType)->SetAwardsEnvoy(m_Enable);
    return true;
}

// Linux XP2 RVA 0x2353790
bool AdjustReligionAwardsEnvoy::Remove(GameEffects::BeliefReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustReligionAwardsEnvoy.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionAwardsEnvoy>> autoregAdjustReligionAwardsEnvoy;
}
