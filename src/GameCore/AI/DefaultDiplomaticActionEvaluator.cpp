#include "FixedPointT.inl"
#include "GameCore/AI/DefaultDiplomaticActionEvaluator.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Player/Instance.hpp"
#include "au/GameCore/AI/DefaultDiplomaticActionEvaluator.cpp.h"

namespace GameCore::AI {







// Linux XP2 RVA 0x2092370
bool DefaultDiplomaticActionEvaluator::IsReady(
    const GameCore::Player::Instance &,
    const GameCore::Player::Instance &, bool) {
    return false;
}





} // namespace GameCore::AI
