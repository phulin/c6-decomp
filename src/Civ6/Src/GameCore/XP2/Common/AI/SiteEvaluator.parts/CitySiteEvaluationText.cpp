#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "au/GameCore/AI/CitySiteEvaluationText.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2191fa0
AutoVariableString CitySiteEvaluation::toString() const {
    AutoVariableString text;
    text.reserve(0x40);
    text.sprintf("Condition %d, Threshold %d, Value %d, Yields: ",
        Condition, ThresholdValue, Value);
    AutoVariable::toStringVec(text, YieldValues);
    text.append("Resources: ");
    AutoVariable::toStringVec(text, ResourceValues);
    text.append("Features: ");
    AutoVariable::toStringVec(text, FeatureValues);
    text.append("Resource classes: ");
    AutoVariable::toStringVec(text, ResourceClassValues);
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2191f50
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::CitySiteEvaluation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
