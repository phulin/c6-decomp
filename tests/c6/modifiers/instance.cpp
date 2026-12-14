#include "c6/modifiers/instance.hpp"
#include "c6/initialization/starting_grants.hpp"

#include <stdexcept>

namespace {
using namespace c6::modifiers;
void check(bool value, const char* name) {
    if (!value) throw std::runtime_error(name);
}
}

int main() {
    using c6::initialization::MakeHash;
    ObjectPool pool;
    auto object = std::make_shared<ModifierObject>(1);
    pool.Append(object);
    EffectBindings bindings;
    std::vector<int> trace;
    auto first = [&] { trace.push_back(1); return c6::requirements::Leaf{}; };
    auto second = [&] { trace.push_back(2); return c6::requirements::Leaf{}; };
    auto set = [&] { trace.push_back(3); return Set{}; };
    bindings.requirements.leaves = {{"A", {first}}, {"A", {second}}};
    bindings.requirements.sets = {{"A", set}};
    bindings.bind_events = [&](auto&) { trace.push_back(4); };
    bindings.initialize_logging = [&] { trace.push_back(5); };
    bindings.before_load = [&](Validation& check_state) {
        check(pool.GetObjects().empty() && &check_state.owner.GetTextProvider().owner == &check_state.owner,
              "clear before validation");
        trace.push_back(6);
    };
    bindings.loaders.modifiers = [&](ModifierSystem& system) {
        check(system.GetLibrary().owner_type == MakeHash("COLLECTION_OWNER"), "library initialized");
        trace.push_back(7);
    };
    bindings.loaders.requirements = [&](auto&) { trace.push_back(8); };
    bindings.loaders.sets = [&](auto&) { trace.push_back(9); };
    bindings.after_load = [&](auto&) { trace.push_back(10); };
    Instance game(pool, std::move(bindings));
    check(trace == std::vector<int>{4, 5, 6, 7, 8, 9, 10}, "initialization order");
    const auto& view = game;
    check(&game.GetModifierSystem() == &view.GetModifierSystem(), "ModifierSystem identity");
    check(&game.GetRequirementSystem() == &view.GetRequirementSystem(), "RequirementSystem identity");
    check(&game.GetGameEventHandler() == &view.GetGameEventHandler(), "GameEventHandler identity");
    check(&game.GetMetaDataProvider() == &view.GetMetaDataProvider(), "MetaDataProvider identity");
    check(&game.GetTextProvider() == &view.GetTextProvider(), "TextProvider identity");
    check(&game.GetDatabaseUtility() == &view.GetDatabaseUtility(), "DatabaseUtility identity");
    check(&game.GetCombatProposals() == &view.GetCombatProposals(), "CombatProposals identity");
    check(&game.GetPlotYields() == &view.GetPlotYields(), "PlotYields identity");
    check(&game.GetTextProvider().owner == &game && &game.GetMetaDataProvider().owner == &game &&
          &game.GetDatabaseUtility().modifiers == &game.GetModifierSystem() &&
          &game.GetDatabaseUtility().requirements == &game.GetRequirementSystem() &&
          game.GetPlotYields().system == &game.GetModifierSystem() &&
          game.GetCombatProposals().GetCollection().empty(), "service owners");
    auto& requirements = game.GetRequirementSystem();
    const auto a = MakeHash("A");
    requirements.leaf_types[a] = {second};
    requirements.set_types[a] = {};
    requirements.leaf_types[7] = {second};
    requirements.set_types[7] = set;
    trace.clear();
    requirements.GetRequirementFactoryByType(a)->create();
    (*requirements.GetRequirementSetFactoryByType(a))();
    check(trace == std::vector<int>{1, 3}, "first static registration wins");
    check(requirements.GetRequirementFactoryByType(7) == &requirements.leaf_types.at(7) &&
          requirements.GetRequirementSetFactoryByType(7) == &requirements.set_types.at(7) &&
          !requirements.GetRequirementFactoryByType(8) &&
          !requirements.GetRequirementSetFactoryByType(8), "dynamic fallback and misses");
    trace.clear();
    pool.Append(object);
    game.Initialize();
    check(trace == std::vector<int>{5, 6, 7, 8, 9, 10}, "reinitialize with active registry");
    trace.clear();
    game.GetDatabaseUtility().Initialize({{}, [&](auto&) { trace.push_back(8); }, {}});
    check(trace == std::vector<int>{8}, "optional catalog hooks");
}

