#include "c6/player_grants.hpp"
#include "c6/production.hpp"
#include "c6/unit_pillage.hpp"

#include <algorithm>

namespace c6::player_effects {

void Grants::Bind(ProjectProduction& work) {
    work.allowed = [this](Id index) { return GetSpecialAllowedProject(index); };
}

// Linux XP2 RVA 0x2b320e0
void Grants::AddSpecialAllowedProject(Id project) {
    auto& count = player.allowed_projects.at(project_index ? project_index(project) : project);
    count = static_cast<Id>(static_cast<Hash>(count) + 1);
}

// Linux XP2 RVA 0x2b32110
void Grants::RemoveSpecialAllowedProject(Id project) {
    auto& count = player.allowed_projects.at(project_index ? project_index(project) : project);
    count = static_cast<Id>(static_cast<Hash>(count) - 1);
    if (player.allowed_projects.at(project_index ? project_index(project) : project) != 0) return;
    for (Id id : player.city_order) RemoveProject(city(id), project);
}

// Linux XP2 RVA 0x2b321f0
bool Grants::GetSpecialAllowedProject(Id project) const {
    return player.allowed_projects.at(project_index ? project_index(project) : project) > 0;
}

// Linux XP2 RVA 0x285c2a0
bool Grants::JustRemoveProject(CityBuildQueue& queue, Id project) {
    bool removed = false;
    for (std::size_t i = 0; i < queue.entries.size();) {
        const auto& node = queue.entries[i];
        if (node.item.kind != ProductionKind::project || node.GetProjectType() != project) {
            ++i;
            continue;
        }
        if (i == 0) queue.JustPopFront();
        else queue.entries.erase(queue.entries.begin() + i);
        auto& effects = queue.effects;
        if (!effects.delayed_death) {
            if (report_order) report_order(queue, 3, -1);
            if (queue.entries.empty()) {
                if (effects.report) effects.report(QueueChange::cleared);
            } else if (effects.report_removed) effects.report_removed(static_cast<Id>(i));
        }
        removed = true;
        i = 0;
    }
    if (static_cast<Hash>(project) < queue.projects_q8.size()) queue.projects_q8[project] = 0;
    queue.CheckProduction();
    return removed;
}

// Linux XP2 RVA 0x285c460
bool Grants::RemoveProject(CityBuildQueue& queue, Id project) {
    const auto removed = JustRemoveProject(queue, project);
    if (removed) queue.DoNewFrontCheck();
    return removed;
}

// Linux XP2 RVA 0x2b31f80
void Grants::AddSpecialAllowedImprovement(Id improvement) {
    player.allowed_improvements.push_back(improvement);
}

// Linux XP2 RVA 0x2b31fa0
void Grants::RemoveSpecialAllowedImprovement(Id improvement) {
    auto& entries = player.allowed_improvements;
    auto match = std::ranges::find(entries, improvement);
    if (match != entries.end()) entries.erase(match);
}

// Linux XP2 RVA 0x2b32080
bool Grants::GetSpecialAllowedImprovement(Id improvement) const {
    const auto& entries = player.allowed_improvements;
    return std::ranges::find(entries, improvement) != entries.end();
}

// Linux XP2 RVA 0x24213b0
void Grants::SetModifiedGoody(Id improvement, Id hut) {
    player.hut_replacements.at(improvement) = hut;
}

// Linux XP2 RVA 0x24213e0
void Grants::RemoveModifiedGoody(Id improvement) {
    player.hut_replacements.at(improvement) = -1;
}

// Linux XP2 RVA 0x2b32220
void Grants::AddChopFeatureBehavior(Id feature, bool banned, Id yield, Id amount) {
    player.chop_behaviors.push_back({feature, banned, yield, amount});
}

// Linux XP2 RVA 0x2b32260
void Grants::RemoveChopFeatureBehavior(Id feature, bool banned, Id yield) {
    // Both equalities jump over the copy at 0x2b322e4, independently.
    std::erase_if(player.chop_behaviors, [=](const Player::Chop& entry) {
        return entry.feature == feature && (entry.ban == banned || entry.yield == yield);
    });
}

// Linux XP2 RVA 0x2b32720
void Grants::AddAdditionalPillaging(Id plunder, Id improvement, Id district, Id amount) {
    player.additional_pillage.push_back({plunder, improvement, district, amount});
}

// Linux XP2 RVA 0x2b32770
void Grants::RemoveAdditionalPillaging(Id plunder, Id improvement, Id district, Id amount) {
    auto& entries = player.additional_pillage;
    const auto match = std::ranges::find_if(entries, [=](const Player::Pillage& entry) {
        return entry.plunder == plunder && entry.improvement == improvement &&
               entry.district == district && entry.amount == amount;
    });
    if (match != entries.end()) entries.erase(match);
}

// Linux XP2 RVA 0x2b32860
std::vector<Id> Grants::GetAdditionalPillagingPlunderTypesImprovement(Id improvement) const {
    std::vector<Id> types;
    for (const auto& entry : player.additional_pillage)
        if (entry.improvement == improvement) types.push_back(entry.plunder);
    return types;
}

// Linux XP2 RVA 0x2b328f0
std::vector<Id> Grants::GetAdditionalPillagingPlunderTypesDistrict(Id district) const {
    std::vector<Id> types;
    for (const auto& entry : player.additional_pillage)
        if (entry.district == district) types.push_back(entry.plunder);
    return types;
}

// Linux XP2 RVA 0x23440a0
bool AddPlayerProjectAvailability::Initialize(const GrantArguments& args) {
    project = args.project;
    return true;
}

// Linux XP2 RVA 0x2344110
bool AddPlayerProjectAvailability::Apply(Grants& target) const {
    target.AddSpecialAllowedProject(project);
    return true;
}

// Linux XP2 RVA 0x2344130
bool AddPlayerProjectAvailability::Remove(Grants& target) const {
    target.RemoveSpecialAllowedProject(project);
    return true;
}

// Linux XP2 RVA 0x2344150
bool AddPlayerProjectAvailability::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2352170
bool AdjustPlayerValidImprovement::Initialize(const GrantArguments& args) {
    improvements.clear();
    improvements.reserve(32);
    for (Id id : args.improvements) improvements.push_back(id);
    return true;
}

// Linux XP2 RVA 0x2352240
bool AdjustPlayerValidImprovement::Apply(Grants& target) const {
    for (Id id : improvements) target.AddSpecialAllowedImprovement(id);
    return true;
}

// Linux XP2 RVA 0x23522a0
bool AdjustPlayerValidImprovement::Remove(Grants& target) const {
    for (Id id : improvements) target.RemoveSpecialAllowedImprovement(id);
    return true;
}

// Linux XP2 RVA 0x234d640
bool AdjustImprovementGoodyHut::Initialize(const GrantArguments& args) {
    improvement = args.improvement;
    hut = args.hut;
    return true;
}

// Linux XP2 RVA 0x234d6f0
bool AdjustImprovementGoodyHut::Apply(Grants& target) const {
    target.SetModifiedGoody(improvement, hut);
    return true;
}

// Linux XP2 RVA 0x234d710
bool AdjustImprovementGoodyHut::Remove(Grants& target) const {
    target.RemoveModifiedGoody(improvement);
    return true;
}

// Linux XP2 RVA 0x23d2460
bool AdjustPlayerAddChopYield::Initialize(const GrantArguments& args) {
    amount = AsInt(args.amount_q8);
    yield = args.yield;
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x23d2550
bool AdjustPlayerAddChopYield::Apply(Grants& target) const {
    target.AddChopFeatureBehavior(feature, false, yield, amount);
    return true;
}

// Linux XP2 RVA 0x23d2570
bool AdjustPlayerAddChopYield::Remove(Grants& target) const {
    target.RemoveChopFeatureBehavior(feature, false, yield);
    return true;
}

// Linux XP2 RVA 0x23d2590
bool AdjustPlayerAddChopYield::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d2740
bool AdjustPlayerBanChop::Initialize(const GrantArguments& args) {
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x23d27b0
bool AdjustPlayerBanChop::Apply(Grants& target) const {
    target.AddChopFeatureBehavior(feature, true, -1, 0);
    return true;
}

// Linux XP2 RVA 0x23d27d0
bool AdjustPlayerBanChop::Remove(Grants& target) const {
    target.RemoveChopFeatureBehavior(feature, true, -1);
    return true;
}

// Linux XP2 RVA 0x23d27f0
bool AdjustPlayerBanChop::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23ccce0
bool AdjustAdditionalPillaging::Initialize(const GrantArguments& args) {
    amount = AsInt(args.amount_q8);
    district = args.district;
    improvement = args.improvement;
    plunder = static_cast<Id>(unit_pillage::NameToPlunderType(initialization::MakeHash(args.plunder_type.c_str())));
    return true;
}

// Linux XP2 RVA 0x23cce50
bool AdjustAdditionalPillaging::Apply(Grants& target) const {
    target.AddAdditionalPillaging(plunder, improvement, district, amount);
    return true;
}

// Linux XP2 RVA 0x23cce70
bool AdjustAdditionalPillaging::Remove(Grants& target) const {
    target.RemoveAdditionalPillaging(plunder, improvement, district, amount);
    return true;
}
} // namespace c6::player_effects

#if 0 // XP2 scaffold
// GameEffects::Effects::AddPlayerProjectAvailability
// XP2 pending 0x2430ed0
c6::player_effects::AddPlayerProjectAvailability::~AddPlayerProjectAvailability() {
    /* XP2 assembly
    0x2430ed0: push   rbx
    0x2430ed1: mov    rbx,rdi
    0x2430ed4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2430ed9: mov    rdi,rbx
    0x2430edc: pop    rbx
    0x2430edd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2430ed0";
}
// XP2 pending 0x246a560
c6::player_effects::AddPlayerProjectAvailability::AddPlayerProjectAvailability() {
    /* XP2 assembly
    0x246a560: push   rbx
    0x246a561: mov    rbx,rdi
    0x246a564: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x246a569: mov    rax,QWORD PTR [rip+0x169fe20]        # 3b0a390 <vtable for GameEffects::Effects::AddPlayerProjectAvailability+0xd0778>
    0x246a570: add    rax,0x10
    0x246a574: mov    QWORD PTR [rbx],rax
    0x246a577: pop    rbx
    0x246a578: ret
    */
    throw "TODO: reconstruct 0x246a560";
}
// XP2 pending 0x2344080
const char * c6::player_effects::AddPlayerProjectAvailability::GetTypeName() {
    /* XP2 assembly
    0x2344080: lea    rax,[rip+0xb530a1]        # 2e97128 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x19f8>
    0x2344087: ret
    */
    throw "TODO: reconstruct 0x2344080";
}
// XP2 pending 0x2344090
void c6::player_effects::AddPlayerProjectAvailability::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2344090: ret
    */
    throw "TODO: reconstruct 0x2344090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdditionalPillaging
// XP2 pending 0x2437300
c6::player_effects::AdjustAdditionalPillaging::~AdjustAdditionalPillaging() {
    /* XP2 assembly
    0x2437300: push   rbx
    0x2437301: mov    rbx,rdi
    0x2437304: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437309: mov    rdi,rbx
    0x243730c: pop    rbx
    0x243730d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437300";
}
// XP2 pending 0x25e2900
c6::player_effects::AdjustAdditionalPillaging::AdjustAdditionalPillaging() {
    /* XP2 assembly
    0x25e2900: push   rbx
    0x25e2901: mov    rbx,rdi
    0x25e2904: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25e2909: mov    rax,QWORD PTR [rip+0x1527b68]        # 3b0a478 <vtable for GameEffects::Effects::AdjustAdditionalPillaging+0xb2840>
    0x25e2910: add    rax,0x10
    0x25e2914: mov    QWORD PTR [rbx],rax
    0x25e2917: pop    rbx
    0x25e2918: ret
    */
    throw "TODO: reconstruct 0x25e2900";
}
// XP2 pending 0x23cccc0
const char * c6::player_effects::AdjustAdditionalPillaging::GetTypeName() {
    /* XP2 assembly
    0x23cccc0: lea    rax,[rip+0xad5285]        # 2ea1f4c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc81c>
    0x23cccc7: ret
    */
    throw "TODO: reconstruct 0x23cccc0";
}
// XP2 pending 0x23cccd0
void c6::player_effects::AdjustAdditionalPillaging::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cccd0: ret
    */
    throw "TODO: reconstruct 0x23cccd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementGoodyHut
// XP2 pending 0x2431ea0
c6::player_effects::AdjustImprovementGoodyHut::~AdjustImprovementGoodyHut() {
    /* XP2 assembly
    0x2431ea0: push   rbx
    0x2431ea1: mov    rbx,rdi
    0x2431ea4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431ea9: mov    rdi,rbx
    0x2431eac: pop    rbx
    0x2431ead: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431ea0";
}
// XP2 pending 0x24900c0
c6::player_effects::AdjustImprovementGoodyHut::AdjustImprovementGoodyHut() {
    /* XP2 assembly
    0x24900c0: push   rbx
    0x24900c1: mov    rbx,rdi
    0x24900c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24900c9: mov    rax,QWORD PTR [rip+0x167e6d0]        # 3b0e7a0 <vtable for GameEffects::Effects::AdjustImprovementGoodyHut+0xd05d8>
    0x24900d0: add    rax,0x10
    0x24900d4: mov    QWORD PTR [rbx],rax
    0x24900d7: pop    rbx
    0x24900d8: ret
    */
    throw "TODO: reconstruct 0x24900c0";
}
// XP2 pending 0x234d620
const char * c6::player_effects::AdjustImprovementGoodyHut::GetTypeName() {
    /* XP2 assembly
    0x234d620: lea    rax,[rip+0xb4a788]        # 2e97daf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x267f>
    0x234d627: ret
    */
    throw "TODO: reconstruct 0x234d620";
}
// XP2 pending 0x234d630
void c6::player_effects::AdjustImprovementGoodyHut::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234d630: ret
    */
    throw "TODO: reconstruct 0x234d630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAddChopYield
// XP2 pending 0x2437c00
c6::player_effects::AdjustPlayerAddChopYield::~AdjustPlayerAddChopYield() {
    /* XP2 assembly
    0x2437c00: push   rbx
    0x2437c01: mov    rbx,rdi
    0x2437c04: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437c09: mov    rdi,rbx
    0x2437c0c: pop    rbx
    0x2437c0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437c00";
}
// XP2 pending 0x25f9ed0
c6::player_effects::AdjustPlayerAddChopYield::AdjustPlayerAddChopYield() {
    /* XP2 assembly
    0x25f9ed0: push   rbx
    0x25f9ed1: mov    rbx,rdi
    0x25f9ed4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f9ed9: mov    rax,QWORD PTR [rip+0x150eef0]        # 3b08dd0 <vtable for GameEffects::Effects::AdjustPlayerAddChopYield+0xae6a8>
    0x25f9ee0: add    rax,0x10
    0x25f9ee4: mov    QWORD PTR [rbx],rax
    0x25f9ee7: pop    rbx
    0x25f9ee8: ret
    */
    throw "TODO: reconstruct 0x25f9ed0";
}
// XP2 pending 0x23d2440
const char * c6::player_effects::AdjustPlayerAddChopYield::GetTypeName() {
    /* XP2 assembly
    0x23d2440: lea    rax,[rip+0xad0964]        # 2ea2dab <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd67b>
    0x23d2447: ret
    */
    throw "TODO: reconstruct 0x23d2440";
}
// XP2 pending 0x23d2450
void c6::player_effects::AdjustPlayerAddChopYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2450: ret
    */
    throw "TODO: reconstruct 0x23d2450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanChop
// XP2 pending 0x2437c60
c6::player_effects::AdjustPlayerBanChop::~AdjustPlayerBanChop() {
    /* XP2 assembly
    0x2437c60: push   rbx
    0x2437c61: mov    rbx,rdi
    0x2437c64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437c69: mov    rdi,rbx
    0x2437c6c: pop    rbx
    0x2437c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437c60";
}
// XP2 pending 0x25faed0
c6::player_effects::AdjustPlayerBanChop::AdjustPlayerBanChop() {
    /* XP2 assembly
    0x25faed0: push   rbx
    0x25faed1: mov    rbx,rdi
    0x25faed4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25faed9: mov    rax,QWORD PTR [rip+0x151d9d0]        # 3b188b0 <vtable for GameEffects::Effects::AdjustPlayerBanChop+0xbdfa8>
    0x25faee0: add    rax,0x10
    0x25faee4: mov    QWORD PTR [rbx],rax
    0x25faee7: pop    rbx
    0x25faee8: ret
    */
    throw "TODO: reconstruct 0x25faed0";
}
// XP2 pending 0x23d2720
const char * c6::player_effects::AdjustPlayerBanChop::GetTypeName() {
    /* XP2 assembly
    0x23d2720: lea    rax,[rip+0xad0710]        # 2ea2e37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd707>
    0x23d2727: ret
    */
    throw "TODO: reconstruct 0x23d2720";
}
// XP2 pending 0x23d2730
void c6::player_effects::AdjustPlayerBanChop::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d2730: ret
    */
    throw "TODO: reconstruct 0x23d2730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerValidImprovement
// XP2 pending 0x2432630
c6::player_effects::AdjustPlayerValidImprovement::~AdjustPlayerValidImprovement() {
    /* XP2 assembly
    0x2432630: push   rbx
    0x2432631: mov    rbx,rdi
    0x2432634: mov    rax,QWORD PTR [rip+0x16e4dbd]        # 3b173f8 <vtable for GameEffects::Effects::AdjustPlayerValidImprovement+0xd6eb0>
    0x243263b: add    rax,0x10
    0x243263f: mov    QWORD PTR [rbx],rax
    0x2432642: lea    rdi,[rbx+0x8]
    0x2432646: call   1e9b0e0 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x243264b: mov    rdi,rbx
    0x243264e: pop    rbx
    0x243264f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2432630";
}
// XP2 pending 0x2432660
c6::player_effects::AdjustPlayerValidImprovement::~AdjustPlayerValidImprovement() {
    /* XP2 assembly
    0x2432660: push   rbx
    0x2432661: mov    rbx,rdi
    0x2432664: call   1fa8550 <GameEffects::Effects::AdjustPlayerValidImprovement::~AdjustPlayerValidImprovement()@plt>
    0x2432669: mov    rdi,rbx
    0x243266c: pop    rbx
    0x243266d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432660";
}
// XP2 pending 0x24a37e0
c6::player_effects::AdjustPlayerValidImprovement::AdjustPlayerValidImprovement() {
    /* XP2 assembly
    0x24a37e0: push   r14
    0x24a37e2: push   rbx
    0x24a37e3: push   rax
    0x24a37e4: mov    rbx,rdi
    0x24a37e7: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24a37ec: mov    rax,QWORD PTR [rip+0x1673c05]        # 3b173f8 <vtable for GameEffects::Effects::AdjustPlayerValidImprovement+0xd6eb0>
    0x24a37f3: add    rax,0x10
    0x24a37f7: mov    QWORD PTR [rbx],rax
    0x24a37fa: lea    rdi,[rbx+0x8]
    0x24a37fe: call   1ee75b0 <Types::Vector<GameCore::ImprovementTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24a3803: add    rsp,0x8
    0x24a3807: pop    rbx
    0x24a3808: pop    r14
    0x24a380a: ret
    0x24a380b: mov    r14,rax
    0x24a380e: mov    rdi,rbx
    0x24a3811: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24a3816: mov    rdi,r14
    0x24a3819: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24a37e0";
}
// XP2 pending 0x2352150
const char * c6::player_effects::AdjustPlayerValidImprovement::GetTypeName() {
    /* XP2 assembly
    0x2352150: lea    rax,[rip+0xb46484]        # 2e985db <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2eab>
    0x2352157: ret
    */
    throw "TODO: reconstruct 0x2352150";
}
// XP2 pending 0x2352160
void c6::player_effects::AdjustPlayerValidImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352160: ret
    */
    throw "TODO: reconstruct 0x2352160";
}
#endif // XP2 scaffold
