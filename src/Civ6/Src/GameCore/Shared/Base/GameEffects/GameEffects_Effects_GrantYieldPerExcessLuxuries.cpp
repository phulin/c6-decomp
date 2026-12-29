#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_GrantYieldPerExcessLuxuries.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/GrantYieldPerExcessLuxuries.cpp.h"

// Linux XP2 RVA 0x236f070
bool GameEffects::Effects::GrantYieldPerExcessLuxuries::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ef10
const char * GrantYieldPerExcessLuxuries::GetTypeName() { return "EFFECT_GRANT_YIELD_PER_EXCESS_LUXURIES"; }

// Linux XP2 RVA 0x236ef20
void GrantYieldPerExcessLuxuries::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x236ef30
bool GrantYieldPerExcessLuxuries::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Yield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x236eff0
bool GrantYieldPerExcessLuxuries::Apply(GameEffects::CityReference object) {
    GameCore::Player::Instance & player =
        GameCore::Context::Globals::EditPlayer(object->GetOwner());
    const int amount = m_Amount * player.GetResources().CalculateExcessLuxuries();
    const int adjustedAmount = GameCore::Rules::Economic::Get().AdjustForGameSpeed(amount);
    player.GrantYield(m_Yield, FixedPointT<8u>(adjustedAmount));
    return true;
}

// Linux XP2 RVA 0x236f060
bool GrantYieldPerExcessLuxuries::Remove(GameEffects::CityReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::GrantYieldPerExcessLuxuries>> autoregGrantYieldPerExcessLuxuries;
}
