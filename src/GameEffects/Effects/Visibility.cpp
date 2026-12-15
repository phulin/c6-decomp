#include "GameEffects/Effects/Visibility.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23aa070
bool AllianceGrantSharedVis::Initialize(const Simulation::Requirements::Object& modifier_owner) {
    owner = modifier_owner;
    return true;
}

// Linux XP2 RVA 0x23aa0d0
bool AllianceGrantSharedVis::Apply(Simulation::Visibility::Id first, Simulation::Visibility::Id second, const GameCore::Game::DiplomaticRelations& game) {
    if (game.GetAlliesShareVisFlag()) {
        manager.AddOutgoingVisibility(first, second);
        manager.AddOutgoingVisibility(second, first);
    }
    return true;
}

// Linux XP2 RVA 0x23aa150
bool AllianceGrantSharedVis::Remove(Simulation::Visibility::Id first, Simulation::Visibility::Id second, const GameCore::Game::DiplomaticRelations& game) {
    if (game.GetAlliesShareVisFlag()) {
        manager.RemoveOutgoingVisibility(first, second);
        manager.RemoveOutgoingVisibility(second, first);
    }
    return true;
}

// Linux XP2 RVA 0x23a59c0
bool AdjustPlayerAllAlliancesProvideSharedVis::Initialize(std::optional<bool> share_vis) {
    share = share_vis.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a5a20
bool AdjustPlayerAllAlliancesProvideSharedVis::Apply(GameCore::Player::Diplomacy& player) {
    player.shared_visibility = share;
    return true;
}

// Linux XP2 RVA 0x23a5a40
bool AdjustPlayerAllAlliancesProvideSharedVis::Remove(GameCore::Player::Diplomacy& player) {
    player.shared_visibility = !share;
    return true;
}

// Linux XP2 RVA 0x23a59a0
const char* AdjustPlayerAllAlliancesProvideSharedVis::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALL_ALLIANCES_PROVIDE_SHARED_VIS"; }

// Linux XP2 RVA 0x23a59b0
void AdjustPlayerAllAlliancesProvideSharedVis::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2585ab0
void AdjustPlayerAllAlliancesProvideSharedVis::Construct() {
    /* XP2 assembly
    0x2585ab0: push   rbx
    0x2585ab1: mov    rbx,rdi
    0x2585ab4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2585ab9: mov    rax,QWORD PTR [rip+0x1599ce0]        # 3b1f7a0 <vtable for GameEffects::Effects::AdjustPlayerAllAlliancesProvideSharedVis+0xcd828>
    0x2585ac0: add    rax,0x10
    0x2585ac4: mov    QWORD PTR [rbx],rax
    0x2585ac7: pop    rbx
    0x2585ac8: ret
    */
    ::xp2::unimplemented(0x2585ab0);
}

// Linux XP2 RVA 0x23aa050
const char* AllianceGrantSharedVis::GetTypeName() { return "EFFECT_ALLIANCE_GRANT_SHARED_VIS"; }

// Linux XP2 RVA 0x23aa060
void AllianceGrantSharedVis::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2597910
void AllianceGrantSharedVis::Construct() {
    /* XP2 assembly
    0x2597910: push   rbx
    0x2597911: mov    rbx,rdi
    0x2597914: call   1f52bf0 <GameEffects::Effects::AllianceEffect::AllianceEffect()@plt>
    0x2597919: mov    rax,QWORD PTR [rip+0x1570ac0]        # 3b083e0 <vtable for GameEffects::Effects::AllianceGrantSharedVis+0xb42a8>
    0x2597920: add    rax,0x10
    0x2597924: mov    QWORD PTR [rbx],rax
    0x2597927: xorps  xmm0,xmm0
    0x259792a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x259792e: pop    rbx
    0x259792f: ret
    */
    ::xp2::unimplemented(0x2597910);
}

} // namespace GameEffects::Effects
