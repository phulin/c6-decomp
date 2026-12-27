#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustAdditionalPillaging.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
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

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAdditionalPillaging.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAdditionalPillaging>> autoregAdjustAdditionalPillaging;
}
