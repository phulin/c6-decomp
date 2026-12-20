#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/City/ProjectProduction.hpp"
#include "GameCore/City/Instance.hpp"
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

} // namespace Simulation::PlayerEffects

namespace GameCore::Player {

// Linux XP2 RVA 0x2b31f80
void Instance::AddSpecialAllowedImprovement(ImprovementTypes improvement) {
    allowed_improvements.push_back(int(improvement));
}

// Linux XP2 RVA 0x2b31fa0
void Instance::RemoveSpecialAllowedImprovement(ImprovementTypes improvement) {
    auto& entries = allowed_improvements;
    auto match = std::ranges::find(entries, int(improvement));
    if (match != entries.end()) entries.erase(match);
}

// Linux XP2 RVA 0x2b32080
bool Instance::GetSpecialAllowedImprovement(ImprovementTypes improvement) const {
    const auto& entries = allowed_improvements;
    return std::ranges::find(entries, int(improvement)) != entries.end();
}

// Linux XP2 RVA 0x24213b0
void Instance::SetModifiedGoody(ImprovementTypes improvement, ImprovementTypes hut) {
    hut_replacements.at(int(improvement)) = int(hut);
}

// Linux XP2 RVA 0x24213e0
void Instance::RemoveModifiedGoody(ImprovementTypes improvement) {
    hut_replacements.at(int(improvement)) = -1;
}

// Linux XP2 RVA 0x2b32350
bool Instance::IsChopBanned(int feature) const {
    return std::ranges::any_of(chop_behaviors, [feature](const Chop& row) {
        return row.feature == feature && row.ban;
    });
}

// Linux XP2 RVA 0x2b323a0
int Instance::GetChopExtraYield(int feature, int yield) const {
    for (const auto& row : chop_behaviors)
        if (row.feature == feature && row.yield == yield) return row.amount;
    return 0;
}

// Linux XP2 RVA 0x2b32980
std::vector<int> Instance::GetAdditionalPillagingAmountImprovement(int type, int kind) const {
    std::vector<int> amounts;
    for (const auto& row : additional_pillage)
        if (row.improvement == type && row.plunder == kind) amounts.push_back(row.amount);
    return amounts;
}

// Linux XP2 RVA 0x2b32a30
std::vector<int> Instance::GetAdditionalPillagingAmountDistrict(int type, int kind) const {
    std::vector<int> amounts;
    for (const auto& row : additional_pillage)
        if (row.district == type && row.plunder == kind) amounts.push_back(row.amount);
    return amounts;
}

// Linux XP2 RVA 0x2b32220
void Instance::AddChopFeatureBehavior(FeatureTypes feature, bool banned, YieldTypes yield, int amount) {
    chop_behaviors.push_back({int(feature), banned, int(yield), amount});
}

// Linux XP2 RVA 0x2b32260
void Instance::RemoveChopFeatureBehavior(FeatureTypes feature, bool banned, YieldTypes yield) {
    // Both equalities jump over the copy at 0x2b322e4, independently.
    std::erase_if(chop_behaviors, [=](const GameCore::Player::Instance::Chop& entry) {
        return entry.feature == int(feature) && (entry.ban == banned || entry.yield == int(yield));
    });
}

// Linux XP2 RVA 0x2b32720
void Instance::AddAdditionalPillaging(PlunderTypes plunder, ImprovementTypes improvement, DistrictTypes district, int amount) {
    additional_pillage.push_back({int(plunder), int(improvement), int(district), amount});
}

// Linux XP2 RVA 0x2b32770
void Instance::RemoveAdditionalPillaging(PlunderTypes plunder, ImprovementTypes improvement, DistrictTypes district, int amount) {
    auto& entries = additional_pillage;
    const auto match = std::ranges::find_if(entries, [=](const GameCore::Player::Instance::Pillage& entry) {
        return entry.plunder == int(plunder) && entry.improvement == int(improvement) &&
               entry.district == int(district) && entry.amount == amount;
    });
    if (match != entries.end()) entries.erase(match);
}

} // namespace GameCore::Player

namespace Simulation::PlayerEffects {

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
bool AdjustPlayerValidImprovement::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    ArgumentProcessor::ArgumentIndexList indices;
    const auto end = args.GetDefinitionIndices("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), indices);
    m_Improvements.clear();
    m_Improvements.reserve(indices.size());
    for (auto it = indices.begin(); it != end; ++it)
        m_Improvements.push_back(GameCore::ImprovementTypes(*it));
    return true;
}

// Linux XP2 RVA 0x2352240
bool AdjustPlayerValidImprovement::Apply(PlayerReference player) {
    (void)GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(player->GetID()));
    for (auto type : m_Improvements) player->AddSpecialAllowedImprovement(type);
    return true;
}

