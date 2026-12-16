#include "GameEffects/Instance.hpp"
#include "GameEffects/Effects/CityFounding.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameEffects/Requirements/Plot.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameEffects/Collections/Combat.hpp"
#include "GameEffects/Collections/Roster.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Requirements/Collection.hpp"
#include "Simulation/Requirements/Factory.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "Simulation/Modifiers/AmountEffects.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameEffects/Utilities.hpp"
#include "GameEffects/Requirements/Envoy.hpp"
#include "GameEffects/Requirements/PlayerIsDifferentSecretSociety.hpp"
#include "GameEffects/Requirements/Game.hpp"
#include "GameEffects/Requirements/PlayerIsSameSecretSociety.hpp"
#include "GameEffects/Requirements/Standing.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "Serialization/GameStream.hpp"

#include <stdexcept>

namespace Simulation::Modifiers {

// Linux XP2 RVA 0x233d5b0
Validation::Validation(GameEffects::Instance& instance) : owner(instance) {}

namespace {
void RegisterRosterCollections(ModifierRegistry& registry, Events::Objects& objects) {
    auto roster = std::make_shared<Collections::Roster>();
    roster->team_objects = &objects;
    const auto bind = [&]<class Collection>() {
        const auto type = GameCore::Utilities::MakeHash(Collection::GetTypeName().data());
        if (std::ranges::any_of(registry.collections, [type](const auto& row) { return row && row->type == type; }))
            return;
        auto factory = std::make_shared<CollectionFactory>();
        factory->type = type;
        factory->create = [roster](const Object& owner) {
            // The product borrows its roster even when the caller releases the factory.
            std::shared_ptr<Collection> collection(new Collection(*roster), [roster](Collection* item) { delete item; });
            return collection->Initialize(owner) ? collection : nullptr;
        };
        registry.collections.push_back(std::move(factory));
    };
    bind.operator()<GameEffects::Collections::AllPlayers>();
    bind.operator()<GameEffects::Collections::MajorPlayers>();
    bind.operator()<GameEffects::Collections::PlayerUnits>();
    bind.operator()<GameEffects::Collections::PlayerCities>();
    bind.operator()<GameEffects::Collections::CityTrainedUnits>();
    bind.operator()<GameEffects::Collections::OwnerCity>();
}

using Query = std::unique_ptr<Database::IDatabaseQuery1>;

Database::IDatabaseConnection1* GameplayDatabase() {
    using GameCore::Context::Globals;
    return Globals::GetContext() ? Globals::GetGameplayDatabase() : nullptr;
}

std::string lookupTextKey(const char* sql, const std::string& id, const std::string& context) {
    auto* db = GameplayDatabase();
    if (!db) return {};
    Query query(db->Query(sql, -1));
    if (!query) return {};
    query->Bind(1, id.c_str(), false);
    query->Bind(2, context.c_str(), false);
    return query->Step() ? GameEffects::StringOrEmpty(query->GetText(0)) : std::string{};
}

ModifierArguments ReadArguments(Database::IDatabaseQuery1& query, const std::string& id) {
    ModifierArguments args;
    query.Bind(1, id.c_str(), false);
    while (query.Step()) {
        args.push_back({GameEffects::StringOrEmpty(query.GetText(0)), GameEffects::StringOrEmpty(query.GetText(1)),
                        GameEffects::StringOrEmpty(query.GetText(2)), GameEffects::StringOrEmpty(query.GetText(3)),
                        GameEffects::StringOrEmpty(query.GetText(4))});
    }
    query.Reset();
    return args;
}

std::uint16_t StackLimit(int value) {
    return value > 0 ? static_cast<std::uint16_t>(value) : 0;
}
} // namespace

}