// XP2 test 0x232eed0 DatabaseUtility::GetDynamicModifiers
// XP2 test 0x23cab90 DatabaseUtility::PopulateModifierDefinitions
// XP2 test 0x23cb230 DatabaseUtility::PopulateRequirementDefinitions
// XP2 test 0x23cba70 DatabaseUtility::PopulateRequirementSetDefinitions
// XP2 test 0x23cbdc0 DatabaseUtility::CreateModifierQuery
// XP2 test 0x23cbe00 DatabaseUtility::GetModifierDefinitions
// XP2 test 0x23cbfd0 DatabaseUtility::GetModifierDefinitions
// XP2 test 0x23cc1c0 DatabaseUtility::GetModifierDefinitions
// XP2 test 0x23cc2a0 DatabaseUtility::GetModifierDefinitions
// XP2 test 0x23cc3a0 DatabaseUtility::GetModifierDefinitions
// XP2 test 0x23cc4c0 DatabaseUtility::GetAllianceModifiersSingleLevelSql
// XP2 test 0x23cc4d0 DatabaseUtility::GetAllianceModifiersSql
// XP2 test 0x23cc4e0 DatabaseUtility::GetBuildingModifiersSql
// XP2 test 0x23cc4f0 DatabaseUtility::GetCivicModifiersSql
// XP2 test 0x23cc500 DatabaseUtility::GetDistrictModifiersSql
// XP2 test 0x23cc510 DatabaseUtility::GetGameModifiersSql
// XP2 test 0x23cc520 DatabaseUtility::GetImprovementModifiersSql
// XP2 test 0x23cc530 DatabaseUtility::GetPlayerTraitModifiersSql
// XP2 test 0x23cc540 DatabaseUtility::GetProjectModifiersSql
// XP2 test 0x23cc550 DatabaseUtility::GetAgendaTraitModifiersSql
// XP2 test 0x23cc560 DatabaseUtility::GetPolicyModifiersSql
// XP2 test 0x23cc570 DatabaseUtility::GetGovernmentModifiersSql
// XP2 test 0x23cc580 DatabaseUtility::GetBeliefModifiersSql
// XP2 test 0x23cc590 DatabaseUtility::GetTechModifiersSql
// XP2 test 0x23cc5a0 DatabaseUtility::GetUnitAbilityModifiersSql
// XP2 test 0x23cc5b0 DatabaseUtility::GetUnitAbilityModifiersForUnitSql
// XP2 test 0x23cc5c0 DatabaseUtility::GetUnitPromotionModifiersSql
// XP2 test 0x23cc5d0 DatabaseUtility::GetGoodyHutSql
// XP2 test 0x23cc5e0 DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql
// XP2 test 0x23cc5f0 DatabaseUtility::GetGreatPersonIndividualActionModifiersSql
// XP2 test 0x23cc600 DatabaseUtility::GetGreatPersonIndividualActionModifiersWithTargetSql
// XP2 test 0x23cc610 DatabaseUtility::GetProjectCompletionModifiersSql
// XP2 test 0x23cc620 DatabaseUtility::GetGovernorModifiersSql
// XP2 test 0x23cc630 DatabaseUtility::GetGovernorPromotionsModifiersSql
// XP2 test 0x23cc640 DatabaseUtility::GetCommemorationModifiersSql
// XP2 test 0x23cc650 DatabaseUtility::GetComplimentModifiersSql
// XP2 test 0x23cc660 DatabaseUtility::GetCongressResolutionModifiersSql
// XP2 test 0x23cc670 DatabaseUtility::GetGreatWorkModifiersSql

// XP2 test 0x23284e0 Instance::~Instance
// XP2 test 0x2329200 Instance::GetSignals
// XP2 test 0x2329210 Instance::GetSignals

// XP2 test 0x232eac0 MetaDataProvider::GetValue
// XP2 test 0x232eb10 MetaDataProvider::GetValue
// XP2 test 0x232eb60 MetaDataProvider::GetValue
// XP2 test 0x232ebd0 MetaDataProvider::GetValue

// XP2 test 0x233b950 TextProvider::GetDescription
// XP2 test 0x233ba90 TextProvider::GetTextKeyByContext
// XP2 test 0x233bbb0 TextProvider::GetText
// XP2 test 0x233bc70 TextProvider::GetSummary
// XP2 test 0x233bd70 TextProvider::GetText
// XP2 test 0x233be20 TextProvider::GetRequirementDescription
// XP2 test 0x233bf40 TextProvider::GetRequirementTextKeyByContext
// XP2 test 0x233c060 TextProvider::GetRequirementText
// XP2 test 0x233c0d0 TextProvider::GetRequirementSummary
// XP2 test 0x233c1d0 TextProvider::GetRequirementText
// XP2 test 0x233c280 TextProvider::GetEffectDescription
// XP2 test 0x233c360 TextProvider::GetEffectDescriptionWithSource
// XP2 test 0x233c460 TextProvider::PushKnownArguments
// XP2 test 0x233c5b0 TextProvider::PushKnownArguments
// XP2 test 0x233c700 TextProvider::GetTextByContext
// XP2 test 0x233c7b0 TextProvider::GetTextByContext
// XP2 test 0x233c8d0 TextProvider::GetRequirementTextByContext
// XP2 test 0x233c980 TextProvider::GetRequirementTextByContext
