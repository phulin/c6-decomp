#include "GameEffects/Effects/Stats.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include <algorithm>
#include <stdexcept>

namespace Simulation::Stats {
namespace {

Int subtract(Int a, Int b) { return static_cast<Int>(std::int64_t{a} - b); }

} // namespace
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4c80
bool AdjustPlayerScienceVPPerTurn::Initialize(Simulation::Stats::Int value_q8) {
    amount_q8 = value_q8;
    return true;
}

// Linux XP2 RVA 0x23d4d10
bool AdjustPlayerScienceVPPerTurn::Apply(GameCore::Player::Stats& player) const {
    player.ChangeScienceVictoryPointsPerTurn(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d4d50
bool AdjustPlayerScienceVPPerTurn::Remove(GameCore::Player::Stats& player) const {
    player.ChangeScienceVictoryPointsPerTurn(Simulation::Stats::subtract(0, amount_q8));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d4c60
const char* AdjustPlayerScienceVPPerTurn::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SCIENCE_VICTORY_POINTS_PER_TURN"; }

// Linux XP2 RVA 0x23d4c70
void AdjustPlayerScienceVPPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2604150
void AdjustPlayerScienceVPPerTurn::Construct() {
    /* XP2 assembly
    0x2604150: push   rbx
    0x2604151: mov    rbx,rdi
    0x2604154: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2604159: mov    rax,QWORD PTR [rip+0x151c580]        # 3b206e0 <vtable for GameEffects::Effects::AdjustPlayerScienceVPPerTurn+0xc4cd8>
    0x2604160: add    rax,0x10
    0x2604164: mov    QWORD PTR [rbx],rax
    0x2604167: add    rbx,0x8
    0x260416b: mov    rdi,rbx
    0x260416e: pop    rbx
    0x260416f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x2604150);
}

} // namespace GameEffects::Effects
