#include "GameCore/Definitions/Functions.hpp"
#include "Types/VectorLifetime.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2192520
CitySiteEvaluation::CitySiteEvaluation() : ThresholdValue(0), Value(0) {
    ResourceValues.assign(Definitions::GetResourceDefinitions().GetCount(), 0);
    FeatureValues.assign(Definitions::GetFeatureDefinitions().GetCount(), 0);
    YieldValues.assign(Definitions::GetYieldDefinitions().GetCount(), 0);
    ResourceClassValues.assign(3, 0);
}

// Linux XP2 RVA 0x21131d0
void CitySiteEvaluation::Initialize(int i) {
    Condition = CitySiteConditions{i};
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x2192660
void CitySiteEvaluation::AddSubValue(int value, const ::String::Basic & subType) {
    // Resolve the condition indices from the active repository (0x1fc8bf5 onward).
    const auto matches = [this](const char* name) {
        return Condition == Types::GetIndex(static_cast<CitySiteConditions>(Utilities::MakeHash(name)));
    };
    const auto add = [value](int& slot) { slot = static_cast<int>(static_cast<unsigned>(slot) + value); };
    if (matches("Total Yield") || matches("Inner Ring Yield")) {
        if (const auto* row = Definitions::GetYieldDefinitions().Find(Utilities::MakeHash(subType.c_str())))
            add(YieldValues.at(row->GetCollectionIndex()));
    } else if (matches("Specific Resource")) {
        if (const auto* row = Definitions::GetResourceDefinitions().Find(Utilities::MakeHash(subType.c_str())))
            add(ResourceValues.at(row->GetCollectionIndex()));
    } else if (matches("Specific Feature")) {
        const auto& features = Definitions::GetFeatureDefinitions();
        const auto* row = features.Find(Utilities::MakeHash(subType.c_str()));
        if (!row) return;
        auto& slot = FeatureValues.at(row->GetCollectionIndex());
        if (row->IsNaturalWonder()) {
            // 0x21927ad indexes the matched feature again for every natural wonder.
            for (const auto& feature : features)
                if (feature->IsNaturalWonder()) add(slot);
        } else add(slot);
    } else if (matches("Resource Class")) {
        const auto hash = Utilities::MakeHash(subType.c_str());
        if (hash == Utilities::MakeHash("RESOURCECLASS_BONUS")) add(ResourceClassValues[0]);
        else if (hash == Utilities::MakeHash("RESOURCECLASS_LUXURY")) add(ResourceClassValues[1]);
        else if (hash == Utilities::MakeHash("RESOURCECLASS_STRATEGIC")) add(ResourceClassValues[2]);
    }
}

} // namespace GameCore::AI
