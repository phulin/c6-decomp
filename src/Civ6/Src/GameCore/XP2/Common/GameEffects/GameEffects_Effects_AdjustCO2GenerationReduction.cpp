#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustCO2GenerationReduction.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustCO2GenerationReduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce2f0
const char * AdjustCO2GenerationReduction::GetTypeName() { return "EFFECT_ADJUST_CO2_GENERATION_REDUCTION"; }

// Linux XP2 RVA 0x23ce300
void AdjustCO2GenerationReduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ce310
bool AdjustCO2GenerationReduction::Initialize(const GameEffects::EffectParameters & parameters) {
    GameEffects::ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    const auto usage = args.GetStringValue("ResourceUsageType", "");
    m_ResourceUsageType = GameCore::Definition::Utility::NameToResourceUsageType(
        static_cast<int>(GameCore::Utilities::MakeHash(usage.c_str())));
    return true;
}

// Linux XP2 RVA 0x23ce400
bool AdjustCO2GenerationReduction::Apply(GameEffects::PlayerReference object) {
    object->ChangeCO2GenerationReduction(m_ResourceUsageType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23ce420
bool AdjustCO2GenerationReduction::Remove(GameEffects::PlayerReference object) {
    object->ChangeCO2GenerationReduction(m_ResourceUsageType, static_cast<int>(0u - m_Amount));
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustCO2GenerationReduction>> autoregAdjustCO2GenerationReduction;
}
