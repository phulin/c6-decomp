#include "GameEffects/Effects/AdjustReligionEnableAutoSpread.hpp"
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
#include "au/GameEffects/Effects/AdjustReligionEnableAutoSpread.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2353880
const char * AdjustReligionEnableAutoSpread::GetTypeName() { return "EFFECT_ENABLE_RELIGION_AUTO_SPREAD"; }

// Linux XP2 RVA 0x2353890
void AdjustReligionEnableAutoSpread::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23538a0
bool AdjustReligionEnableAutoSpread::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Enable = args.GetBooleanValue("Enable", false);
    return true;
}

// Linux XP2 RVA 0x2353910
bool AdjustReligionEnableAutoSpread::Apply(GameEffects::BeliefReference object) {
    auto  c6b15 = object; auto& beliefType = std::get<0>(c6b15); (void)beliefType; auto& source = std::get<1>(c6b15); (void)source;
    auto  c6b16 = source; auto& player = std::get<0>(c6b16); (void)player; auto& religionType = std::get<1>(c6b16); (void)religionType;
    (void)beliefType;
    (void)player;
    GameCore::Game::Religion* religions = &GameCore::Game::Religion::Edit();
    if (religions->GetReligion(religionType) == nullptr) return false;
    religions->GetReligion(religionType)->SetAutoSpreadsToNewCities(m_Enable != 0);
    return true;
}

// Linux XP2 RVA 0x2353970
bool AdjustReligionEnableAutoSpread::Remove(GameEffects::BeliefReference object) { return false; }

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustReligionEnableAutoSpread.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>> autoregAdjustReligionEnableAutoSpread;
}