// Linux XP2 RVA 0x23522a0
bool AdjustPlayerValidImprovement::Remove(PlayerReference player) {
    (void)GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(player->GetID()));
    for (auto type : m_Improvements) player->RemoveSpecialAllowedImprovement(type);
    return true;
}

// Linux XP2 RVA 0x234d640
bool AdjustImprovementGoodyHut::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Improvement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    m_GoodyHutImprovement = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("GoodyHutImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234d6f0
bool AdjustImprovementGoodyHut::Apply(PlayerReference player) {
    player->SetModifiedGoody(m_Improvement, m_GoodyHutImprovement);
    return true;
}

// Linux XP2 RVA 0x234d710
bool AdjustImprovementGoodyHut::Remove(PlayerReference player) {
    player->RemoveModifiedGoody(m_Improvement);
    return true;
}

// Linux XP2 RVA 0x23d2460
bool AdjustPlayerAddChopYield::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_eYield = GameCore::YieldTypes(
        args.GetDefinitionIndex("YieldType", GameCore::Definitions::GetYieldDefinitions(), UINT32_MAX));
    m_eFeature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d2550
bool AdjustPlayerAddChopYield::Apply(PlayerReference player) {
    player->AddChopFeatureBehavior(m_eFeature, false, m_eYield, m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23d2570
bool AdjustPlayerAddChopYield::Remove(PlayerReference player) {
    player->RemoveChopFeatureBehavior(m_eFeature, false, m_eYield);
    return true;
}

// Linux XP2 RVA 0x23d2590
bool AdjustPlayerAddChopYield::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d2740
bool AdjustPlayerBanChop::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eFeature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23d27b0
bool AdjustPlayerBanChop::Apply(PlayerReference player) {
    player->AddChopFeatureBehavior(m_eFeature, true, GameCore::YieldTypes(-1), 0);
    return true;
}

// Linux XP2 RVA 0x23d27d0
bool AdjustPlayerBanChop::Remove(PlayerReference player) {
    player->RemoveChopFeatureBehavior(m_eFeature, true, GameCore::YieldTypes(-1));
    return true;
}

// Linux XP2 RVA 0x23d27f0
bool AdjustPlayerBanChop::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23ccce0
bool AdjustAdditionalPillaging::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_DistrictType = GameCore::DistrictTypes(
        args.GetDefinitionIndex("DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    m_ImprovementType = GameCore::ImprovementTypes(
        args.GetDefinitionIndex("ImprovementType", GameCore::Definitions::GetImprovementDefinitions(), UINT32_MAX));
    const auto type = args.GetStringValue("PlunderType", "");
    m_PlunderType = GameCore::PlunderTypes(Simulation::UnitPillage::NameToPlunderType(GameCore::Utilities::MakeHash(type.c_str())));
    return true;
}

// Linux XP2 RVA 0x23cce50
bool AdjustAdditionalPillaging::Apply(PlayerReference player) {
    player->AddAdditionalPillaging(m_PlunderType, m_ImprovementType, m_DistrictType, m_Amount);
    return true;
}

// Linux XP2 RVA 0x23cce70
bool AdjustAdditionalPillaging::Remove(PlayerReference player) {
    player->RemoveAdditionalPillaging(m_PlunderType, m_ImprovementType, m_DistrictType, m_Amount);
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

// Linux XP2 RVA 0x234d620
const char* AdjustImprovementGoodyHut::GetTypeName() { return "EFFECT_ADJUST_IMPROVEMENT_GOODY_HUT"; }

// Linux XP2 RVA 0x234d630
void AdjustImprovementGoodyHut::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d2440
const char* AdjustPlayerAddChopYield::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ADD_CHOP_YIELD"; }

// Linux XP2 RVA 0x23d2450
void AdjustPlayerAddChopYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d2720
const char* AdjustPlayerBanChop::GetTypeName() { return "EFFECT_ADJUST_PLAYER_BAN_CHOP"; }

// Linux XP2 RVA 0x23d2730
void AdjustPlayerBanChop::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2352150
const char* AdjustPlayerValidImprovement::GetTypeName() { return "EFFECT_ADJUST_PLAYER_VALID_IMPROVEMENT"; }

// Linux XP2 RVA 0x2352160
void AdjustPlayerValidImprovement::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
