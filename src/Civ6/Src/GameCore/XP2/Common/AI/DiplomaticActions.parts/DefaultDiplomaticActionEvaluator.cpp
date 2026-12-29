#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DefaultDiplomaticActionEvaluator.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "au/GameCore/AI/DefaultDiplomaticActionEvaluator.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x2092370
bool DefaultDiplomaticActionEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}

} // namespace GameCore::AI