namespace GameEffects {

// Linux XP2 RVA 0x232eab0
MetaDataProvider::MetaDataProvider(Instance& instance) : owner(instance) {}

// Linux XP2 RVA 0x233b940
TextProvider::TextProvider(Instance& instance) : owner(instance) {}

// Linux XP2 RVA 0x23cab80
DatabaseUtility::DatabaseUtility(ModifierSystem& m, RequirementSystem& r) : modifiers(m), requirements(r) {}

Simulation::Modifiers::UnitServices* Instance::units() const { return units_.get(); }

ObjectPool& Instance::pool() const { return pool_; }

const std::vector<Simulation::Modifiers::DynamicModifierType>& Instance::dynamicModifierTypes() const { return bindings_.modifiers.rows; }

Simulation::Diplomacy::DiplomacyEffectContext* Instance::diplomacy() const { return bindings_.diplomacy; }

// Linux XP2 RVA 0x23291c0
ModifierSystem& Instance::GetModifierSystem() { return modifiers_; }

// Linux XP2 RVA 0x23291d0
const ModifierSystem& Instance::GetModifierSystem() const { return modifiers_; }

// Linux XP2 RVA 0x23291e0
RequirementSystem& Instance::GetRequirementSystem() { return requirements_; }

// Linux XP2 RVA 0x23291f0
const RequirementSystem& Instance::GetRequirementSystem() const { return requirements_; }

// Linux XP2 RVA 0x2329220
Simulation::Modifiers::GameEventHandler& Instance::GetGameEventHandler() { return events_; }

// Linux XP2 RVA 0x2329230
const Simulation::Modifiers::GameEventHandler& Instance::GetGameEventHandler() const { return events_; }

// Linux XP2 RVA 0x2329240
MetaDataProvider& Instance::GetMetaDataProvider() { return metadata_; }

// Linux XP2 RVA 0x2329250
const MetaDataProvider& Instance::GetMetaDataProvider() const { return metadata_; }

// Linux XP2 RVA 0x2329260
TextProvider& Instance::GetTextProvider() { return text_; }

// Linux XP2 RVA 0x2329270
const TextProvider& Instance::GetTextProvider() const { return text_; }

// Linux XP2 RVA 0x2329280
DatabaseUtility& Instance::GetDatabaseUtility() { return database_; }

// Linux XP2 RVA 0x2329290
const DatabaseUtility& Instance::GetDatabaseUtility() const { return database_; }

// Linux XP2 RVA 0x23292a0
CombatProposals& Instance::GetCombatProposals() { return combat_; }

// Linux XP2 RVA 0x23292b0
const CombatProposals& Instance::GetCombatProposals() const { return combat_; }

// Linux XP2 RVA 0x23292c0
PlotYields& Instance::GetPlotYields() { return *plots_; }

// Linux XP2 RVA 0x23292d0
const PlotYields& Instance::GetPlotYields() const { return *plots_; }

const std::vector<std::shared_ptr<Simulation::Modifiers::CollectionFactory>>& Instance::collectionFactories() const {
    return bindings_.modifiers.collections;
}

// Linux XP2 RVA 0x2328d60
void DatabaseUtility::Initialize() {
    auto* db = Simulation::Modifiers::GameplayDatabase();
    if (!db) return;
    PopulateModifierDefinitions(db, modifiers);
    PopulateRequirementDefinitions(db, requirements);
    PopulateRequirementSetDefinitions(db, requirements);
}

// Linux XP2 RVA 0x23282d0
Instance::Instance(ObjectPool& pool, Simulation::Modifiers::EffectBindings bindings)
    : pool_(pool), bindings_(std::move(bindings)), modifiers_(*this), requirements_(*this),
      database_(modifiers_, requirements_), metadata_(*this), text_(*this),
      combat_(&modifiers_) {
    requirements_.Register(std::move(bindings_.requirements));
    if (auto* conditions = bindings_.plot_conditions) {
        auto& placement = conditions->terrain.world.build.game;
        if (bindings_.cities && bindings_.cities != &placement)
            throw std::invalid_argument("plot requirements and collections require the same placement");
        bindings_.cities = &placement;
        conditions->RegisterPlotYieldRequirements(requirements_);
        events_.BindMovement(conditions->unit_moved);
        events_.Listen(conditions->GetSignals().unit_moved.Subscribe(
            [conditions](GameCore::Unit::Instance* unit, const Simulation::PlotCoord& from,
                         const Simulation::PlotCoord& to) {
                if (unit) conditions->unit_moved.Emit(*unit, from, to);
            }));
    } else if (bindings_.objects) {
        auto& game = bindings_.objects->world.grants.game;
        if (game.signals) {
            auto movement = std::make_shared<Simulation::Modifiers::GameEventHandler::Movement>();
            events_.BindMovement(*movement);
            events_.Listen(game.GetSignals().unit_moved.Subscribe(
                [movement](GameCore::Unit::Instance* unit, const Simulation::PlotCoord& from,
                           const Simulation::PlotCoord& to) {
                    if (unit) movement->Emit(*unit, from, to);
                }));
        }
    }
    if (auto* cities = bindings_.cities) {
        if (!cities->plot_modifiers) cities->plot_modifiers = std::make_shared<PlotYields>(nullptr);
        plots_ = cities->plot_modifiers;
        if (plots_->system && plots_->system != &modifiers_)
            throw std::logic_error("plot yields already belong to another modifier system");
        Simulation::Modifiers::RegisterPlotYieldCollections(bindings_.modifiers, *cities);
    } else {
        plots_ = std::make_shared<PlotYields>(&modifiers_);
    }
    if (bindings_.objects)
        Simulation::Modifiers::RegisterRosterCollections(bindings_.modifiers, *bindings_.objects);
    combat_.objects = bindings_.objects;
    if (!bindings_.unit_grants && bindings_.objects) bindings_.unit_grants = &bindings_.objects->world.grants;
    Simulation::Modifiers::Collections::RegisterCombatCollections(bindings_.modifiers, GetCombatProposals());
    if (auto* grants = bindings_.unit_grants) {
        units_ = std::make_shared<Simulation::Modifiers::UnitServices>(*this, *grants);
        units_->objects = bindings_.objects;
        grants->unit_services = units_;
        for (auto& [owner, player] : grants->players)
            for (auto& unit : player.units.Native()) unit.unit_services = units_;
    }
    plots_->system = &modifiers_;
    try {
        if (bindings_.bind_events) bindings_.bind_events(events_);
        if (!bindings_.modifiers.resolve) bindings_.modifiers.resolve = requirements_.Resolver();
        Initialize();
    } catch (...) {
        plots_->system = nullptr;
        throw;
    }
}

// Linux XP2 RVA 0x2328480
void Instance::Initialize() {
    if (bindings_.initialize_logging) bindings_.initialize_logging();
    Simulation::Modifiers::Validation validation(*this);
    pool_.ClearObjects();
    if (bindings_.before_load) bindings_.before_load(validation);
    auto& registry = bindings_.modifiers;
    if (Simulation::Modifiers::GameplayDatabase()) {
        registry.rows.clear();
        for (const auto& row : database_.GetDynamicModifiers())
            registry.rows.push_back({row.CollectionTypeId, row.EffectTypeId, row.ModifierTypeId});
    }
    Simulation::Modifiers::RegisterEffects(registry, *this);
    modifiers_.Initialize(registry);
    auto registerRequirement = [this]<class T>() {
        const auto type = GameCore::Utilities::MakeHash(T::GetTypeName());
        if (!requirements_.GetRequirementFactoryByType(type))
            requirements_.leaf_types[type].create = [] { return std::make_shared<T>(); };
    };
    registerRequirement.operator()<Requirements::PlayerIsDifferentSecretSociety>();
    registerRequirement.operator()<Requirements::PlayerIsSameSecretSociety>();
    Simulation::Requirements::RegisterCombatRequirements(requirements_.library);
    Simulation::Requirements::RegisterEmergencyRequirements(requirements_.library);
    Simulation::Requirements::RegisterPlayerRequirements(requirements_.library);
    Simulation::Requirements::RegisterReligionRequirements(requirements_.library);
    Simulation::Requirements::RegisterPhysicalRequirements(requirements_.library);
    Simulation::Requirements::RegisterUnitRequirements(requirements_.library);
    Simulation::Requirements::RegisterVictoryRequirements(requirements_.library);
    Simulation::Requirements::RegisterCityHistoryRequirements(requirements_.library);
    Simulation::Requirements::RegisterCollectionRequirements(requirements_.library);
    Simulation::Requirements::RegisterGameRequirements(requirements_.library);
    Simulation::Requirements::RegisterTradeRequirements(requirements_.library);
    Simulation::Requirements::NativeRequirements<Requirements::MapHasFeature>::Register(requirements_.library);
    Simulation::Requirements::NativeRequirements<Requirements::RequirementSetIsMet,
        Requirements::PlayerHasAtLeastNumMilitaryUnits,
        Requirements::PlayerHasGivenInfluenceTokens, Requirements::PlayerIsAtPeace,
        Requirements::PlayerDeclaredWar, Requirements::PlayerHasMet,
        Requirements::PlayerIsAtPeaceWithAllMajors, Requirements::PlayerIsAtWar,
        Requirements::PlayerIsSuzerain, Requirements::PlayerIsSuzerainBonusEnabled>::Register(requirements_.library);
    const auto all = GameCore::Utilities::MakeHash(RequirementSets::TestAll::GetTypeName());
    if (!requirements_.GetRequirementSetFactoryByType(all))
        requirements_.set_types[all] = [] { return std::make_shared<RequirementSets::TestAll>(); };
    const auto any = GameCore::Utilities::MakeHash(RequirementSets::TestAny::GetTypeName());
    if (!requirements_.GetRequirementSetFactoryByType(any))
        requirements_.set_types[any] = [] { return std::make_shared<RequirementSets::TestAny>(); };
    requirements_.Initialize();
    database_.Initialize();
    if (bindings_.after_load) bindings_.after_load(validation);
}

// Linux XP2 RVA 0x232eed0
std::vector<DatabaseUtility::DynamicModifier> DatabaseUtility::GetDynamicModifiers() {
    std::vector<DynamicModifier> result;
    auto query = CreateModifierQuery(
        "SELECT ModifierTypes.Hash, CollectionTypes.Hash, EffectTypes.Hash from DynamicModifiers inner "
        "join Types as ModifierTypes on DynamicModifiers.ModifierType = ModifierTypes.Type inner join "
        "Types as CollectionTypes on DynamicModifiers.CollectionType = CollectionTypes.Type inner join "
        "Types as EffectTypes on DynamicModifiers.EffectType = EffectTypes.Type order by "
        "DynamicModifiers.rowid");
    if (!query) return result;
    while (query->Step()) {
        DynamicModifier row;
        row.ModifierTypeId = query->GetInt(0);
        row.CollectionTypeId = query->GetInt(1);
        row.EffectTypeId = query->GetInt(2);
        result.push_back(row);
    }
    return result;
}

// Linux XP2 RVA 0x23cab90
void DatabaseUtility::PopulateModifierDefinitions(Database::IDatabaseConnection1* db, ModifierSystem& system) {
    Simulation::Modifiers::Query rows(db->Query(
        "SELECT M.ModifierId, T.Hash, M.RunOnce, M.Permanent, M.NewOnly, M.Repeatable, "
        "M.OwnerRequirementSetId, M.SubjectRequirementSetId, M.OwnerStackLimit, M.SubjectStackLimit "
        "FROM Types T INNER JOIN Modifiers M ON T.Type = M.ModifierType ORDER BY T.Hash", -1));
    Simulation::Modifiers::Query arguments(db->Query(
        "SELECT Name, Value, Type, Extra, SecondExtra FROM ModifierArguments WHERE ModifierId = ?", -1));
    if (!rows || !arguments) return;
    while (rows->Step()) {
        auto id = GameEffects::StringOrEmpty(rows->GetText(0));
        const auto type = rows->GetInt(1);
        Simulation::Modifiers::ModifierFlags flags;
        flags.run_once = rows->GetBool(2);
        flags.permanent = rows->GetBool(3);
        flags.new_only = rows->GetBool(4);
        flags.repeatable = rows->GetBool(5);
        auto owner = GameEffects::StringOrEmpty(rows->GetText(6));
        auto subject = GameEffects::StringOrEmpty(rows->GetText(7));
        const auto owner_limit = rows->GetInt(8);
        const auto subject_limit = rows->GetInt(9);
        if (id.empty()) continue;

        auto args = Simulation::Modifiers::ReadArguments(*arguments, id);
        system.AddModifierDefinition(std::make_shared<SimpleModifierDefinition>(
            SimpleModifierDefinition::Create(std::move(id), type, flags, std::move(args),
                std::move(owner), std::move(subject), Simulation::Modifiers::StackLimit(owner_limit), Simulation::Modifiers::StackLimit(subject_limit))));
    }
    rows->Reset();
}

// Linux XP2 RVA 0x23cb230
void DatabaseUtility::PopulateRequirementDefinitions(Database::IDatabaseConnection1* db, RequirementSystem& system) {
    Simulation::Modifiers::Query rows(db->Query(
        "Select R.RequirementId, T.Hash, R.Inverse, R.Persistent, R.Reverse, R.Triggered, R.Impact, "
        "R.Likeliness, R.ProgressWeight from Types T inner join Requirements R on T.Type = "
        "R.RequirementType order by T.Hash", -1));
    Simulation::Modifiers::Query arguments(db->Query(
        "SELECT Name, Value, Type, Extra, SecondExtra from RequirementArguments where RequirementId = ?", -1));
    if (!rows || !arguments) return;
    std::vector<std::shared_ptr<SimpleRequirementDefinition>> loaded;
    while (rows->Step()) {
        auto id = GameEffects::StringOrEmpty(rows->GetText(0));
        const auto type = rows->GetInt(1);
        const bool inverse = rows->GetBool(2);
        const bool persistent = rows->GetBool(3);
        const bool reverse = rows->GetBool(4);
        const bool triggered = rows->GetBool(5);
        const auto impact = rows->GetInt(6);
        const auto likeliness = rows->GetInt(7);
        const auto weight = rows->GetInt(8);
        if (id.empty()) continue;

        auto args = Simulation::Modifiers::ReadArguments(*arguments, id);
        loaded.push_back(std::make_shared<SimpleRequirementDefinition>(SimpleRequirementDefinition::Create(
            std::move(id), type, impact, likeliness, weight, inverse, persistent, reverse, triggered,
            std::move(args))));
    }

    // XP2 registers equivalent definitions immediately after the first, each under its own ID.
    for (auto first = loaded.begin(); first != loaded.end(); ++first) {
        system.AddRequirementDefinition(*first);
        for (auto next = first + 1; next != loaded.end();) {
            if ((*first)->Matches(next->get())) {
                system.AddRequirementDefinition(*next);
                next = loaded.erase(next);
            } else {
                ++next;
            }
        }
    }
    rows->Reset();
}

// Linux XP2 RVA 0x23cba70
void DatabaseUtility::PopulateRequirementSetDefinitions(Database::IDatabaseConnection1* db, RequirementSystem& system) {
    Simulation::Modifiers::Query rows(db->Query(
        "Select RequirementSets.RequirementSetId, Types.Hash from Types inner join RequirementSets on "
        "Types.Type = RequirementSets.RequirementSetType order by Types.Hash", -1));
    Simulation::Modifiers::Query members(db->Query(
        "Select RequirementId from RequirementSetRequirements where RequirementSetId = ?", -1));
    if (!rows || !members) return;
    while (rows->Step()) {
        auto id = GameEffects::StringOrEmpty(rows->GetText(0));
        const auto type = rows->GetInt(1);
        if (id.empty()) continue;

        std::vector<std::string> ids;
        members->Bind(1, id.c_str(), false);
        while (members->Step()) {
            auto member = GameEffects::StringOrEmpty(members->GetText(0));
            if (!member.empty()) ids.push_back(std::move(member));
        }
        members->Reset();
        system.AddRequirementSetDefinition(std::make_shared<SimpleRequirementSetDefinition>(
            SimpleRequirementSetDefinition::Create(std::move(id), type, std::move(ids))));
    }
    rows->Reset();
}

// Linux XP2 RVA 0x23cbdc0
std::unique_ptr<Database::IDatabaseQuery1> DatabaseUtility::CreateModifierQuery(const char* sql) const {
    auto* db = Simulation::Modifiers::GameplayDatabase();
    return Simulation::Modifiers::Query(db ? db->Query(sql, -1) : nullptr);
}

// Linux XP2 RVA 0x23cbe00
bool DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1* query, DefinitionList& list) const {
    while (query && query->Step()) {
        const auto id = GameEffects::StringOrEmpty(query->GetText(0));
        if (id.empty()) continue;
        if (auto definition = modifiers.GetModifierDefinition(id))
            list.push_back(std::move(definition));
    }
    // All exits converge on xor eax,eax at 0x23cbf83, even after appending rows.
    return false;
}

// Linux XP2 RVA 0x23cbfd0
DatabaseUtility::DefinitionList DatabaseUtility::GetModifierDefinitions(Database::IDatabaseQuery1* query) const {
    DefinitionList list;
    GetModifierDefinitions(query, list);
    if (query) query->Reset();
    return list;
}

// Linux XP2 RVA 0x23cc1c0
DatabaseUtility::DefinitionList DatabaseUtility::GetModifierDefinitions(const char* sql) const {
    auto query = CreateModifierQuery(sql);
    return GetModifierDefinitions(query.get());
}

// Linux XP2 RVA 0x23cc2a0
DatabaseUtility::DefinitionList DatabaseUtility::GetModifierDefinitions(const char* sql, const char* arg) const {
    auto query = CreateModifierQuery(sql);
    if (query) query->Bind(1, arg, false);
    return GetModifierDefinitions(query.get());
}

// Linux XP2 RVA 0x23cc3a0
DatabaseUtility::DefinitionList DatabaseUtility::GetModifierDefinitions(const char* sql, const char* first,
                                                                        const char* second) const {
    auto query = CreateModifierQuery(sql);
    if (query) {
        query->Bind(1, first, false);
        query->Bind(2, second, false);
    }
    return GetModifierDefinitions(query.get());
}

// Linux XP2 RVA 0x23cc4c0
const char* DatabaseUtility::GetAllianceModifiersSingleLevelSql() {
    return "SELECT ModifierId from AllianceEffects where AllianceType = ? AND LevelRequirement = ? ORDER "
        "BY ModifierId;";
}

