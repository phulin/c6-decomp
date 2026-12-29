#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Effects_AdjustReligiousSpreadStrength.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustReligiousSpreadStrength.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2353be0
const char * AdjustReligiousSpreadStrength::GetTypeName() { return "EFFECT_ADJUST_RELIGIOUS_SPREAD_STRENGTH"; }

// Linux XP2 RVA 0x2353bf0
void AdjustReligiousSpreadStrength::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2353c00
bool AdjustReligiousSpreadStrength::Initialize(const GameEffects::EffectParameters & parameters) {
    const auto& technologies = GameCore::Definitions::GetTechnologyDefinitions();
    ArgumentProcessor args(parameters);
    m_iSpreadMultiplier = args.GetNumericValue("SpreadMultiplier", 0).AsInt();
    m_eSpreadEnhancingTech = static_cast<GameCore::TechTypes>(
        args.GetDefinitionIndex("EnhancingTechType", technologies, UINT32_MAX));
    m_iTechEnabledSpreadMultiplier = args.GetNumericValue("TechEnabledSpreadMultiplier", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2353d20
bool AdjustReligiousSpreadStrength::Apply(GameEffects::BeliefReference object) {
    auto  c6b25 = object; auto& beliefType = std::get<0>(c6b25); (void)beliefType; auto& source = std::get<1>(c6b25); (void)source;
    auto  c6b26 = source; auto& player = std::get<0>(c6b26); (void)player; auto& religionType = std::get<1>(c6b26); (void)religionType;
    (void)beliefType;
    (void)religionType;
    GameCore::Context::Globals::GetPlayer(player).EditReligion().SetSpreadModifier(
        m_iSpreadMultiplier, m_eSpreadEnhancingTech, m_iTechEnabledSpreadMultiplier);
    return true;
}

// Linux XP2 RVA 0x2353d60
bool AdjustReligiousSpreadStrength::Remove(GameEffects::BeliefReference object) {
    auto  c6b27 = object; auto& beliefType = std::get<0>(c6b27); (void)beliefType; auto& source = std::get<1>(c6b27); (void)source;
    auto  c6b28 = source; auto& player = std::get<0>(c6b28); (void)player; auto& religionType = std::get<1>(c6b28); (void)religionType;
    (void)beliefType;
    (void)religionType;
    GameCore::Context::Globals::GetPlayer(player).EditReligion().SetSpreadModifier(0, GameCore::TechTypes(-1), 0);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustReligiousSpreadStrength>> autoregAdjustReligiousSpreadStrength;
}
