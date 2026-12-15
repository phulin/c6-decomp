#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/Effects/Quests.hpp"
#include "GameCore/Game/Eras.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5a90
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Initialize(Simulation::Quests::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a5b10
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Apply(GameCore::Game::Eras& world, Simulation::Quests::Id player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerAlwaysAllowedCommemorationQuestCount(player, amount);
    return true;
}

// Linux XP2 RVA 0x23a5b50
bool AdjustPlayerAlwaysAllowCommemorationQuestCount::Remove(GameCore::Game::Eras& world, Simulation::Quests::Id player) const {
    if (!world.game.game_attached) return false;
    world.ChangePlayerAlwaysAllowedCommemorationQuestCount(player, static_cast<Simulation::Quests::Id>(0u - amount));
    return true;
}

// Linux XP2 RVA 0x23a5a70
const char* AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_ALLOW_COMMEMORATION_QUEST_COUNT"; }

// Linux XP2 RVA 0x23a5a80
void AdjustPlayerAlwaysAllowCommemorationQuestCount::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2586010
void AdjustPlayerAlwaysAllowCommemorationQuestCount::Construct() {
    /* XP2 assembly
    0x2586010: push   rbx
    0x2586011: mov    rbx,rdi
    0x2586014: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2586019: mov    rax,QWORD PTR [rip+0x1586a20]        # 3b0ca40 <vtable for GameEffects::Effects::AdjustPlayerAlwaysAllowCommemorationQuestCount+0xbaa28>
    0x2586020: add    rax,0x10
    0x2586024: mov    QWORD PTR [rbx],rax
    0x2586027: pop    rbx
    0x2586028: ret
    */
    ::xp2::unimplemented(0x2586010);
}

} // namespace GameEffects::Effects
