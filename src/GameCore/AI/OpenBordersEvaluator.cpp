#include "GameCore/AI/OpenBordersEvaluator.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Instance.hpp"

#include "GameCore/AI/DiploActions/Functions.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"

#include <algorithm>

namespace GameCore::AI {

bool ms_bForceOpenBordersWithHuman = false;

// Linux XP2 RVA 0x208a200
GameCore::FixedPoint OpenBordersEvaluator::Cost(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_OPEN_BORDERS;
    auto value = DiploActions::GetActionCost(owner, other, diplo, action);
    value -= DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    value -= DiploActions::GetTrustValue(owner, other, diplo, action, DiploActions::ActionScaling::MINOR, true);
    return value;
}

// Linux XP2 RVA 0x208a2a0
GameCore::FixedPoint OpenBordersEvaluator::Desirability(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, const GameCore::AI::Diplomatic * diplo) {
    const auto action = GlobalAi::Get().indices.diplomacy.DIPLOACTION_OPEN_BORDERS;
    auto value = DiploActions::GetActionWorth(owner, other, diplo, action);
    value += DiploActions::GetThreatValue(owner, other, diplo, action, DiploActions::ActionScaling::MODERATE, false);
    if (ms_bForceOpenBordersWithHuman && !owner.game->IsHuman(owner.GetID()) &&
        other.game->IsHuman(other.GetID())) {
        value += 20;
        return std::max(value, FixedPoint{20});
    }

    const auto* map = Context::Globals::GetMap();
    int nearest = -1;
    if (map && owner.external_targets && owner.GetCities()) {
        for (const auto& known : owner.GetTargets().GetKnowledgeBase().GetKnownCities()) {
            if (known.GetOwner() != PlayerTypes{other.GetID()}) continue;
            for (const auto& [slot, city] : owner.GetCities()->GetList()) {
                const int distance = map->grid.GetPlotDistance(known.GetLocation(), city.GetLocation());
                if (nearest < 0 || distance < nearest) nearest = distance;
            }
        }
    }
    if (nearest > 0 && nearest < 40) value += (40 - nearest) / 2;
    if (diplo->WantsToBefriend(PlayerTypes{other.GetID()})) value += 10;
    return value;
}

// XP2 pending 0x208a570
bool OpenBordersEvaluator::IsReady(const GameCore::Player::Instance & owner, const GameCore::Player::Instance & other, bool) {
    /* XP2 assembly
    0x208a570: xor    eax,eax
    0x208a572: ret
    */
    xp2::unimplemented(0x208a570);
}

// XP2 pending 0x208a580
void OpenBordersEvaluator::TakeAction(GameCore::Player::Instance & owner, const GameCore::Player::Instance & opponent) {
    /* XP2 assembly
    0x208a580: ret
    */
    xp2::unimplemented(0x208a580);
}

// XP2 pending 0x20922b0
void OpenBordersEvaluator::PrepareAction(GameCore::Player::Instance &, const GameCore::Player::Instance &) {
    /* XP2 assembly
    0x20922b0: ret
    */
    xp2::unimplemented(0x20922b0);
}

// XP2 pending 0x20922c0
GameCore::FixedPoint OpenBordersEvaluator::EvaluateDeal(const GameCore::Player::Instance & a, const GameCore::Player::Instance & b, int & dealData, unsigned int & secondData, GameCore::AI::DealDirection direction) {
    /* XP2 assembly
    0x20922c0: push   rbx
    0x20922c1: mov    rbx,rdi
    0x20922c4: xor    esi,esi
    0x20922c6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x20922cb: mov    rax,rbx
    0x20922ce: pop    rbx
    0x20922cf: ret
    */
    xp2::unimplemented(0x20922c0);
}

} // namespace GameCore::AI
