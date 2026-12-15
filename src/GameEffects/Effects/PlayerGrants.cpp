#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameEffects/Effects/PlayerGrants.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/IndexList.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

#include <algorithm>

namespace GameCore::Player {

// Linux XP2 RVA 0x2b320e0
void Instance::AddSpecialAllowedProject(ProjectTypes project) {
    auto& count = GameCore::IndexList<int>::At(allowed_projects, int(Types::GetIndex(project)), allowed_project_fallback);
    count = int(std::uint32_t(count) + 1);
}

// Linux XP2 RVA 0x2b32110
void Instance::RemoveSpecialAllowedProject(ProjectTypes project) {
    auto& count = GameCore::IndexList<int>::At(allowed_projects, int(Types::GetIndex(project)), allowed_project_fallback);
    count = int(std::uint32_t(count) - 1);
    if (GameCore::IndexList<int>::At(allowed_projects, int(Types::GetIndex(project)), allowed_project_fallback)) return;
    auto* cities = EditCities();
    if (!cities) return;
    Simulation::PlayerEffects::Grants grants{*this};
    grants.report_order = roster->player.world.city_rules.at(roster->player.owner).report_order;
    for (auto it = cities->Begin(); it != cities->End(); ++it)
        grants.RemoveProject(it->second.EditBuildQueue(), int(project));
}

// Linux XP2 RVA 0x2b321f0
bool Instance::GetSpecialAllowedProject(ProjectTypes project) const {
    return GameCore::IndexList<int>::At(allowed_projects, int(Types::GetIndex(project)), allowed_project_fallback) > 0;
}

} // namespace GameCore::Player

