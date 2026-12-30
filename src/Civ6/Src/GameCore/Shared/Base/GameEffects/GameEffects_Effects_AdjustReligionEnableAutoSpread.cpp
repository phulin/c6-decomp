#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustReligionEnableAutoSpread.h"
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
#if defined(_WIN32)
    // Windows queries avoid marking synced religion data dirty.
    const GameCore::Game::Religion& queryReligion = *religions;
    if (queryReligion.GetReligion(religionType) == nullptr) return false;
#else
    if (religions->GetReligion(religionType) == nullptr) return false;
#endif
    religions->GetReligion(religionType)->SetAutoSpreadsToNewCities(m_Enable != 0);
    return true;
}

// Linux XP2 RVA 0x2353970
bool AdjustReligionEnableAutoSpread::Remove(GameEffects::BeliefReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.h"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligionEnableAutoSpread>> autoregAdjustReligionEnableAutoSpread;
}
