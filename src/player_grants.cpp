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
    throw "TODO: reconstruct 0x2430ed0";
}
// XP2 pending 0x246a560
c6::player_effects::AddPlayerProjectAvailability::AddPlayerProjectAvailability() {
    throw "TODO: reconstruct 0x246a560";
}
// XP2 pending 0x2344080
const char * c6::player_effects::AddPlayerProjectAvailability::GetTypeName() {
    throw "TODO: reconstruct 0x2344080";
}
// XP2 pending 0x2344090
void c6::player_effects::AddPlayerProjectAvailability::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2344090";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAdditionalPillaging
// XP2 pending 0x2437300
c6::player_effects::AdjustAdditionalPillaging::~AdjustAdditionalPillaging() {
    throw "TODO: reconstruct 0x2437300";
}
// XP2 pending 0x25e2900
c6::player_effects::AdjustAdditionalPillaging::AdjustAdditionalPillaging() {
    throw "TODO: reconstruct 0x25e2900";
}
// XP2 pending 0x23cccc0
const char * c6::player_effects::AdjustAdditionalPillaging::GetTypeName() {
    throw "TODO: reconstruct 0x23cccc0";
}
// XP2 pending 0x23cccd0
void c6::player_effects::AdjustAdditionalPillaging::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23cccd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustImprovementGoodyHut
// XP2 pending 0x2431ea0
c6::player_effects::AdjustImprovementGoodyHut::~AdjustImprovementGoodyHut() {
    throw "TODO: reconstruct 0x2431ea0";
}
// XP2 pending 0x24900c0
c6::player_effects::AdjustImprovementGoodyHut::AdjustImprovementGoodyHut() {
    throw "TODO: reconstruct 0x24900c0";
}
// XP2 pending 0x234d620
const char * c6::player_effects::AdjustImprovementGoodyHut::GetTypeName() {
    throw "TODO: reconstruct 0x234d620";
}
// XP2 pending 0x234d630
void c6::player_effects::AdjustImprovementGoodyHut::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234d630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerAddChopYield
// XP2 pending 0x2437c00
c6::player_effects::AdjustPlayerAddChopYield::~AdjustPlayerAddChopYield() {
    throw "TODO: reconstruct 0x2437c00";
}
// XP2 pending 0x25f9ed0
c6::player_effects::AdjustPlayerAddChopYield::AdjustPlayerAddChopYield() {
    throw "TODO: reconstruct 0x25f9ed0";
}
// XP2 pending 0x23d2440
const char * c6::player_effects::AdjustPlayerAddChopYield::GetTypeName() {
    throw "TODO: reconstruct 0x23d2440";
}
// XP2 pending 0x23d2450
void c6::player_effects::AdjustPlayerAddChopYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d2450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerBanChop
// XP2 pending 0x2437c60
c6::player_effects::AdjustPlayerBanChop::~AdjustPlayerBanChop() {
    throw "TODO: reconstruct 0x2437c60";
}
// XP2 pending 0x25faed0
c6::player_effects::AdjustPlayerBanChop::AdjustPlayerBanChop() {
    throw "TODO: reconstruct 0x25faed0";
}
// XP2 pending 0x23d2720
const char * c6::player_effects::AdjustPlayerBanChop::GetTypeName() {
    throw "TODO: reconstruct 0x23d2720";
}
// XP2 pending 0x23d2730
void c6::player_effects::AdjustPlayerBanChop::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d2730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerValidImprovement
// XP2 pending 0x2432630
c6::player_effects::AdjustPlayerValidImprovement::~AdjustPlayerValidImprovement() {
    throw "TODO: reconstruct 0x2432630";
}
// XP2 pending 0x2432660
c6::player_effects::AdjustPlayerValidImprovement::~AdjustPlayerValidImprovement() {
    throw "TODO: reconstruct 0x2432660";
}
// XP2 pending 0x24a37e0
c6::player_effects::AdjustPlayerValidImprovement::AdjustPlayerValidImprovement() {
    throw "TODO: reconstruct 0x24a37e0";
}
// XP2 pending 0x2352150
const char * c6::player_effects::AdjustPlayerValidImprovement::GetTypeName() {
    throw "TODO: reconstruct 0x2352150";
}
// XP2 pending 0x2352160
void c6::player_effects::AdjustPlayerValidImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2352160";
}
#endif // XP2 scaffold
