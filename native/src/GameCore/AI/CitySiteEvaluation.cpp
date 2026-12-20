#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Yield.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x21131d0
void CitySiteEvaluation::Initialize(int i) {
    Condition = CitySiteConditions{i};
}

} // namespace GameCore::AI