namespace Simulation::PlayerEffects {

void Grants::Bind(ProjectProduction& work) {
    work.allowed = [this](Id index) { return GetSpecialAllowedProject(index); };
}

void Grants::AddSpecialAllowedProject(Id project) {
    auto& count = player.allowed_projects.at(project_index ? project_index(project) : project);
    count = static_cast<Id>(static_cast<Hash>(count) + 1);
}

void Grants::RemoveSpecialAllowedProject(Id project) {
    auto& count = player.allowed_projects.at(project_index ? project_index(project) : project);
    count = static_cast<Id>(static_cast<Hash>(count) - 1);
    if (player.allowed_projects.at(project_index ? project_index(project) : project) != 0) return;
    for (Id id : player.city_order) RemoveProject(city(id), project);
}

bool Grants::GetSpecialAllowedProject(Id project) const {
    return player.allowed_projects.at(project_index ? project_index(project) : project) > 0;
}

// Linux XP2 RVA 0x285c2a0
bool Grants::JustRemoveProject(GameCore::City::BuildQueue& queue, Id project) {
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
bool Grants::RemoveProject(GameCore::City::BuildQueue& queue, Id project) {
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
    std::erase_if(player.chop_behaviors, [=](const GameCore::Player::Instance::Chop& entry) {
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
    const auto match = std::ranges::find_if(entries, [=](const GameCore::Player::Instance::Pillage& entry) {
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23440a0
bool AddPlayerProjectAvailability::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_ProjectType = GameCore::ProjectTypes(
        args.GetDefinitionIndex("ProjectType", GameCore::Definitions::GetProjectDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x2344110
bool AddPlayerProjectAvailability::Apply(PlayerReference player) {
    player->AddSpecialAllowedProject(m_ProjectType);
    return true;
}

// Linux XP2 RVA 0x2344130
bool AddPlayerProjectAvailability::Remove(PlayerReference player) {
    player->RemoveSpecialAllowedProject(m_ProjectType);
    return true;
}

// Linux XP2 RVA 0x2344150
bool AddPlayerProjectAvailability::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2352170
bool AdjustPlayerValidImprovement::Initialize(const Simulation::PlayerEffects::GrantArguments& args) {
    improvements.clear();
    improvements.reserve(32);
    for (Simulation::PlayerEffects::Id id : args.improvements) improvements.push_back(id);
    return true;
}

// Linux XP2 RVA 0x2352240
bool AdjustPlayerValidImprovement::Apply(Simulation::PlayerEffects::Grants& target) const {
    for (Simulation::PlayerEffects::Id id : improvements) target.AddSpecialAllowedImprovement(id);
    return true;
}

// Linux XP2 RVA 0x23522a0
bool AdjustPlayerValidImprovement::Remove(Simulation::PlayerEffects::Grants& target) const {
    for (Simulation::PlayerEffects::Id id : improvements) target.RemoveSpecialAllowedImprovement(id);
    return true;
}

// Linux XP2 RVA 0x234d640
bool AdjustImprovementGoodyHut::Initialize(const Simulation::PlayerEffects::GrantArguments& args) {
    improvement = args.improvement;
    hut = args.hut;
    return true;
}

// Linux XP2 RVA 0x234d6f0
bool AdjustImprovementGoodyHut::Apply(Simulation::PlayerEffects::Grants& target) const {
    target.SetModifiedGoody(improvement, hut);
    return true;
}

// Linux XP2 RVA 0x234d710
bool AdjustImprovementGoodyHut::Remove(Simulation::PlayerEffects::Grants& target) const {
    target.RemoveModifiedGoody(improvement);
    return true;
}

// Linux XP2 RVA 0x23d2460
bool AdjustPlayerAddChopYield::Initialize(const Simulation::PlayerEffects::GrantArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    yield = args.yield;
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x23d2550
bool AdjustPlayerAddChopYield::Apply(Simulation::PlayerEffects::Grants& target) const {
    target.AddChopFeatureBehavior(feature, false, yield, amount);
    return true;
}

// Linux XP2 RVA 0x23d2570
bool AdjustPlayerAddChopYield::Remove(Simulation::PlayerEffects::Grants& target) const {
    target.RemoveChopFeatureBehavior(feature, false, yield);
    return true;
}

// Linux XP2 RVA 0x23d2590
bool AdjustPlayerAddChopYield::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d2740
bool AdjustPlayerBanChop::Initialize(const Simulation::PlayerEffects::GrantArguments& args) {
    feature = args.feature;
    return true;
}

// Linux XP2 RVA 0x23d27b0
bool AdjustPlayerBanChop::Apply(Simulation::PlayerEffects::Grants& target) const {
    target.AddChopFeatureBehavior(feature, true, -1, 0);
    return true;
}

// Linux XP2 RVA 0x23d27d0
bool AdjustPlayerBanChop::Remove(Simulation::PlayerEffects::Grants& target) const {
    target.RemoveChopFeatureBehavior(feature, true, -1);
    return true;
}

// Linux XP2 RVA 0x23d27f0
bool AdjustPlayerBanChop::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23ccce0
bool AdjustAdditionalPillaging::Initialize(const Simulation::PlayerEffects::GrantArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    district = args.district;
    improvement = args.improvement;
    plunder = static_cast<Simulation::PlayerEffects::Id>(Simulation::UnitPillage::NameToPlunderType(GameCore::Utilities::MakeHash(args.plunder_type.c_str())));
    return true;
}

// Linux XP2 RVA 0x23cce50
bool AdjustAdditionalPillaging::Apply(Simulation::PlayerEffects::Grants& target) const {
    target.AddAdditionalPillaging(plunder, improvement, district, amount);
    return true;
}

// Linux XP2 RVA 0x23cce70
bool AdjustAdditionalPillaging::Remove(Simulation::PlayerEffects::Grants& target) const {
    target.RemoveAdditionalPillaging(plunder, improvement, district, amount);
    return true;
}

// Linux XP2 RVA 0x2344080
const char* AddPlayerProjectAvailability::GetTypeName() { return "EFFECT_ADD_PLAYER_PROJECT_AVAILABILITY"; }

// Linux XP2 RVA 0x2344090
void AddPlayerProjectAvailability::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23cccc0
const char* AdjustAdditionalPillaging::GetTypeName() { return "EFFECT_ADJUST_ADDITIONAL_PILLAGING"; }

// Linux XP2 RVA 0x23cccd0
void AdjustAdditionalPillaging::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e2900
void AdjustAdditionalPillaging::Construct() {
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
    ::xp2::unimplemented(0x25e2900);
}

// Linux XP2 RVA 0x234d620
const char* AdjustImprovementGoodyHut::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_GOODY_HUT"; }

// Linux XP2 RVA 0x234d630
void AdjustImprovementGoodyHut::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24900c0
void AdjustImprovementGoodyHut::Construct() {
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
    ::xp2::unimplemented(0x24900c0);
}

// Linux XP2 RVA 0x23d2440
const char* AdjustPlayerAddChopYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ADD_CHOP_YIELD"; }

// Linux XP2 RVA 0x23d2450
void AdjustPlayerAddChopYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f9ed0
void AdjustPlayerAddChopYield::Construct() {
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
    ::xp2::unimplemented(0x25f9ed0);
}

// Linux XP2 RVA 0x23d2720
const char* AdjustPlayerBanChop::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_CHOP"; }

// Linux XP2 RVA 0x23d2730
void AdjustPlayerBanChop::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25faed0
void AdjustPlayerBanChop::Construct() {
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
    ::xp2::unimplemented(0x25faed0);
}

// Linux XP2 RVA 0x2352150
const char* AdjustPlayerValidImprovement::GetTypeName() { return "EFFECT_ADJUST_PLAYER_VALID_IMPROVEMENT"; }

// Linux XP2 RVA 0x2352160
void AdjustPlayerValidImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24a37e0
void AdjustPlayerValidImprovement::Construct() {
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
    ::xp2::unimplemented(0x24a37e0);
}

} // namespace GameEffects::Effects
