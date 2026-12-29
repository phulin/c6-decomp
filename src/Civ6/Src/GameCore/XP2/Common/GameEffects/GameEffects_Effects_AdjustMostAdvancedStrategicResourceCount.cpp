#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Effects_AdjustMostAdvancedStrategicResourceCount.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/GetResourceDefinitions.hpp"
#include "Reconstruction/inc/GameCore/Definitions/GetTechnologyDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Goody_Hut.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Effects/AdjustMostAdvancedStrategicResourceCount.cpp.h"

// Linux XP2 RVA 0x23d2190
bool GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d1eb0
const char * AdjustMostAdvancedStrategicResourceCount::GetTypeName() { return "EFFECT_ADJUST_MOST_ADVANCED_STRATEGIC_RESOURCE_COUNT"; }

// Linux XP2 RVA 0x23d1ec0
void AdjustMostAdvancedStrategicResourceCount::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d1ed0
bool AdjustMostAdvancedStrategicResourceCount::Initialize(const GameEffects::EffectParameters & parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = args.GetNumericValue("Amount", 0).AsInt();
    return true;
}

// Linux XP2 RVA 0x23d1f50
bool AdjustMostAdvancedStrategicResourceCount::Apply(GameEffects::PlayerReference object) {
    auto bestResource = GameCore::ResourceTypes::NO_RESOURCE;
    auto bestEra = GameCore::EraTypes::NO_ERA;
    const auto & definitions = GameCore::Definitions::GetResourceDefinitions();
    for (auto * definition : definitions) {
        if (definition->GetResourceClassTypeHash() ==
            GameCore::Utilities::MakeHash("RESOURCECLASS_STRATEGIC")) {
            const auto resourceType = static_cast<GameCore::ResourceTypes>(definition->GetCollectionIndex());
            if (object->GetResources().IsResourceVisible(resourceType)) {
                const int stockpileCap = object->GetResources().GetResourceStockpileCap(resourceType);
                if (object->GetResources().GetResourceAmount(
                        resourceType, GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED, true) <
                    stockpileCap) {
                    if (bestResource != GameCore::ResourceTypes::NO_RESOURCE) {
                        GameCore::EraTypes resourceEra = GameCore::EraTypes::NO_ERA;
                        if (definition->GetPrereqTech()) {
                            const auto techIndex = definition->GetPrereqTechReference()->GetCollectionIndex();
                            const auto * technology = GameCore::Definitions::GetTechnologyDefinitions().Find(techIndex);
                            if (technology) {
                                const auto * era = technology->GetEraReference();
                                if (era) resourceEra = static_cast<GameCore::EraTypes>(era->GetEraTypeHash());
                            }
                        }
                        if (GameCore::Rules::Era::Get().GetMaxEra(bestEra, resourceEra) == resourceEra) {
                            bestResource = resourceType;
                            bestEra = resourceEra;
                        }
                    } else {
                        GameCore::EraTypes resourceEra = GameCore::EraTypes::NO_ERA;
                        if (definition->GetPrereqTech()) {
                            const auto techIndex = definition->GetPrereqTechReference()->GetCollectionIndex();
                            const auto * technology = GameCore::Definitions::GetTechnologyDefinitions().Find(techIndex);
                            if (technology) {
                                const auto * era = technology->GetEraReference();
                                if (era) resourceEra = static_cast<GameCore::EraTypes>(era->GetEraTypeHash());
                            }
                        }
                        bestResource = resourceType;
                        bestEra = resourceEra;
                    }
                }
            }
        }
    }

    if (bestResource != GameCore::ResourceTypes::NO_RESOURCE) {
        object->EditResources().ChangeResourceAmount(
            bestResource,
            GameCore::ResourceOwnershipTypes::RESOURCE_OWNERSHIP_OWNED,
            m_Amount);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x23d2180
bool AdjustMostAdvancedStrategicResourceCount::Remove(GameEffects::PlayerReference object) { return false; }

} // namespace GameEffects::Effects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_EffectFactory.parts/EffectFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, GameEffects::Factories::EffectFactory<GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount>> autoregAdjustMostAdvancedStrategicResourceCount;
}
