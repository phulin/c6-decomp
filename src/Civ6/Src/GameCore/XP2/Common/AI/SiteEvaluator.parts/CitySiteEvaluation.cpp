#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "au/GameCore/AI/CitySiteEvaluation.cpp.h"

namespace GameCore::AI {
extern CitySiteConditions YIELD_TOTAL;
extern CitySiteConditions YIELD_INNER;
extern CitySiteConditions SPECIFIC_RESOURCE;
extern CitySiteConditions SPECIFIC_FEATURE;
extern CitySiteConditions RESOURCE_CLASS;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2192520
CitySiteEvaluation::CitySiteEvaluation() : ThresholdValue(0), Value(0) {
    ResourceValues.assign(Definitions::GetResourceDefinitions().GetCount(), 0);
    FeatureValues.assign(Definitions::GetFeatureDefinitions().GetCount(), 0);
    YieldValues.assign(Definitions::GetYieldDefinitions().GetCount(), 0);
    ResourceClassValues.assign(3, 0);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2192660
void CitySiteEvaluation::AddSubValue(int value, const ::String::Basic & subType) {
    if (Condition == YIELD_TOTAL || Condition == YIELD_INNER) {
        if (const auto* yield = Definitions::GetYieldDefinitions().Find(
                Utilities::MakeHash(subType.c_str())))
            YieldValues[yield->GetCollectionIndex()] += value;
        return;
    }
    if (Condition == SPECIFIC_RESOURCE) {
        if (const auto* resource = Definitions::GetResourceDefinitions().Find(
                Utilities::MakeHash(subType.c_str())))
            ResourceValues[resource->GetCollectionIndex()] += value;
        return;
    }
    if (Condition == SPECIFIC_FEATURE) {
        const auto& features = Definitions::GetFeatureDefinitions();
        const auto* matchedFeature = features.Find(Utilities::MakeHash(subType.c_str()));
        if (!matchedFeature) return;
        if (matchedFeature->IsNaturalWonder()) {
            const auto& allFeatures = Definitions::GetFeatureDefinitions();
            for (const auto& feature : allFeatures) {
                if (feature->IsNaturalWonder())
                    FeatureValues[matchedFeature->GetCollectionIndex()] += value;
            }
        } else {
            FeatureValues[matchedFeature->GetCollectionIndex()] += value;
        }
        return;
    }
    if (Condition == RESOURCE_CLASS) {
        const auto hash = Utilities::MakeHash(subType.c_str());
        if (hash == Utilities::MakeHash("RESOURCECLASS_BONUS")) ResourceClassValues[0] += value;
        else if (hash == Utilities::MakeHash("RESOURCECLASS_LUXURY")) ResourceClassValues[1] += value;
        else if (hash == Utilities::MakeHash("RESOURCECLASS_STRATEGIC")) ResourceClassValues[2] += value;
    }
}

} // namespace GameCore::AI
