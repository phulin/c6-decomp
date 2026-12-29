#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustAdditionalPillaging.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustAdditionalPillaging.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cccc0
const char * AdjustAdditionalPillaging::GetTypeName() { return "EFFECT_ADJUST_ADDITIONAL_PILLAGING"; }

// Linux XP2 RVA 0x23cccd0
void AdjustAdditionalPillaging::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ccce0
bool AdjustAdditionalPillaging::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    m_DistrictType = static_cast<GameCore::DistrictTypes>(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_ImprovementType = static_cast<GameCore::ImprovementTypes>(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    const auto plunderType = args.GetStringValue("PlunderType", "");
    m_PlunderType = GameCore::Definition::Utility::NameToPlunderType(
        GameCore::Utilities::MakeHash(plunderType.c_str()));
    return true;
}

// Linux XP2 RVA 0x23cce50
bool AdjustAdditionalPillaging::Apply(GameEffects::PlayerReference object) {
    object->AddAdditionalPillaging(m_PlunderType, m_ImprovementType, m_DistrictType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cce70
bool AdjustAdditionalPillaging::Remove(GameEffects::PlayerReference object) {
    object->RemoveAdditionalPillaging(m_PlunderType, m_ImprovementType, m_DistrictType, m_Amount);
    return true;
}

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>> autoregAdjustAdditionalPillaging;
}