// Linux XP2 RVA 0x23cc4d0
const char* DatabaseUtility::GetAllianceModifiersSql() {
    return "SELECT ModifierId from AllianceEffects where AllianceType = ? AND LevelRequirement <= ? ORDER "
        "BY ModifierId;";
}

// Linux XP2 RVA 0x23cc4e0
const char* DatabaseUtility::GetBuildingModifiersSql() {
    return "SELECT ModifierId from BuildingModifiers where BuildingType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc4f0
const char* DatabaseUtility::GetCivicModifiersSql() {
    return "SELECT ModifierId from CivicModifiers where CivicType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc500
const char* DatabaseUtility::GetDistrictModifiersSql() {
    return "SELECT ModifierId from DistrictModifiers where DistrictType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc510
const char* DatabaseUtility::GetGameModifiersSql() {
    return "SELECT ModifierId from GameModifiers ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc520
const char* DatabaseUtility::GetImprovementModifiersSql() {
    return "SELECT ModifierId from ImprovementModifiers where ImprovementType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc530
const char* DatabaseUtility::GetPlayerTraitModifiersSql() {
    return "WITH RECURSIVE Leader_Tree(leaderName) AS ( \tVALUES(?) UNION \tSELECT InheritFrom FROM Leaders, "
        "Leader_Tree WHERE Leaders.LeaderType = Leader_Tree.leaderName \t) SELECT "
        "TraitModifiers.ModifierId FROM TraitModifiers LEFT JOIN LeaderTraits ON LeaderTraits.TraitType "
        "= TraitModifiers.TraitType LEFT JOIN CivilizationTraits ON CivilizationTraits.TraitType = "
        "TraitModifiers.TraitType WHERE LeaderTraits.LeaderType IN Leader_Tree OR "
        "CivilizationTraits.CivilizationType = ? ORDER BY TraitModifiers.ModifierId";
}

// Linux XP2 RVA 0x23cc540
const char* DatabaseUtility::GetProjectModifiersSql() {
    return "SELECT ModifierId from ProjectCompletionModifiers where ProjectType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc550
const char* DatabaseUtility::GetAgendaTraitModifiersSql() {
    return "SELECT TraitModifiers.ModifierId FROM TraitModifiers LEFT JOIN AgendaTraits ON "
        "AgendaTraits.TraitType = TraitModifiers.TraitType WHERE AgendaTraits.AgendaType = ? ORDER BY "
        "TraitModifiers.ModifierId";
}

// Linux XP2 RVA 0x23cc560
const char* DatabaseUtility::GetPolicyModifiersSql() {
    return "SELECT ModifierId from PolicyModifiers where PolicyType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc570
const char* DatabaseUtility::GetGovernmentModifiersSql() {
    return "SELECT ModifierId from GovernmentModifiers where GovernmentType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc580
const char* DatabaseUtility::GetBeliefModifiersSql() {
    return "SELECT ModifierId from BeliefModifiers where BeliefType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc590
const char* DatabaseUtility::GetTechModifiersSql() {
    return "SELECT ModifierId from TechnologyModifiers where TechnologyType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc5a0
const char* DatabaseUtility::GetUnitAbilityModifiersSql() {
    return "SELECT ModifierId from UnitAbilityModifiers where UnitAbilityType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc5b0
const char* DatabaseUtility::GetUnitAbilityModifiersForUnitSql() {
    return "SELECT ModifierId FROM UnitAbilityModifiers Mods INNER JOIN UnitAbilities Abilities ON "
        "Abilities.UnitAbilityType = Mods.UnitAbilityType INNER JOIN TypeTags AbilityTags ON "
        "Abilities.UnitAbilityType = AbilityTags.Type WHERE Abilities.Inactive = 0 AND AbilityTags.Tag "
        "IN ( SELECT Tag FROM TypeTags UnitTags WHERE UnitTags.Type = ? );";
}

// Linux XP2 RVA 0x23cc5c0
const char* DatabaseUtility::GetUnitPromotionModifiersSql() {
    return "SELECT ModifierId from UnitPromotionModifiers where UnitPromotionType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc5d0
const char* DatabaseUtility::GetGoodyHutSql() {
    return "SELECT ModifierId from GoodyHutSubTypes where SubTypeGoodyHut = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc5e0
const char* DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql() {
    return "SELECT ModifierId from GreatPersonIndividualBirthModifiers where GreatPersonIndividualType = ? "
        "ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc5f0
const char* DatabaseUtility::GetGreatPersonIndividualActionModifiersSql() {
    return "SELECT ModifierId from GreatPersonIndividualActionModifiers where GreatPersonIndividualType = "
        "? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc600
const char* DatabaseUtility::GetGreatPersonIndividualActionModifiersWithTargetSql() {
    return "SELECT ModifierId, AttachmentTargetType from GreatPersonIndividualActionModifiers where "
        "GreatPersonIndividualType = ? AND AttachmentTargetType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc610
const char* DatabaseUtility::GetProjectCompletionModifiersSql() {
    return "SELECT ModifierId from ProjectCompletionModifiers where ProjectType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc620
const char* DatabaseUtility::GetGovernorModifiersSql() {
    return "SELECT ModifierId FROM GovernorPromotionModifiers gpm inner join GovernorPromotions gp on "
        "gpm.GovernorPromotionType = gp.GovernorPromotionType inner join GovernorPromotionSets gps on "
        "gp.GovernorPromotionType = gps.GovernorPromotion where gps.GovernorType = ? and gp.BaseAbility "
        "= 1";
}

// Linux XP2 RVA 0x23cc630
const char* DatabaseUtility::GetGovernorPromotionsModifiersSql() {
    return "SELECT ModifierId from GovernorPromotionModifiers where GovernorPromotionType = ? ORDER BY "
        "ModifierId;";
}

// Linux XP2 RVA 0x23cc640
const char* DatabaseUtility::GetCommemorationModifiersSql() {
    return "SELECT ModifierId from CommemorationModifiers where CommemorationType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc650
const char* DatabaseUtility::GetComplimentModifiersSql() {
    return "SELECT ModifierId from ComplimentModifiers where CommemorationType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23cc660
const char* DatabaseUtility::GetCongressResolutionModifiersSql() {
    return "SELECT ModifierId from ResolutionEffects where ResolutionType = ? AND WhichEffect = ? ORDER BY "
        "ModifierId;";
}

// Linux XP2 RVA 0x23cc670
const char* DatabaseUtility::GetGreatWorkModifiersSql() {
    return "SELECT ModifierId from GreatWorkModifiers where GreatWorkType = ? ORDER BY ModifierId;";
}

// Linux XP2 RVA 0x23284e0
Instance::~Instance() {
    modifiers_.DisableAllModifiers();
    combat_.ForgetAllCombat();
    if (bindings_.cities) plots_->RemoveAllPlotYields(*bindings_.cities);
    modifiers_.ClearAllModifiers();
    modifiers_.ClearAllModifierDefinitions();
    requirements_.ClearAllRequirementSetDefinitions();
    requirements_.ClearAllRequirementDefinitions();
    pool_.ClearObjects();
    plots_->system = nullptr;
}

namespace {
GameCore::Game::Signals& CurrentGameSignals() {
    using GameCore::Context::Globals;
    auto* active = Globals::GetGame();
    auto* components = active ? active->components : nullptr;
    if (components && components->state) {
        auto& game = components->state->game;
        if (game.signals) return game.GetSignals();
    } else if (auto* context = Globals::GetContext(); components && context) {
        // Standalone initializers borrow a registry instead of owning its GameState.
        auto& game = context->GetStream().game;
        if (game.components == components && game.signals) return game.GetSignals();
    }
    throw std::logic_error("game effects require active game signals");
}
} // namespace

// Linux XP2 RVA 0x2329200
GameCore::Game::Signals& Instance::GetSignals() { return CurrentGameSignals(); }

// Linux XP2 RVA 0x2329210
const GameCore::Game::Signals& Instance::GetSignals() const { return CurrentGameSignals(); }

// XP2 pending 0x232eac0
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, GameCore::FixedPoint & value) {
    /* XP2 assembly
    0x232eac0: push   rbx
    0x232eac1: sub    rsp,0x10
    0x232eac5: mov    rdi,QWORD PTR [rsi]
    0x232eac8: mov    rax,QWORD PTR [rdi]
    0x232eacb: mov    rbx,QWORD PTR [rax+0x98]
    0x232ead2: xorps  xmm0,xmm0
    0x232ead5: movaps XMMWORD PTR [rsp],xmm0
    0x232ead9: mov    rax,rsp
    0x232eadc: mov    rsi,rdx
    0x232eadf: mov    rdx,rax
    0x232eae2: call   rbx
    0x232eae4: mov    ebx,eax
    0x232eae6: mov    rdi,rsp
    0x232eae9: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eaee: mov    eax,ebx
    0x232eaf0: add    rsp,0x10
    0x232eaf4: pop    rbx
    0x232eaf5: ret
    0x232eaf6: mov    rbx,rax
    0x232eaf9: mov    rdi,rsp
    0x232eafc: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eb01: mov    rdi,rbx
    0x232eb04: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x232eac0);
}

// XP2 pending 0x232eb10
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, std::string & value) {
    /* XP2 assembly
    0x232eb10: push   rbx
    0x232eb11: sub    rsp,0x10
    0x232eb15: mov    rdi,QWORD PTR [rsi]
    0x232eb18: mov    rax,QWORD PTR [rdi]
    0x232eb1b: mov    rbx,QWORD PTR [rax+0xa0]
    0x232eb22: xorps  xmm0,xmm0
    0x232eb25: movaps XMMWORD PTR [rsp],xmm0
    0x232eb29: mov    rax,rsp
    0x232eb2c: mov    rsi,rdx
    0x232eb2f: mov    rdx,rax
    0x232eb32: call   rbx
    0x232eb34: mov    ebx,eax
    0x232eb36: mov    rdi,rsp
    0x232eb39: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eb3e: mov    eax,ebx
    0x232eb40: add    rsp,0x10
    0x232eb44: pop    rbx
    0x232eb45: ret
    0x232eb46: mov    rbx,rax
    0x232eb49: mov    rdi,rsp
    0x232eb4c: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eb51: mov    rdi,rbx
    0x232eb54: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x232eb10);
}

// XP2 pending 0x232eb60
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value) {
    /* XP2 assembly
    0x232eb60: push   rbx
    0x232eb61: sub    rsp,0x10
    0x232eb65: mov    rdi,QWORD PTR [rsi]
    0x232eb68: mov    rax,QWORD PTR [rdi]
    0x232eb6b: mov    rbx,QWORD PTR [rax+0x98]
    0x232eb72: mov    rax,QWORD PTR [rcx]
    0x232eb75: mov    QWORD PTR [rsp],rax
    0x232eb79: mov    rax,QWORD PTR [rcx+0x8]
    0x232eb7d: mov    QWORD PTR [rsp+0x8],rax
    0x232eb82: test   rax,rax
    0x232eb85: je     232eb90
    0x232eb87: lock add QWORD PTR [rax+0x8],0x1
    0x232eb90: mov    rax,rsp
    0x232eb93: mov    rsi,rdx
    0x232eb96: mov    rdx,rax
    0x232eb99: mov    rcx,r8
    0x232eb9c: call   rbx
    0x232eb9e: mov    ebx,eax
    0x232eba0: mov    rdi,rsp
    0x232eba3: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232eba8: mov    eax,ebx
    0x232ebaa: add    rsp,0x10
    0x232ebae: pop    rbx
    0x232ebaf: ret
    0x232ebb0: mov    rbx,rax
    0x232ebb3: mov    rdi,rsp
    0x232ebb6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232ebbb: mov    rdi,rbx
    0x232ebbe: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x232eb60);
}

// XP2 pending 0x232ebd0
bool MetaDataProvider::GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, const GameEffects::ModifierObjectReference & subject, std::string & value) {
    /* XP2 assembly
    0x232ebd0: push   rbx
    0x232ebd1: sub    rsp,0x10
    0x232ebd5: mov    rdi,QWORD PTR [rsi]
    0x232ebd8: mov    rax,QWORD PTR [rdi]
    0x232ebdb: mov    rbx,QWORD PTR [rax+0xa0]
    0x232ebe2: mov    rax,QWORD PTR [rcx]
    0x232ebe5: mov    QWORD PTR [rsp],rax
    0x232ebe9: mov    rax,QWORD PTR [rcx+0x8]
    0x232ebed: mov    QWORD PTR [rsp+0x8],rax
    0x232ebf2: test   rax,rax
    0x232ebf5: je     232ec00
    0x232ebf7: lock add QWORD PTR [rax+0x8],0x1
    0x232ec00: mov    rax,rsp
    0x232ec03: mov    rsi,rdx
    0x232ec06: mov    rdx,rax
    0x232ec09: mov    rcx,r8
    0x232ec0c: call   rbx
    0x232ec0e: mov    ebx,eax
    0x232ec10: mov    rdi,rsp
    0x232ec13: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232ec18: mov    eax,ebx
    0x232ec1a: add    rsp,0x10
    0x232ec1e: pop    rbx
    0x232ec1f: ret
    0x232ec20: mov    rbx,rax
    0x232ec23: mov    rdi,rsp
    0x232ec26: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x232ec2b: mov    rdi,rbx
    0x232ec2e: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x232ebd0);
}

// XP2 pending 0x233b950
GameEffects::LocalizedString TextProvider::GetDescription(GameEffects::ModifierReference modifier) const {
    /* XP2 assembly
    0x233b950: push   r15
    0x233b952: push   r14
    0x233b954: push   r12
    0x233b956: push   rbx
    0x233b957: sub    rsp,0x68
    0x233b95b: mov    r12,rdx
    0x233b95e: mov    r14,rsi
    0x233b961: mov    r15,rdi
    0x233b964: mov    rdi,QWORD PTR [r12]
    0x233b968: mov    rax,QWORD PTR [rdi]
    0x233b96b: call   QWORD PTR [rax+0x20]
    0x233b96e: mov    rdi,QWORD PTR [rax]
    0x233b971: mov    rax,QWORD PTR [rdi]
    0x233b974: call   QWORD PTR [rax+0x10]
    0x233b977: lea    rdi,[rsp+0x38]
    0x233b97c: mov    rsi,rax
    0x233b97f: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233b984: xorps  xmm0,xmm0
    0x233b987: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x233b98c: mov    QWORD PTR [rsp+0x30],0x0
    0x233b995: lea    rbx,[rip+0xbd3128]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x233b99c: mov    rdi,rbx
    0x233b99f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233b9a4: lea    rdi,[rsp+0x20]
    0x233b9a9: mov    rsi,rbx
    0x233b9ac: mov    rdx,rax
    0x233b9af: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233b9b4: lea    rdi,[rsp+0x50]
    0x233b9b9: lea    rdx,[rsp+0x38]
    0x233b9be: lea    rcx,[rsp+0x20]
    0x233b9c3: call   1f29960 <GameEffects::TextProvider::GetTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233b9c8: lea    rdi,[rsp+0x20]
    0x233b9cd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233b9d2: lea    rdi,[rsp+0x38]
    0x233b9d7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233b9dc: mov    rax,QWORD PTR [r12]
    0x233b9e0: mov    QWORD PTR [rsp],rax
    0x233b9e4: mov    rax,QWORD PTR [r12+0x8]
    0x233b9e9: mov    QWORD PTR [rsp+0x8],rax
    0x233b9ee: test   rax,rax
    0x233b9f1: je     233b9fc
    0x233b9f3: lock add QWORD PTR [rax+0x8],0x1
    0x233b9fc: xorps  xmm0,xmm0
    0x233b9ff: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233ba04: mov    rdx,rsp
    0x233ba07: lea    rcx,[rsp+0x50]
    0x233ba0c: lea    r8,[rsp+0x10]
    0x233ba11: mov    rdi,r15
    0x233ba14: mov    rsi,r14
    0x233ba17: call   1fb28b0 <GameEffects::TextProvider::GetText(std::__1::shared_ptr<GameEffects::IModifier>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x233ba1c: lea    rdi,[rsp+0x10]
    0x233ba21: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233ba26: mov    rdi,rsp
    0x233ba29: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233ba2e: lea    rdi,[rsp+0x50]
    0x233ba33: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ba38: mov    rax,r15
    0x233ba3b: add    rsp,0x68
    0x233ba3f: pop    rbx
    0x233ba40: pop    r12
    0x233ba42: pop    r14
    0x233ba44: pop    r15
    0x233ba46: ret
    0x233ba47: mov    rbx,rax
    0x233ba4a: lea    rdi,[rsp+0x10]
    0x233ba4f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233ba54: mov    rdi,rsp
    0x233ba57: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233ba5c: lea    rdi,[rsp+0x50]
    0x233ba61: jmp    233ba7a
    0x233ba63: mov    rbx,rax
    0x233ba66: lea    rdi,[rsp+0x20]
    0x233ba6b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ba70: jmp    233ba75
    0x233ba72: mov    rbx,rax
    0x233ba75: lea    rdi,[rsp+0x38]
    0x233ba7a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ba7f: mov    rdi,rbx
    0x233ba82: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233b950);
}

// Linux XP2 RVA 0x233ba90
std::string TextProvider::GetTextKeyByContext(std::string id, const std::string& context) const {
    return Simulation::Modifiers::lookupTextKey("SELECT Text from ModifierStrings where ModifierId = ? and Context = ? LIMIT 1",
                         id, context);
}

// XP2 pending 0x233bbb0
GameEffects::LocalizedString TextProvider::GetText(GameEffects::ModifierReference modifier, const std::string & key, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x233bbb0: push   r15
    0x233bbb2: push   r14
    0x233bbb4: push   r12
    0x233bbb6: push   rbx
    0x233bbb7: sub    rsp,0x18
    0x233bbbb: mov    r14,r8
    0x233bbbe: mov    rbx,rdx
    0x233bbc1: mov    r15,rdi
    0x233bbc4: test   BYTE PTR [rcx],0x1
    0x233bbc7: lea    rsi,[rcx+0x1]
    0x233bbcb: cmovne rsi,QWORD PTR [rcx+0x10]
    0x233bbd0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x233bbd5: mov    rdi,QWORD PTR [rbx]
    0x233bbd8: mov    rax,QWORD PTR [rdi]
    0x233bbdb: call   QWORD PTR [rax+0x20]
    0x233bbde: mov    r12,rax
    0x233bbe1: mov    rdi,QWORD PTR [rbx]
    0x233bbe4: mov    rax,QWORD PTR [rdi]
    0x233bbe7: call   QWORD PTR [rax+0x28]
    0x233bbea: mov    rsi,r12
    0x233bbed: mov    rdx,r15
    0x233bbf0: mov    rcx,rax
    0x233bbf3: call   1e9a210 <GameEffects::TextProvider::PushKnownArguments(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, Localization::String&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233bbf8: mov    rdi,QWORD PTR [rbx]
    0x233bbfb: mov    rax,QWORD PTR [rdi]
    0x233bbfe: mov    rax,QWORD PTR [rax+0x90]
    0x233bc05: mov    rcx,QWORD PTR [r14]
    0x233bc08: mov    QWORD PTR [rsp+0x8],rcx
    0x233bc0d: mov    rcx,QWORD PTR [r14+0x8]
    0x233bc11: mov    QWORD PTR [rsp+0x10],rcx
    0x233bc16: test   rcx,rcx
    0x233bc19: je     233bc24
    0x233bc1b: lock add QWORD PTR [rcx+0x8],0x1
    0x233bc24: lea    rdx,[rsp+0x8]
    0x233bc29: mov    rsi,r15
    0x233bc2c: call   rax
    0x233bc2e: lea    rdi,[rsp+0x8]
    0x233bc33: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233bc38: mov    rax,r15
    0x233bc3b: add    rsp,0x18
    0x233bc3f: pop    rbx
    0x233bc40: pop    r12
    0x233bc42: pop    r14
    0x233bc44: pop    r15
    0x233bc46: ret
    0x233bc47: mov    rbx,rax
    0x233bc4a: lea    rdi,[rsp+0x8]
    0x233bc4f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233bc54: jmp    233bc59
    0x233bc56: mov    rbx,rax
    0x233bc59: mov    rdi,r15
    0x233bc5c: call   1e2f960 <Localization::String::~String()@plt>
    0x233bc61: mov    rdi,rbx
    0x233bc64: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233bbb0);
}

// XP2 pending 0x233bc70
GameEffects::LocalizedString TextProvider::GetSummary(GameEffects::ModifierId modifierId) const {
    /* XP2 assembly
    0x233bc70: push   r15
    0x233bc72: push   r14
    0x233bc74: push   r12
    0x233bc76: push   rbx
    0x233bc77: sub    rsp,0x68
    0x233bc7b: mov    r12,rdx
    0x233bc7e: mov    r14,rsi
    0x233bc81: mov    r15,rdi
    0x233bc84: lea    rdi,[rsp+0x38]
    0x233bc89: mov    rsi,r12
    0x233bc8c: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233bc91: xorps  xmm0,xmm0
    0x233bc94: movaps XMMWORD PTR [rsp],xmm0
    0x233bc98: mov    QWORD PTR [rsp+0x10],0x0
    0x233bca1: lea    rbx,[rip+0xbd2ec1]        # 2f0eb69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x279>
    0x233bca8: mov    rdi,rbx
    0x233bcab: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233bcb0: mov    rdi,rsp
    0x233bcb3: mov    rsi,rbx
    0x233bcb6: mov    rdx,rax
    0x233bcb9: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233bcbe: lea    rdi,[rsp+0x50]
    0x233bcc3: lea    rdx,[rsp+0x38]
    0x233bcc8: mov    rcx,rsp
    0x233bccb: call   1f29960 <GameEffects::TextProvider::GetTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233bcd0: mov    rdi,rsp
    0x233bcd3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bcd8: lea    rdi,[rsp+0x38]
    0x233bcdd: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bce2: lea    rdi,[rsp+0x20]
    0x233bce7: mov    rsi,r12
    0x233bcea: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233bcef: lea    rdx,[rsp+0x20]
    0x233bcf4: lea    rcx,[rsp+0x50]
    0x233bcf9: mov    rdi,r15
    0x233bcfc: mov    rsi,r14
    0x233bcff: call   1e6de60 <GameEffects::TextProvider::GetText(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233bd04: lea    rdi,[rsp+0x20]
    0x233bd09: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bd0e: lea    rdi,[rsp+0x50]
    0x233bd13: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bd18: mov    rax,r15
    0x233bd1b: add    rsp,0x68
    0x233bd1f: pop    rbx
    0x233bd20: pop    r12
    0x233bd22: pop    r14
    0x233bd24: pop    r15
    0x233bd26: ret
    0x233bd27: mov    rbx,rax
    0x233bd2a: lea    rdi,[rsp+0x20]
    0x233bd2f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bd34: jmp    233bd39
    0x233bd36: mov    rbx,rax
    0x233bd39: lea    rdi,[rsp+0x50]
    0x233bd3e: jmp    233bd55
    0x233bd40: mov    rbx,rax
    0x233bd43: mov    rdi,rsp
    0x233bd46: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bd4b: jmp    233bd50
    0x233bd4d: mov    rbx,rax
    0x233bd50: lea    rdi,[rsp+0x38]
    0x233bd55: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bd5a: mov    rdi,rbx
    0x233bd5d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233bc70);
}

// XP2 pending 0x233bd70
GameEffects::LocalizedString TextProvider::GetText(GameEffects::ModifierId modifierId, const std::string & key) const {
    /* XP2 assembly
    0x233bd70: push   r15
    0x233bd72: push   r14
    0x233bd74: push   rbx
    0x233bd75: sub    rsp,0x20
    0x233bd79: mov    r15,rdx
    0x233bd7c: mov    rbx,rsi
    0x233bd7f: mov    r14,rdi
    0x233bd82: test   BYTE PTR [rcx],0x1
    0x233bd85: lea    rsi,[rcx+0x1]
    0x233bd89: cmovne rsi,QWORD PTR [rcx+0x10]
    0x233bd8e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x233bd93: mov    rdi,QWORD PTR [rbx]
    0x233bd96: call   1f027c0 <GameEffects::Instance::GetModifierSystem()@plt>
    0x233bd9b: mov    rdi,rsp
    0x233bd9e: mov    rsi,rax
    0x233bda1: mov    rdx,r15
    0x233bda4: call   1f587a0 <GameEffects::ModifierSystem::GetModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233bda9: cmp    QWORD PTR [rsp],0x0
    0x233bdae: je     233bdd4
    0x233bdb0: xorps  xmm0,xmm0
    0x233bdb3: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233bdb8: mov    rsi,rsp
    0x233bdbb: lea    rcx,[rsp+0x10]
    0x233bdc0: mov    rdx,r14
    0x233bdc3: call   1e9a210 <GameEffects::TextProvider::PushKnownArguments(std::__1::shared_ptr<GameEffects::IModifierDefinition> const&, Localization::String&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233bdc8: lea    rdi,[rsp+0x10]
    0x233bdcd: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233bdd2: jmp    233bddc
    0x233bdd4: mov    rdi,r15
    0x233bdd7: call   1f8dc20 <GameEffects::Logging::CannotFindModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233bddc: mov    rdi,rsp
    0x233bddf: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x233bde4: mov    rax,r14
    0x233bde7: add    rsp,0x20
    0x233bdeb: pop    rbx
    0x233bdec: pop    r14
    0x233bdee: pop    r15
    0x233bdf0: ret
    0x233bdf1: mov    rbx,rax
    0x233bdf4: jmp    233be03
    0x233bdf6: mov    rbx,rax
    0x233bdf9: lea    rdi,[rsp+0x10]
    0x233bdfe: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233be03: mov    rdi,rsp
    0x233be06: call   1edd5a0 <std::__1::shared_ptr<GameEffects::IModifierDefinition>::~shared_ptr()@plt>
    0x233be0b: jmp    233be10
    0x233be0d: mov    rbx,rax
    0x233be10: mov    rdi,r14
    0x233be13: call   1e2f960 <Localization::String::~String()@plt>
    0x233be18: mov    rdi,rbx
    0x233be1b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233bd70);
}

// XP2 pending 0x233be20
GameEffects::LocalizedString TextProvider::GetRequirementDescription(GameEffects::RequirementReference requirement) const {
    /* XP2 assembly
    0x233be20: push   r15
    0x233be22: push   r14
    0x233be24: push   r12
    0x233be26: push   rbx
    0x233be27: sub    rsp,0x58
    0x233be2b: mov    r12,rdx
    0x233be2e: mov    r14,rsi
    0x233be31: mov    r15,rdi
    0x233be34: mov    rdi,QWORD PTR [r12]
    0x233be38: mov    rax,QWORD PTR [rdi]
    0x233be3b: call   QWORD PTR [rax+0x28]
    0x233be3e: mov    rdi,QWORD PTR [rax]
    0x233be41: mov    rax,QWORD PTR [rdi]
    0x233be44: call   QWORD PTR [rax+0x10]
    0x233be47: lea    rdi,[rsp+0x28]
    0x233be4c: mov    rsi,rax
    0x233be4f: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233be54: xorps  xmm0,xmm0
    0x233be57: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233be5c: mov    QWORD PTR [rsp+0x20],0x0
    0x233be65: lea    rbx,[rip+0xbd2c58]        # 2f0eac4 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x1d4>
    0x233be6c: mov    rdi,rbx
    0x233be6f: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233be74: lea    rdi,[rsp+0x10]
    0x233be79: mov    rsi,rbx
    0x233be7c: mov    rdx,rax
    0x233be7f: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233be84: lea    rdi,[rsp+0x40]
    0x233be89: lea    rdx,[rsp+0x28]
    0x233be8e: lea    rcx,[rsp+0x10]
    0x233be93: call   1f3a3c0 <GameEffects::TextProvider::GetRequirementTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233be98: lea    rdi,[rsp+0x10]
    0x233be9d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bea2: lea    rdi,[rsp+0x28]
    0x233bea7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233beac: mov    rax,QWORD PTR [r12]
    0x233beb0: mov    QWORD PTR [rsp],rax
    0x233beb4: mov    rax,QWORD PTR [r12+0x8]
    0x233beb9: mov    QWORD PTR [rsp+0x8],rax
    0x233bebe: test   rax,rax
    0x233bec1: je     233becc
    0x233bec3: lock add QWORD PTR [rax+0x8],0x1
    0x233becc: mov    rdx,rsp
    0x233becf: lea    rcx,[rsp+0x40]
    0x233bed4: mov    rdi,r15
    0x233bed7: mov    rsi,r14
    0x233beda: call   1f135d0 <GameEffects::TextProvider::GetRequirementText(std::__1::shared_ptr<GameEffects::IRequirement>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233bedf: mov    rdi,rsp
    0x233bee2: call   1f0a290 <std::__1::shared_ptr<GameEffects::IRequirement>::~shared_ptr()@plt>
    0x233bee7: lea    rdi,[rsp+0x40]
    0x233beec: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bef1: mov    rax,r15
    0x233bef4: add    rsp,0x58
    0x233bef8: pop    rbx
    0x233bef9: pop    r12
    0x233befb: pop    r14
    0x233befd: pop    r15
    0x233beff: ret
    0x233bf00: mov    rbx,rax
    0x233bf03: mov    rdi,rsp
    0x233bf06: call   1f0a290 <std::__1::shared_ptr<GameEffects::IRequirement>::~shared_ptr()@plt>
    0x233bf0b: lea    rdi,[rsp+0x40]
    0x233bf10: jmp    233bf29
    0x233bf12: mov    rbx,rax
    0x233bf15: lea    rdi,[rsp+0x10]
    0x233bf1a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bf1f: jmp    233bf24
    0x233bf21: mov    rbx,rax
    0x233bf24: lea    rdi,[rsp+0x28]
    0x233bf29: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233bf2e: mov    rdi,rbx
    0x233bf31: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233be20);
}

// Linux XP2 RVA 0x233bf40
std::string TextProvider::GetRequirementTextKeyByContext(std::string id, const std::string& context) const {
    return Simulation::Modifiers::lookupTextKey("SELECT Text from RequirementStrings where RequirementId = ? and Context = ? LIMIT 1",
                         id, context);
}

// XP2 pending 0x233c060
GameEffects::LocalizedString TextProvider::GetRequirementText(GameEffects::RequirementReference requirement, const std::string & key) const {
    /* XP2 assembly
    0x233c060: push   r15
    0x233c062: push   r14
    0x233c064: push   rbx
    0x233c065: mov    r14,rdx
    0x233c068: mov    rbx,rdi
    0x233c06b: test   BYTE PTR [rcx],0x1
    0x233c06e: lea    rsi,[rcx+0x1]
    0x233c072: cmovne rsi,QWORD PTR [rcx+0x10]
    0x233c077: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x233c07c: mov    rdi,QWORD PTR [r14]
    0x233c07f: mov    rax,QWORD PTR [rdi]
    0x233c082: call   QWORD PTR [rax+0x28]
    0x233c085: mov    r15,rax
    0x233c088: mov    rdi,QWORD PTR [r14]
    0x233c08b: mov    rax,QWORD PTR [rdi]
    0x233c08e: call   QWORD PTR [rax+0x30]
    0x233c091: mov    rsi,r15
    0x233c094: mov    rdx,rbx
    0x233c097: mov    rcx,rax
    0x233c09a: call   1f842c0 <GameEffects::TextProvider::PushKnownArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition> const&, Localization::String&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233c09f: mov    rdi,QWORD PTR [r14]
    0x233c0a2: mov    rax,QWORD PTR [rdi]
    0x233c0a5: mov    rsi,rbx
    0x233c0a8: call   QWORD PTR [rax+0xa8]
    0x233c0ae: mov    rax,rbx
    0x233c0b1: pop    rbx
    0x233c0b2: pop    r14
    0x233c0b4: pop    r15
    0x233c0b6: ret
    0x233c0b7: mov    r14,rax
    0x233c0ba: mov    rdi,rbx
    0x233c0bd: call   1e2f960 <Localization::String::~String()@plt>
    0x233c0c2: mov    rdi,r14
    0x233c0c5: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c060);
}

// XP2 pending 0x233c0d0
GameEffects::LocalizedString TextProvider::GetRequirementSummary(GameEffects::RequirementId requirementId) const {
    /* XP2 assembly
    0x233c0d0: push   r15
    0x233c0d2: push   r14
    0x233c0d4: push   r12
    0x233c0d6: push   rbx
    0x233c0d7: sub    rsp,0x68
    0x233c0db: mov    r12,rdx
    0x233c0de: mov    r14,rsi
    0x233c0e1: mov    r15,rdi
    0x233c0e4: lea    rdi,[rsp+0x38]
    0x233c0e9: mov    rsi,r12
    0x233c0ec: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c0f1: xorps  xmm0,xmm0
    0x233c0f4: movaps XMMWORD PTR [rsp],xmm0
    0x233c0f8: mov    QWORD PTR [rsp+0x10],0x0
    0x233c101: lea    rbx,[rip+0xbd2a61]        # 2f0eb69 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager>+0x279>
    0x233c108: mov    rdi,rbx
    0x233c10b: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233c110: mov    rdi,rsp
    0x233c113: mov    rsi,rbx
    0x233c116: mov    rdx,rax
    0x233c119: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233c11e: lea    rdi,[rsp+0x50]
    0x233c123: lea    rdx,[rsp+0x38]
    0x233c128: mov    rcx,rsp
    0x233c12b: call   1f3a3c0 <GameEffects::TextProvider::GetRequirementTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c130: mov    rdi,rsp
    0x233c133: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c138: lea    rdi,[rsp+0x38]
    0x233c13d: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c142: lea    rdi,[rsp+0x20]
    0x233c147: mov    rsi,r12
    0x233c14a: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c14f: lea    rdx,[rsp+0x20]
    0x233c154: lea    rcx,[rsp+0x50]
    0x233c159: mov    rdi,r15
    0x233c15c: mov    rsi,r14
    0x233c15f: call   1f9b630 <GameEffects::TextProvider::GetRequirementText(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c164: lea    rdi,[rsp+0x20]
    0x233c169: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c16e: lea    rdi,[rsp+0x50]
    0x233c173: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c178: mov    rax,r15
    0x233c17b: add    rsp,0x68
    0x233c17f: pop    rbx
    0x233c180: pop    r12
    0x233c182: pop    r14
    0x233c184: pop    r15
    0x233c186: ret
    0x233c187: mov    rbx,rax
    0x233c18a: lea    rdi,[rsp+0x20]
    0x233c18f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c194: jmp    233c199
    0x233c196: mov    rbx,rax
    0x233c199: lea    rdi,[rsp+0x50]
    0x233c19e: jmp    233c1b5
    0x233c1a0: mov    rbx,rax
    0x233c1a3: mov    rdi,rsp
    0x233c1a6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c1ab: jmp    233c1b0
    0x233c1ad: mov    rbx,rax
    0x233c1b0: lea    rdi,[rsp+0x38]
    0x233c1b5: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c1ba: mov    rdi,rbx
    0x233c1bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c0d0);
}

// XP2 pending 0x233c1d0
GameEffects::LocalizedString TextProvider::GetRequirementText(GameEffects::RequirementId requirementId, const std::string & key) const {
    /* XP2 assembly
    0x233c1d0: push   r15
    0x233c1d2: push   r14
    0x233c1d4: push   rbx
    0x233c1d5: sub    rsp,0x20
    0x233c1d9: mov    r15,rdx
    0x233c1dc: mov    rbx,rsi
    0x233c1df: mov    r14,rdi
    0x233c1e2: test   BYTE PTR [rcx],0x1
    0x233c1e5: lea    rsi,[rcx+0x1]
    0x233c1e9: cmovne rsi,QWORD PTR [rcx+0x10]
    0x233c1ee: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x233c1f3: mov    rdi,QWORD PTR [rbx]
    0x233c1f6: call   1ea6540 <GameEffects::Instance::GetRequirementSystem()@plt>
    0x233c1fb: mov    rdi,rsp
    0x233c1fe: mov    rsi,rax
    0x233c201: mov    rdx,r15
    0x233c204: call   1eaaf80 <GameEffects::RequirementSystem::GetRequirementDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c209: cmp    QWORD PTR [rsp],0x0
    0x233c20e: je     233c234
    0x233c210: xorps  xmm0,xmm0
    0x233c213: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233c218: mov    rsi,rsp
    0x233c21b: lea    rcx,[rsp+0x10]
    0x233c220: mov    rdx,r14
    0x233c223: call   1f842c0 <GameEffects::TextProvider::PushKnownArguments(std::__1::shared_ptr<GameEffects::IRequirementDefinition> const&, Localization::String&, std::__1::shared_ptr<GameEffects::IModifierObject> const&) const@plt>
    0x233c228: lea    rdi,[rsp+0x10]
    0x233c22d: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c232: jmp    233c23c
    0x233c234: mov    rdi,r15
    0x233c237: call   1f8dc20 <GameEffects::Logging::CannotFindModifierDefinition(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c23c: mov    rdi,rsp
    0x233c23f: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x233c244: mov    rax,r14
    0x233c247: add    rsp,0x20
    0x233c24b: pop    rbx
    0x233c24c: pop    r14
    0x233c24e: pop    r15
    0x233c250: ret
    0x233c251: mov    rbx,rax
    0x233c254: jmp    233c263
    0x233c256: mov    rbx,rax
    0x233c259: lea    rdi,[rsp+0x10]
    0x233c25e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c263: mov    rdi,rsp
    0x233c266: call   1f143f0 <std::__1::shared_ptr<GameEffects::IRequirementDefinition>::~shared_ptr()@plt>
    0x233c26b: jmp    233c270
    0x233c26d: mov    rbx,rax
    0x233c270: mov    rdi,r14
    0x233c273: call   1e2f960 <Localization::String::~String()@plt>
    0x233c278: mov    rdi,rbx
    0x233c27b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c1d0);
}

// XP2 pending 0x233c280
GameEffects::LocalizedString TextProvider::GetEffectDescription(GameEffects::ModifierReference modifier) const {
    /* XP2 assembly
    0x233c280: push   r15
    0x233c282: push   r14
    0x233c284: push   rbx
    0x233c285: sub    rsp,0x40
    0x233c289: mov    r14,rsi
    0x233c28c: mov    r15,rdi
    0x233c28f: mov    rax,QWORD PTR [rdx]
    0x233c292: mov    QWORD PTR [rsp],rax
    0x233c296: mov    rax,QWORD PTR [rdx+0x8]
    0x233c29a: mov    QWORD PTR [rsp+0x8],rax
    0x233c29f: test   rax,rax
    0x233c2a2: je     233c2ad
    0x233c2a4: lock add QWORD PTR [rax+0x8],0x1
    0x233c2ad: xorps  xmm0,xmm0
    0x233c2b0: movaps XMMWORD PTR [rsp+0x20],xmm0
    0x233c2b5: mov    QWORD PTR [rsp+0x30],0x0
    0x233c2be: lea    rbx,[rip+0xc33dd6]        # 2f7009b <typeinfo name for GameCore::Trade::Manager::CalculateOriginYieldsFromModifiers(GameCore::Player::CityID, GameCore::Player::CityID, Types::BufferVector<FixedPointT<8u> >*, GameCore::ResourceTypes, bool, GameCore::YieldTypes)::$_6+0x2eb>
    0x233c2c5: mov    rdi,rbx
    0x233c2c8: call   1efa060 <std::__1::char_traits<char>::length(char const*)@plt>
    0x233c2cd: lea    rdi,[rsp+0x20]
    0x233c2d2: mov    rsi,rbx
    0x233c2d5: mov    rdx,rax
    0x233c2d8: call   1faa3f0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::__init(char const*, unsigned long)@plt>
    0x233c2dd: xorps  xmm0,xmm0
    0x233c2e0: movaps XMMWORD PTR [rsp+0x10],xmm0
    0x233c2e5: mov    rdx,rsp
    0x233c2e8: lea    rcx,[rsp+0x20]
    0x233c2ed: lea    r8,[rsp+0x10]
    0x233c2f2: mov    rdi,r15
    0x233c2f5: mov    rsi,r14
    0x233c2f8: call   1fb28b0 <GameEffects::TextProvider::GetText(std::__1::shared_ptr<GameEffects::IModifier>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x233c2fd: lea    rdi,[rsp+0x10]
    0x233c302: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c307: lea    rdi,[rsp+0x20]
    0x233c30c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c311: mov    rdi,rsp
    0x233c314: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c319: mov    rax,r15
    0x233c31c: add    rsp,0x40
    0x233c320: pop    rbx
    0x233c321: pop    r14
    0x233c323: pop    r15
    0x233c325: ret
    0x233c326: mov    rbx,rax
    0x233c329: lea    rdi,[rsp+0x10]
    0x233c32e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c333: lea    rdi,[rsp+0x20]
    0x233c338: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c33d: jmp    233c342
    0x233c33f: mov    rbx,rax
    0x233c342: mov    rdi,rsp
    0x233c345: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c34a: mov    rdi,rbx
    0x233c34d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c280);
}

// XP2 pending 0x233c360
GameEffects::LocalizedString TextProvider::GetEffectDescriptionWithSource(GameEffects::ModifierReference modifier) const {
    /* XP2 assembly
    0x233c360: push   r15
    0x233c362: push   r14
    0x233c364: push   rbx
    0x233c365: sub    rsp,0xb0
    0x233c36c: mov    rbx,rdx
    0x233c36f: mov    r14,rsi
    0x233c372: mov    r15,rdi
    0x233c375: lea    rsi,[rip+0xb5a289]        # 2e96605 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xed5>
    0x233c37c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x233c381: mov    rax,QWORD PTR [rbx]
    0x233c384: mov    QWORD PTR [rsp+0x8],rax
    0x233c389: mov    rax,QWORD PTR [rbx+0x8]
    0x233c38d: mov    QWORD PTR [rsp+0x10],rax
    0x233c392: test   rax,rax
    0x233c395: je     233c3a0
    0x233c397: lock add QWORD PTR [rax+0x8],0x1
    0x233c3a0: lea    rdi,[rsp+0x30]
    0x233c3a5: lea    rdx,[rsp+0x8]
    0x233c3aa: mov    rsi,r14
    0x233c3ad: call   1efbf40 <GameEffects::TextProvider::GetEffectDescription(std::__1::shared_ptr<GameEffects::IModifier>) const@plt>
    0x233c3b2: lea    rsi,[rsp+0x30]
    0x233c3b7: mov    rdi,r15
    0x233c3ba: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x233c3bf: mov    r14,rax
    0x233c3c2: mov    rdi,QWORD PTR [rbx]
    0x233c3c5: mov    rax,QWORD PTR [rdi]
    0x233c3c8: call   QWORD PTR [rax+0x28]
    0x233c3cb: mov    rsi,QWORD PTR [rax]
    0x233c3ce: mov    rax,QWORD PTR [rsi]
    0x233c3d1: lea    rdi,[rsp+0x18]
    0x233c3d6: call   QWORD PTR [rax+0x38]
    0x233c3d9: test   BYTE PTR [rsp+0x18],0x1
    0x233c3de: je     233c3e7
    0x233c3e0: mov    rsi,QWORD PTR [rsp+0x28]
    0x233c3e5: jmp    233c3ec
    0x233c3e7: lea    rsi,[rsp+0x19]
    0x233c3ec: mov    rdi,r14
    0x233c3ef: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x233c3f4: lea    rdi,[rsp+0x18]
    0x233c3f9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c3fe: lea    rdi,[rsp+0x30]
    0x233c403: call   1e2f960 <Localization::String::~String()@plt>
    0x233c408: lea    rdi,[rsp+0x8]
    0x233c40d: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c412: mov    rax,r15
    0x233c415: add    rsp,0xb0
    0x233c41c: pop    rbx
    0x233c41d: pop    r14
    0x233c41f: pop    r15
    0x233c421: ret
    0x233c422: mov    r14,rax
    0x233c425: lea    rdi,[rsp+0x18]
    0x233c42a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c42f: jmp    233c43b
    0x233c431: jmp    233c438
    0x233c433: mov    r14,rax
    0x233c436: jmp    233c445
    0x233c438: mov    r14,rax
    0x233c43b: lea    rdi,[rsp+0x30]
    0x233c440: call   1e2f960 <Localization::String::~String()@plt>
    0x233c445: lea    rdi,[rsp+0x8]
    0x233c44a: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c44f: mov    rdi,r15
    0x233c452: call   1e2f960 <Localization::String::~String()@plt>
    0x233c457: mov    rdi,r14
    0x233c45a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c360);
}

// XP2 pending 0x233c460
void TextProvider::PushKnownArguments(const GameEffects::ModifierDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const {
    /* XP2 assembly
    0x233c460: push   rbp
    0x233c461: push   r15
    0x233c463: push   r14
    0x233c465: push   r13
    0x233c467: push   r12
    0x233c469: push   rbx
    0x233c46a: sub    rsp,0x48
    0x233c46e: mov    rbx,rcx
    0x233c471: mov    r14,rdx
    0x233c474: mov    rdi,QWORD PTR [rsi]
    0x233c477: test   rdi,rdi
    0x233c47a: je     233c586
    0x233c480: mov    rax,QWORD PTR [rdi]
    0x233c483: call   QWORD PTR [rax+0x50]
    0x233c486: mov    rbp,rax
    0x233c489: lea    rdi,[rsp+0x28]
    0x233c48e: mov    rsi,rbp
    0x233c491: mov    rdx,rbx
    0x233c494: call   1f162f0 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x233c499: mov    rbx,QWORD PTR [rbp+0x0]
    0x233c49d: mov    rbp,QWORD PTR [rbp+0x8]
    0x233c4a1: cmp    rbx,rbp
    0x233c4a4: je     233c57c
    0x233c4aa: sub    rbp,rbx
    0x233c4ad: add    rbx,0x18
    0x233c4b1: lea    r15,[rsp+0x18]
    0x233c4b6: lea    r12,[rsp+0x8]
    0x233c4bb: lea    r13,[rsp+0x10]
    0x233c4c0: mov    rdi,rbx
    0x233c4c3: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c4c8: add    eax,0xffffffff
    0x233c4cb: cmp    eax,0x2
    0x233c4ce: jae    233c4e0
    0x233c4d0: test   BYTE PTR [rbx-0x18],0x1
    0x233c4d4: jne    233c4f0
    0x233c4d6: lea    rsi,[rbx-0x17]
    0x233c4da: jmp    233c4f4
    0x233c4dc: nop    DWORD PTR [rax+0x0]
    0x233c4e0: test   BYTE PTR [rbx],0x1
    0x233c4e3: jne    233c540
    0x233c4e5: lea    rsi,[rbx+0x1]
    0x233c4e9: jmp    233c544
    0x233c4eb: nop    DWORD PTR [rax+rax*1+0x0]
    0x233c4f0: mov    rsi,QWORD PTR [rbx-0x8]
    0x233c4f4: mov    rdi,r15
    0x233c4f7: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x233c4fc: xor    esi,esi
    0x233c4fe: mov    rdi,r12
    0x233c501: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x233c506: mov    rdx,QWORD PTR [rsp+0x18]
    0x233c50b: mov    rcx,QWORD PTR [rsp+0x20]
    0x233c510: mov    rdi,r13
    0x233c513: lea    rsi,[rsp+0x28]
    0x233c518: mov    r8,r12
    0x233c51b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x233c520: mov    rdi,r13
    0x233c523: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x233c528: mov    rdi,r14
    0x233c52b: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x233c530: jmp    233c54c
    0x233c532: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x233c540: mov    rsi,QWORD PTR [rbx+0x10]
    0x233c544: mov    rdi,r14
    0x233c547: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x233c54c: mov    rdi,r14
    0x233c54f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x233c554: test   BYTE PTR [rbx-0x18],0x1
    0x233c558: jne    233c560
    0x233c55a: lea    rdx,[rbx-0x17]
    0x233c55e: jmp    233c564
    0x233c560: mov    rdx,QWORD PTR [rbx-0x8]
    0x233c564: mov    rdi,r14
    0x233c567: mov    esi,eax
    0x233c569: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x233c56e: add    rbx,0x78
    0x233c572: add    rbp,0xffffffffffffff88
    0x233c576: jne    233c4c0
    0x233c57c: lea    rdi,[rsp+0x28]
    0x233c581: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x233c586: add    rsp,0x48
    0x233c58a: pop    rbx
    0x233c58b: pop    r12
    0x233c58d: pop    r13
    0x233c58f: pop    r14
    0x233c591: pop    r15
    0x233c593: pop    rbp
    0x233c594: ret
    0x233c595: jmp    233c599
    0x233c597: jmp    233c599
    0x233c599: mov    rbx,rax
    0x233c59c: lea    rdi,[rsp+0x28]
    0x233c5a1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x233c5a6: mov    rdi,rbx
    0x233c5a9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c460);
}

// XP2 pending 0x233c5b0
void TextProvider::PushKnownArguments(const GameEffects::RequirementDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const {
    /* XP2 assembly
    0x233c5b0: push   rbp
    0x233c5b1: push   r15
    0x233c5b3: push   r14
    0x233c5b5: push   r13
    0x233c5b7: push   r12
    0x233c5b9: push   rbx
    0x233c5ba: sub    rsp,0x48
    0x233c5be: mov    rbx,rcx
    0x233c5c1: mov    r14,rdx
    0x233c5c4: mov    rdi,QWORD PTR [rsi]
    0x233c5c7: test   rdi,rdi
    0x233c5ca: je     233c6d6
    0x233c5d0: mov    rax,QWORD PTR [rdi]
    0x233c5d3: call   QWORD PTR [rax+0x20]
    0x233c5d6: mov    rbp,rax
    0x233c5d9: lea    rdi,[rsp+0x28]
    0x233c5de: mov    rsi,rbp
    0x233c5e1: mov    rdx,rbx
    0x233c5e4: call   1f162f0 <GameEffects::ArgumentProcessor::ArgumentProcessor(std::__1::vector<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> > const&, std::__1::shared_ptr<GameEffects::IModifierObject> const&)@plt>
    0x233c5e9: mov    rbx,QWORD PTR [rbp+0x0]
    0x233c5ed: mov    rbp,QWORD PTR [rbp+0x8]
    0x233c5f1: cmp    rbx,rbp
    0x233c5f4: je     233c6cc
    0x233c5fa: sub    rbp,rbx
    0x233c5fd: add    rbx,0x18
    0x233c601: lea    r15,[rsp+0x18]
    0x233c606: lea    r12,[rsp+0x8]
    0x233c60b: lea    r13,[rsp+0x10]
    0x233c610: mov    rdi,rbx
    0x233c613: call   1e0da00 <GameEffects::LexicalConversion::GetLexicalType(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c618: add    eax,0xffffffff
    0x233c61b: cmp    eax,0x2
    0x233c61e: jae    233c630
    0x233c620: test   BYTE PTR [rbx-0x18],0x1
    0x233c624: jne    233c640
    0x233c626: lea    rsi,[rbx-0x17]
    0x233c62a: jmp    233c644
    0x233c62c: nop    DWORD PTR [rax+0x0]
    0x233c630: test   BYTE PTR [rbx],0x1
    0x233c633: jne    233c690
    0x233c635: lea    rsi,[rbx+0x1]
    0x233c639: jmp    233c694
    0x233c63b: nop    DWORD PTR [rax+rax*1+0x0]
    0x233c640: mov    rsi,QWORD PTR [rbx-0x8]
    0x233c644: mov    rdi,r15
    0x233c647: call   1f1d2f0 <eastl::basic_string_view<char>::basic_string_view(char const*)@plt>
    0x233c64c: xor    esi,esi
    0x233c64e: mov    rdi,r12
    0x233c651: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x233c656: mov    rdx,QWORD PTR [rsp+0x18]
    0x233c65b: mov    rcx,QWORD PTR [rsp+0x20]
    0x233c660: mov    rdi,r13
    0x233c663: lea    rsi,[rsp+0x28]
    0x233c668: mov    r8,r12
    0x233c66b: call   1ebcf80 <GameEffects::ArgumentProcessor::GetNumericValue(eastl::basic_string_view<char>, FixedPointT<8u> const&) const@plt>
    0x233c670: mov    rdi,r13
    0x233c673: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x233c678: mov    rdi,r14
    0x233c67b: call   1e0aa50 <Localization::String& operator<< <float>(Localization::String&, float)@plt>
    0x233c680: jmp    233c69c
    0x233c682: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x233c690: mov    rsi,QWORD PTR [rbx+0x10]
    0x233c694: mov    rdi,r14
    0x233c697: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x233c69c: mov    rdi,r14
    0x233c69f: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x233c6a4: test   BYTE PTR [rbx-0x18],0x1
    0x233c6a8: jne    233c6b0
    0x233c6aa: lea    rdx,[rbx-0x17]
    0x233c6ae: jmp    233c6b4
    0x233c6b0: mov    rdx,QWORD PTR [rbx-0x8]
    0x233c6b4: mov    rdi,r14
    0x233c6b7: mov    esi,eax
    0x233c6b9: call   1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    0x233c6be: add    rbx,0x78
    0x233c6c2: add    rbp,0xffffffffffffff88
    0x233c6c6: jne    233c610
    0x233c6cc: lea    rdi,[rsp+0x28]
    0x233c6d1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x233c6d6: add    rsp,0x48
    0x233c6da: pop    rbx
    0x233c6db: pop    r12
    0x233c6dd: pop    r13
    0x233c6df: pop    r14
    0x233c6e1: pop    r15
    0x233c6e3: pop    rbp
    0x233c6e4: ret
    0x233c6e5: jmp    233c6e9
    0x233c6e7: jmp    233c6e9
    0x233c6e9: mov    rbx,rax
    0x233c6ec: lea    rdi,[rsp+0x28]
    0x233c6f1: call   1f66630 <GameEffects::ArgumentProcessor::~ArgumentProcessor()@plt>
    0x233c6f6: mov    rdi,rbx
    0x233c6f9: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c5b0);
}

// XP2 pending 0x233c700
GameEffects::LocalizedString TextProvider::GetTextByContext(GameEffects::ModifierId modifierId, const std::string & context) const {
    /* XP2 assembly
    0x233c700: push   r15
    0x233c702: push   r14
    0x233c704: push   r12
    0x233c706: push   rbx
    0x233c707: sub    rsp,0x48
    0x233c70b: mov    r12,rcx
    0x233c70e: mov    rbx,rdx
    0x233c711: mov    r14,rsi
    0x233c714: mov    r15,rdi
    0x233c717: lea    rdi,[rsp+0x30]
    0x233c71c: mov    rsi,rbx
    0x233c71f: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c724: mov    rdi,rsp
    0x233c727: mov    rsi,rbx
    0x233c72a: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c72f: lea    rdi,[rsp+0x18]
    0x233c734: mov    rdx,rsp
    0x233c737: mov    rcx,r12
    0x233c73a: call   1f29960 <GameEffects::TextProvider::GetTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c73f: lea    rdx,[rsp+0x30]
    0x233c744: lea    rcx,[rsp+0x18]
    0x233c749: mov    rdi,r15
    0x233c74c: mov    rsi,r14
    0x233c74f: call   1e6de60 <GameEffects::TextProvider::GetText(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c754: lea    rdi,[rsp+0x18]
    0x233c759: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c75e: mov    rdi,rsp
    0x233c761: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c766: lea    rdi,[rsp+0x30]
    0x233c76b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c770: mov    rax,r15
    0x233c773: add    rsp,0x48
    0x233c777: pop    rbx
    0x233c778: pop    r12
    0x233c77a: pop    r14
    0x233c77c: pop    r15
    0x233c77e: ret
    0x233c77f: mov    rbx,rax
    0x233c782: lea    rdi,[rsp+0x18]
    0x233c787: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c78c: jmp    233c791
    0x233c78e: mov    rbx,rax
    0x233c791: mov    rdi,rsp
    0x233c794: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c799: jmp    233c79e
    0x233c79b: mov    rbx,rax
    0x233c79e: lea    rdi,[rsp+0x30]
    0x233c7a3: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c7a8: mov    rdi,rbx
    0x233c7ab: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c700);
}

// XP2 pending 0x233c7b0
GameEffects::LocalizedString TextProvider::GetTextByContext(GameEffects::ModifierReference modifier, const std::string & context, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x233c7b0: push   r15
    0x233c7b2: push   r14
    0x233c7b4: push   r12
    0x233c7b6: push   rbx
    0x233c7b7: sub    rsp,0x58
    0x233c7bb: mov    rbx,r8
    0x233c7be: mov    r12,rcx
    0x233c7c1: mov    r14,rsi
    0x233c7c4: mov    r15,rdi
    0x233c7c7: mov    rax,QWORD PTR [rdx]
    0x233c7ca: mov    QWORD PTR [rsp+0x18],rax
    0x233c7cf: mov    rax,QWORD PTR [rdx+0x8]
    0x233c7d3: mov    QWORD PTR [rsp+0x20],rax
    0x233c7d8: test   rax,rax
    0x233c7db: je     233c7e6
    0x233c7dd: lock add QWORD PTR [rax+0x8],0x1
    0x233c7e6: mov    rdi,QWORD PTR [rdx]
    0x233c7e9: mov    rax,QWORD PTR [rdi]
    0x233c7ec: call   QWORD PTR [rax+0x20]
    0x233c7ef: mov    rdi,QWORD PTR [rax]
    0x233c7f2: mov    rax,QWORD PTR [rdi]
    0x233c7f5: call   QWORD PTR [rax+0x10]
    0x233c7f8: lea    rdi,[rsp+0x28]
    0x233c7fd: mov    rsi,rax
    0x233c800: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c805: lea    rdi,[rsp+0x40]
    0x233c80a: lea    rdx,[rsp+0x28]
    0x233c80f: mov    rcx,r12
    0x233c812: call   1f29960 <GameEffects::TextProvider::GetTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c817: mov    rax,QWORD PTR [rbx]
    0x233c81a: mov    QWORD PTR [rsp+0x8],rax
    0x233c81f: mov    rax,QWORD PTR [rbx+0x8]
    0x233c823: mov    QWORD PTR [rsp+0x10],rax
    0x233c828: test   rax,rax
    0x233c82b: je     233c836
    0x233c82d: lock add QWORD PTR [rax+0x8],0x1
    0x233c836: lea    rdx,[rsp+0x18]
    0x233c83b: lea    rcx,[rsp+0x40]
    0x233c840: lea    r8,[rsp+0x8]
    0x233c845: mov    rdi,r15
    0x233c848: mov    rsi,r14
    0x233c84b: call   1fb28b0 <GameEffects::TextProvider::GetText(std::__1::shared_ptr<GameEffects::IModifier>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x233c850: lea    rdi,[rsp+0x8]
    0x233c855: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c85a: lea    rdi,[rsp+0x40]
    0x233c85f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c864: lea    rdi,[rsp+0x28]
    0x233c869: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c86e: lea    rdi,[rsp+0x18]
    0x233c873: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c878: mov    rax,r15
    0x233c87b: add    rsp,0x58
    0x233c87f: pop    rbx
    0x233c880: pop    r12
    0x233c882: pop    r14
    0x233c884: pop    r15
    0x233c886: ret
    0x233c887: mov    rbx,rax
    0x233c88a: lea    rdi,[rsp+0x8]
    0x233c88f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x233c894: lea    rdi,[rsp+0x40]
    0x233c899: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c89e: jmp    233c8a3
    0x233c8a0: mov    rbx,rax
    0x233c8a3: lea    rdi,[rsp+0x28]
    0x233c8a8: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c8ad: jmp    233c8b2
    0x233c8af: mov    rbx,rax
    0x233c8b2: lea    rdi,[rsp+0x18]
    0x233c8b7: call   1eb1be0 <std::__1::shared_ptr<GameEffects::IModifier>::~shared_ptr()@plt>
    0x233c8bc: mov    rdi,rbx
    0x233c8bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c7b0);
}

// XP2 pending 0x233c8d0
GameEffects::LocalizedString TextProvider::GetRequirementTextByContext(GameEffects::RequirementId requirementId, const std::string & context) const {
    /* XP2 assembly
    0x233c8d0: push   r15
    0x233c8d2: push   r14
    0x233c8d4: push   r12
    0x233c8d6: push   rbx
    0x233c8d7: sub    rsp,0x48
    0x233c8db: mov    r12,rcx
    0x233c8de: mov    rbx,rdx
    0x233c8e1: mov    r14,rsi
    0x233c8e4: mov    r15,rdi
    0x233c8e7: lea    rdi,[rsp+0x30]
    0x233c8ec: mov    rsi,rbx
    0x233c8ef: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c8f4: mov    rdi,rsp
    0x233c8f7: mov    rsi,rbx
    0x233c8fa: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c8ff: lea    rdi,[rsp+0x18]
    0x233c904: mov    rdx,rsp
    0x233c907: mov    rcx,r12
    0x233c90a: call   1f3a3c0 <GameEffects::TextProvider::GetRequirementTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c90f: lea    rdx,[rsp+0x30]
    0x233c914: lea    rcx,[rsp+0x18]
    0x233c919: mov    rdi,r15
    0x233c91c: mov    rsi,r14
    0x233c91f: call   1f9b630 <GameEffects::TextProvider::GetRequirementText(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c924: lea    rdi,[rsp+0x18]
    0x233c929: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c92e: mov    rdi,rsp
    0x233c931: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c936: lea    rdi,[rsp+0x30]
    0x233c93b: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c940: mov    rax,r15
    0x233c943: add    rsp,0x48
    0x233c947: pop    rbx
    0x233c948: pop    r12
    0x233c94a: pop    r14
    0x233c94c: pop    r15
    0x233c94e: ret
    0x233c94f: mov    rbx,rax
    0x233c952: lea    rdi,[rsp+0x18]
    0x233c957: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c95c: jmp    233c961
    0x233c95e: mov    rbx,rax
    0x233c961: mov    rdi,rsp
    0x233c964: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c969: jmp    233c96e
    0x233c96b: mov    rbx,rax
    0x233c96e: lea    rdi,[rsp+0x30]
    0x233c973: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c978: mov    rdi,rbx
    0x233c97b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c8d0);
}

// XP2 pending 0x233c980
GameEffects::LocalizedString TextProvider::GetRequirementTextByContext(GameEffects::RequirementReference requirement, const std::string & context) const {
    /* XP2 assembly
    0x233c980: push   r15
    0x233c982: push   r14
    0x233c984: push   rbx
    0x233c985: sub    rsp,0x40
    0x233c989: mov    r15,rcx
    0x233c98c: mov    r14,rsi
    0x233c98f: mov    rbx,rdi
    0x233c992: mov    rax,QWORD PTR [rdx]
    0x233c995: mov    QWORD PTR [rsp],rax
    0x233c999: mov    rax,QWORD PTR [rdx+0x8]
    0x233c99d: mov    QWORD PTR [rsp+0x8],rax
    0x233c9a2: test   rax,rax
    0x233c9a5: je     233c9b0
    0x233c9a7: lock add QWORD PTR [rax+0x8],0x1
    0x233c9b0: mov    rdi,QWORD PTR [rdx]
    0x233c9b3: mov    rax,QWORD PTR [rdi]
    0x233c9b6: call   QWORD PTR [rax+0x28]
    0x233c9b9: mov    rdi,QWORD PTR [rax]
    0x233c9bc: mov    rax,QWORD PTR [rdi]
    0x233c9bf: call   QWORD PTR [rax+0x10]
    0x233c9c2: lea    rdi,[rsp+0x10]
    0x233c9c7: mov    rsi,rax
    0x233c9ca: call   1e17bf0 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::basic_string(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&)@plt>
    0x233c9cf: lea    rdi,[rsp+0x28]
    0x233c9d4: lea    rdx,[rsp+0x10]
    0x233c9d9: mov    rcx,r15
    0x233c9dc: call   1f3a3c0 <GameEffects::TextProvider::GetRequirementTextKeyByContext(std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c9e1: mov    rdx,rsp
    0x233c9e4: lea    rcx,[rsp+0x28]
    0x233c9e9: mov    rdi,rbx
    0x233c9ec: mov    rsi,r14
    0x233c9ef: call   1f135d0 <GameEffects::TextProvider::GetRequirementText(std::__1::shared_ptr<GameEffects::IRequirement>, std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > const&) const@plt>
    0x233c9f4: lea    rdi,[rsp+0x28]
    0x233c9f9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233c9fe: lea    rdi,[rsp+0x10]
    0x233ca03: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ca08: mov    rdi,rsp
    0x233ca0b: call   1f0a290 <std::__1::shared_ptr<GameEffects::IRequirement>::~shared_ptr()@plt>
    0x233ca10: mov    rax,rbx
    0x233ca13: add    rsp,0x40
    0x233ca17: pop    rbx
    0x233ca18: pop    r14
    0x233ca1a: pop    r15
    0x233ca1c: ret
    0x233ca1d: mov    rbx,rax
    0x233ca20: lea    rdi,[rsp+0x28]
    0x233ca25: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ca2a: jmp    233ca2f
    0x233ca2c: mov    rbx,rax
    0x233ca2f: lea    rdi,[rsp+0x10]
    0x233ca34: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x233ca39: jmp    233ca3e
    0x233ca3b: mov    rbx,rax
    0x233ca3e: mov    rdi,rsp
    0x233ca41: call   1f0a290 <std::__1::shared_ptr<GameEffects::IRequirement>::~shared_ptr()@plt>
    0x233ca46: mov    rdi,rbx
    0x233ca49: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x233c980);
}

} // namespace GameEffects
