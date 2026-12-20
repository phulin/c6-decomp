#include "GameEffects/DatabaseWriter.hpp"


#include "Database/Sqlite.hpp"
#include "GameEffects/Effects/AdjustGlobalWMDStockpile.hpp"
#include "GameEffects/Factories/CollectionFactory.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Factories/RequirementFactory.hpp"
#include "GameEffects/Factories/RequirementSetFactory.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Registry.hpp"
#include "GameEffects/RequirementSetParameters.hpp"
#include "GameEffects/Requirements/PlayerNukeLover.hpp"

#include <stdexcept>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
int sqlite3_libversion_number();
}

void CheckValidation(sqlite3*);

namespace {
using namespace GameEffects;

// Adapt the simulator's unpacked initialization parameters to the factory interfaces.
struct OwnerCollection final : IModifierCollection {
    Collections::Owner owner;
    static const char* GetTypeName() { return Collections::Owner::GetTypeName(); }
    static void GetTypeInfo(TypeInfo& info) { Collections::Owner::GetTypeInfo(info); }
    bool Initialize(const CollectionParameters& params) override {
        return owner.Initialize(std::dynamic_pointer_cast<Objects::ModifierObject>(params.Owner));
    }
};

struct AllSet final : IRequirementSet {
    RequirementSets::TestAll set;
    static const char* GetTypeName() { return RequirementSets::TestAll::GetTypeName(); }
    static void GetTypeInfo(TypeInfo& info) { RequirementSets::TestAll::GetTypeInfo(info); }
    bool Initialize(const RequirementSetParameters& params) override {
        auto def = std::dynamic_pointer_cast<SimpleRequirementSetDefinition>(params.Definition);
        if (!def) return false;
        return set.Initialize({def, params.Context, params.Subject,
            [&system = params.GameEffects.GetRequirementSystem()](const auto& context, const auto& subject, std::string_view name) {
                auto object = [](const auto& value) {
                    return std::dynamic_pointer_cast<Objects::ModifierObject>(
                        std::const_pointer_cast<IModifierObject>(value));
                };
                return system.GetRequirement(object(context), object(subject), std::string(name));
            }});
    }
};

void CheckWriter(sqlite3* raw) {
    Database::SQLiteConnection db(raw);
    auto execute = [&](const char* sql) {
        if (sqlite3_exec(raw, sql, nullptr, nullptr, nullptr)) throw std::runtime_error(sql);
    };
    auto expect = [&](const char* sql) {
        DatabaseWriter::Query query(db.Query(sql, -1));
        if (!query || !query->Step() || !query->GetInt(0)) throw std::runtime_error(sql);
    };
    DatabaseWriter empty(nullptr);
    empty.Write();
    if (empty.db || empty.types || empty.effects || empty.arguments) throw std::runtime_error("null connection");

    Registry<IModifierCollectionFactory>::Register<Factories::CollectionFactory<OwnerCollection>>();
    Registry<IModifierEffectFactory>::Register<Factories::EffectFactory<Effects::AdjustGlobalWMDStockpile>>();
    Registry<IRequirementFactory>::Register<Factories::RequirementFactory<Requirements::PlayerNukeLover>>();
    Registry<IRequirementSetFactory>::Register<Factories::RequirementSetFactory<AllSet>>();

    execute("CREATE TABLE Types(Type TEXT PRIMARY KEY, Kind, Hash);"
            "CREATE TABLE GameEffectArguments(Type, Name, CommonName, ArgumentType, DefaultValue, "
            "Required, MinValue, MaxValue, DatabaseKind, Description);");
    {
        DatabaseWriter incomplete(&db);
        if (!incomplete.types || incomplete.effects || !incomplete.arguments)
            throw std::runtime_error("independent statement preparation");
        incomplete.Write();
        expect("SELECT count(*)=0 FROM Types");
    }
    execute("CREATE TABLE GameEffects(Type, CommonName, Description, Tags, GameCapabilities, "
            "ContextInterfaces, SubjectInterfaces, SupportsRemove);");
    DatabaseWriter writer(&db);
    writer.Write();
    expect("SELECT group_concat(Kind)='KIND_COLLECTION,KIND_EFFECT,KIND_REQUIREMENT,KIND_REQUIREMENTSET' "
           "FROM (SELECT Kind FROM Types ORDER BY rowid)");
    expect("SELECT group_concat(Type)='COLLECTION_OWNER,EFFECT_ADJUST_GLOBAL_WMD_STOCKPILE,"
           "REQUIREMENT_PLAYER_NUKE_LOVER,REQUIREMENTSET_TEST_ALL' FROM (SELECT Type FROM GameEffects ORDER BY rowid)");
    expect("SELECT count(SupportsRemove)=0 AND count(CommonName)=2 FROM GameEffects");
    expect("SELECT CommonName='AdjustGlobalWMDStockpile' AND SubjectInterfaces IS NOT NULL "
           "AND ContextInterfaces IS NULL FROM GameEffects WHERE rowid=2");
    expect("SELECT CommonName='Test All' FROM GameEffects WHERE rowid=4");
    expect("SELECT Name='TargetOnly' AND DefaultValue='false' AND Required=0 AND ArgumentType='bool' "
           "AND Description IS NOT NULL FROM GameEffectArguments WHERE rowid=1");
    expect("SELECT Name='Amount' AND DefaultValue IS NULL AND ArgumentType='int' FROM GameEffectArguments WHERE rowid=2");
    writer.WriteType("COLLECTION_OWNER", "other");
    expect("SELECT Kind='KIND_COLLECTION' FROM Types WHERE Type='COLLECTION_OWNER'");
    TypeInfo info;
    info.CommonName("common").Description("desc").Tag("tag").GameCapability("game")
        .ContextInterface("context").SubjectInterface("subject");
    info.Argument("key").CommonName("label").ArgumentType("int").DefaultValue("1")
        .IsRequired().MinValue("0").MaxValue("2").DatabaseKind("kind").Description("detail");
    bool supports = false;
    writer.WriteTypeInfo("", info, &supports);
    supports = true;
    writer.WriteTypeInfo(nullptr, TypeInfo{}, &supports);
    expect("SELECT Type IS NULL AND CommonName='common' AND Description='desc' AND Tags='tag' "
           "AND GameCapabilities='game' AND ContextInterfaces='context' AND SubjectInterfaces='subject' "
           "AND SupportsRemove=0 FROM GameEffects WHERE rowid=5");
    expect("SELECT Type IS NULL AND CommonName IS NULL AND SupportsRemove=1 FROM GameEffects WHERE rowid=6");
    expect("SELECT Type IS NULL AND Name='key' AND CommonName='label' AND ArgumentType='int' "
           "AND DefaultValue='1' AND Required=1 AND MinValue='0' AND MaxValue='2' AND DatabaseKind='kind' "
           "AND Description='detail' FROM GameEffectArguments WHERE rowid=3");
    DatabaseWriter::Query query(db.Query("SELECT ?1 IS NULL AND ?2 IS NULL AND ?3='ok'", -1));
    writer.WriteNullOrString(query, 1, nullptr);
    writer.WriteNullOrString(query, 2, "");
    writer.WriteNullOrString(query, 3, "ok");
    if (!query || !query->Step() || !query->GetInt(0)) throw std::runtime_error("nullable strings");
}
} // namespace

int main() {
    sqlite3* raw = nullptr;
    if (sqlite3_libversion_number() != 3018000 || sqlite3_open(":memory:", &raw))
        throw std::runtime_error("SQLite 3.18.0");
    CheckWriter(raw);
    CheckValidation(raw);
    if (sqlite3_close(raw)) throw std::runtime_error("unreleased query");
}
