#pragma once

// C++ translation of the expansion gameplay script
// DLC/Expansion2/Scripts/WorldCongress.lua. It is host code with no XP2
// address: the original runs in the executable's Lua VM, reached from
// Congress::Manager::OnNewPhaseStarted (0x2c4b460) and
// Congress::Resolution::FindResolutionOptions (0x2c56970) through
// IScriptSystem1::CallProcessor. With C6_NATIVE_SCRIPTS defined, those
// two methods call Get() directly instead.
//
// Script reads only game queries through Game, so the handlers can run
// against either the native game (WorldCongressGame.cpp) or a test fixture.

#include <optional>
#include <vector>

namespace Host::Scripting::WorldCongress {

using Hash = unsigned int;
using Hashes = std::vector<Hash>;

// The GameInfo rows, Game, Map and Players queries used by the script.
// Table functions return rows in GameInfo iteration order. A null string
// is a NULL column, which is nil in Lua.
class Game {
public:
    struct Row {
        Hash hash;
        const char* type;
    };
    struct Resource {
        Hash hash;
        const char* resourceClass;
        int frequency;
        int seaFrequency;
    };
    struct District {
        Hash hash;
        const char* type;
        const char* prereqCivic;
        const char* prereqTech;
    };
    struct Governor {
        Hash hash;
        const char* traitType;
    };
    // A government with the GovernmentSlotType of each of its
    // Government_SlotCounts rows.
    struct Government {
        Hash hash;
        std::vector<const char*> slotTypes;
    };
    struct Project {
        Hash hash;
        bool spaceRace;
        bool wmd;
    };
    struct Operation {
        Hash hash;
        const char* categoryInUI;
        int baseProbability;
    };

    virtual ~Game() = default;

    // GameInfo.Resolutions[type].Hash.
    virtual std::optional<Hash> FindResolution(const char* type) const = 0;
    // GameInfo.Resources[type].Hash, given the hash of the type name.
    virtual std::optional<Hash> FindResource(Hash type) const = 0;
    // GameInfo.Districts[hash].
    virtual std::optional<District> FindDistrict(Hash hash) const = 0;
    // GameInfo.Eras[GameInfo.Civics[civic].EraType].ChronologyIndex, or
    // nothing where Lua would index a nil row.
    virtual std::optional<int> CivicEraChronology(const char* civic) const = 0;
    // As above through GameInfo.Technologies.
    virtual std::optional<int> TechEraChronology(const char* tech) const = 0;
    // GameInfo.Eras[Game.GetEras():GetCurrentEra()].ChronologyIndex.
    virtual std::optional<int> CurrentEraChronology() const = 0;

    virtual std::vector<Resource> Resources() const = 0;
    // Hashes of Resource_Consumption.ResourceType.
    virtual Hashes ResourceConsumption() const = 0;
    virtual std::vector<Row> Yields() const = 0;
    virtual std::vector<Row> Buildings() const = 0;
    virtual std::vector<Governor> Governors() const = 0;
    virtual Hashes Policies() const = 0;
    virtual std::vector<Government> Governments() const = 0;
    virtual std::vector<Row> Districts() const = 0;
    virtual std::vector<Project> Projects() const = 0;
    // GreatPersonClasses in Index order.
    virtual Hashes GreatPersonClasses() const = 0;
    virtual std::vector<Row> Features() const = 0;
    virtual std::vector<Operation> UnitOperations() const = 0;
    virtual std::vector<Row> UnitPromotionClasses() const = 0;

    // #Game.GetReligion():GetReligions(), or nothing without a game.
    virtual std::optional<int> ReligionCount() const = 0;
    // Game.IsVictoryEnabled(type).
    virtual bool IsVictoryEnabled(const char* type) const = 0;
    // Map.GetResourceCount(hash).
    virtual int MapResourceCount(Hash hash) const = 0;

    // PlayerManager.GetAliveMajors() IDs, in order.
    virtual std::vector<int> AliveMajors() const = 0;
    // Players[player]:GetDiplomacy() ~= nil.
    virtual bool HasDiplomacy(int player) const = 0;
    virtual bool HasMet(int player, int other) const = 0;
    // Players[player]:GetCulture() ~= nil.
    virtual bool HasCulture(int player) const = 0;
    // The script passes row hashes, which the bindings cast to PolicyTypes.
    virtual bool IsPolicyUnlocked(int player, Hash policy) const = 0;
    virtual bool IsPolicyObsolete(int player, Hash policy) const = 0;
    // Game.GetGreatPeople() ~= nil.
    virtual bool HasGreatPeople() const = 0;
    virtual bool IsClassAvailable(int index) const = 0;
};

// One loaded copy of the script. The cached lists are Lua globals, so
// they live as long as the script state, as in the original.
class Script {
public:
    explicit Script(const Game& game) : m_game(game) {}

    // Whether the script adds a GameEvents handler with this name.
    static bool Handles(const char* event);

    // Runs the named handler with the event's arguments and the current
    // result list (Resolutions or ResolutionOptions). Returns the list the
    // handler assigns, or nothing when it returns early or raises a Lua
    // error and leaves the list unchanged. Unknown events return nothing.
    std::optional<Hashes> Call(const char* event, int player, const Hashes& list);

    std::optional<Hashes> CanUseResolutions(const Hashes& resolutions);

private:
    // Lists cached by the script's global variables.
    struct Cache {
        std::optional<Hashes> luxury, power, yields, powerBuildings, governors, wildcardGovernments,
            districts, projects, features, operations, promotions;
    };

    std::optional<Hashes> MetPlayers(int player) const;
    std::optional<Hashes> PolicyTreaty(int player) const;
    std::optional<Hashes> UrbanDevelopment();
    std::optional<Hashes> Patronage() const;
    Hashes MapLuxuries() const;

    const Game& m_game;
    Cache m_cache;
};

// The loaded script over the native game, with the lifetime of the Lua
// state: Scripting::Manager::LoadGameplayScripts (0x2d4d1e0) loads it,
// replacing any earlier copy, and Uninitialize (0x2d4d0c0) frees it.
void Load();
void Unload();
// The loaded script, or null when none is loaded and no handler runs.
Script* Get();

} // namespace Host::Scripting::WorldCongress
