#include "FixedPointT.inl"
#include "GameEffects/Effects/AdjustAllProjectsProduction.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Effects/AdjustAllProjectsProduction.cpp.h"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2344c00
const char * AdjustAllProjectsProduction::GetTypeName() { return "EFFECT_ADJUST_ALL_PROJECTS_PRODUCTION"; }

// Linux XP2 RVA 0x2344c10
void AdjustAllProjectsProduction::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2344c20
bool AdjustAllProjectsProduction::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x2344ca0
bool AdjustAllProjectsProduction::Apply(GameEffects::CityReference object) {
    for (const auto * project : GameCore::Definitions::GetProjectDefinitions()) {
        if (project)
            object->EditBuildQueue().ChangeProductionModifier(
                GameCore::ProjectTypes(project->GetCollectionIndex()), m_Amount);
    }
    return true;
}

// Linux XP2 RVA 0x2344d30
bool AdjustAllProjectsProduction::Remove(GameEffects::CityReference object) {
    for (const auto * project : GameCore::Definitions::GetProjectDefinitions()) {
        if (project)
            object->EditBuildQueue().ChangeProductionModifier(
                GameCore::ProjectTypes(project->GetCollectionIndex()),
                static_cast<int>(0u - static_cast<unsigned int>(m_Amount)));
    }
    return true;
}

} // namespace GameEffects::Effects

#include "GameEffects/IModifierEffectFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/EffectFactory.inl"
#include "GameEffects/Effects/AdjustAllProjectsProduction.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustAllProjectsProduction>> autoregAdjustAllProjectsProduction;
}
