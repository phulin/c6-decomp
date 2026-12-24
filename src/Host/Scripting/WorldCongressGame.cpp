// The native game behind the WorldCongress script, through the same
// GameCore calls as the Lua bindings the script uses, and the script's
// game lifetime. Host code.

#include "Host/Scripting/WorldCongress.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.inl"
#include "GameCore/Definition/Civic.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/Feature.inl"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GovernmentSlot.hpp"
#include "GameCore/Definition/Government_SlotCount.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/GreatPersonClass.inl"
#include "GameCore/Definition/Policy.inl"
#include "GameCore/Definition/Project.inl"
#include "GameCore/Definition/Resolution.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/Resource_Consumption.inl"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/UnitOperation.inl"
#include "GameCore/Definition/UnitPromotionClass.inl"
#include "GameCore/Definition/Yield.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Utilities/Functions.hpp"

#include <memory>

namespace Host::Scripting::WorldCongress {

namespace {

class NativeGame final : public Game {
public:
    std::optional<Hash> FindResolution(const char* type) const override {
        const auto* row = GameCore::Definitions::GetResolutionDefinitions().Find(type);
        if (!row) return std::nullopt;
        return row->GetTypeHash();
    }

    std::optional<Hash> FindResource(Hash type) const override {
        const auto* row = GameCore::Definitions::GetResourceDefinitions().Find(type);
        if (!row) return std::nullopt;
        return row->GetTypeHash();
    }

    std::optional<District> FindDistrict(Hash hash) const override {
        const auto* row = GameCore::Definitions::GetDistrictDefinitions().Find(hash);
        if (!row) return std::nullopt;
        return District{row->GetTypeHash(), row->GetDistrictType(), row->GetPrereqCivic(), row->GetPrereqTech()};
    }

    std::optional<int> CivicEraChronology(const char* civic) const override {
        const auto* row = GameCore::Definitions::GetCivicDefinitions().Find(civic);
        return row ? EraChronology(row->GetEraType()) : std::nullopt;
    }

    std::optional<int> TechEraChronology(const char* tech) const override {
        const auto* row = GameCore::Definitions::GetTechnologyDefinitions().Find(tech);
        return row ? EraChronology(row->GetEraType()) : std::nullopt;
    }

    // Game.GetEras():GetCurrentEra() is an index into GameInfo.Eras.
    std::optional<int> CurrentEraChronology() const override {
        const auto era = GameCore::Game::Eras::Get().GetCurrentEra();
        const auto* row = GameCore::Definitions::GetEraDefinitions().Find(static_cast<unsigned int>(era));
        if (!row) return std::nullopt;
        return row->GetChronologyIndex();
    }

    std::vector<Resource> Resources() const override {
        std::vector<Resource> rows;
        for (const auto* row : GameCore::Definitions::GetResourceDefinitions())
            rows.push_back({row->GetTypeHash(), row->GetResourceClassType(), row->GetFrequency(), row->GetSeaFrequency()});
        return rows;
    }

    // GetResourceType has no XP2 copy, so the row is found by its hash.
    Hashes ResourceConsumption() const override {
        Hashes rows;
        for (const auto* row : GameCore::Definitions::GetResource_ConsumptionDefinitions())
            rows.push_back(row->GetResourceTypeHash());
        return rows;
    }

    std::vector<Row> Yields() const override {
        std::vector<Row> rows;
        for (const auto* row : GameCore::Definitions::GetYieldDefinitions())
            rows.push_back({row->GetTypeHash(), row->GetYieldType()});
        return rows;
    }

    std::vector<Row> Buildings() const override {
        std::vector<Row> rows;
        for (const auto* row : GameCore::Definitions::GetBuildingDefinitions())
            rows.push_back({row->GetTypeHash(), row->GetBuildingType()});
        return rows;
    }

    std::vector<Governor> Governors() const override {
        std::vector<Governor> rows;
        for (const auto* row : GameCore::Definitions::GetGovernorDefinitions())
            rows.push_back({row->GetTypeHash(), row->GetTraitType()});
        return rows;
    }

    Hashes Policies() const override {
        Hashes rows;
        for (const auto* row : GameCore::Definitions::GetPolicyDefinitions()) rows.push_back(row->GetTypeHash());
        return rows;
    }

    // Each government references its Government_SlotCounts rows, as
    // Player::Culture::BuildSlots (0x2a74960) walks them.
    std::vector<Government> Governments() const override {
        std::vector<Government> rows;
        for (const auto* row : GameCore::Definitions::GetGovernmentDefinitions()) {
            Government government{row->GetTypeHash(), {}};
            for (const auto* const& slots : row->GetGovernmentSlotsReference()) {
                const auto* slot = slots->GetSlotReference();
                government.slotTypes.push_back(slot ? slot->GetTypeName() : nullptr);
            }
            rows.push_back(government);
        }
        return rows;
    }

    std::vector<Row> Districts() const override {
        std::vector<Row> rows;
        for (const auto* row : GameCore::Definitions::GetDistrictDefinitions())
            rows.push_back({row->GetTypeHash(), row->GetDistrictType()});
        return rows;
    }

    std::vector<Project> Projects() const override {
        std::vector<Project> rows;
        for (const auto* row : GameCore::Definitions::GetProjectDefinitions())
            rows.push_back({row->GetTypeHash(), row->IsSpaceRace(), row->IsWMD()});
        return rows;
    }

    Hashes GreatPersonClasses() const override {
        Hashes rows;
        for (const auto* row : GameCore::Definitions::GetGreatPersonClassDefinitions())
            rows.push_back(row->GetTypeHash());
        return rows;
    }

    std::vector<Row> Features() const override {
        std::vector<Row> rows;
        for (const auto* row : GameCore::Definitions::GetFeatureDefinitions())
            rows.push_back({row->GetTypeHash(), row->GetFeatureType()});
        return rows;
    }

    std::vector<Operation> UnitOperations() const override {
        std::vector<Operation> rows;
        for (const auto* row : GameCore::Definitions::GetUnitOperationDefinitions())
            rows.push_back({row->GetTypeHash(), row->GetCategoryInUI(), row->GetBaseProbability()});
        return rows;
    }

    std::vector<Row> UnitPromotionClasses() const override {
        std::vector<Row> rows;
        for (const auto* row : GameCore::Definitions::GetUnitPromotionClassDefinitions())
            rows.push_back({row->GetTypeHash(), row->GetPromotionClassType()});
        return rows;
    }

    // IGame::lGetReligion (0x2cb2d10) returns nil without a game.
    std::optional<int> ReligionCount() const override {
        if (!GameCore::Context::Globals::GetGame()) return std::nullopt;
        return static_cast<int>(GameCore::Game::Religion::Get().GetReligions().size());
    }

    // IGame::lIsVictoryEnabled (0x2cb2dc0) hashes a string argument.
    bool IsVictoryEnabled(const char* type) const override {
        auto* game = GameCore::Context::Globals::GetGame();
        const auto victory = static_cast<GameCore::VictoryTypes>(static_cast<int>(GameCore::Utilities::MakeHash(type)));
        return game->GetVictoryManager().IsVictoryEnabled(victory);
    }

    int MapResourceCount(Hash hash) const override {
        return GameCore::Context::Globals::GetMap()->GetResourceCount(static_cast<GameCore::ResourceTypes>(hash));
    }

    std::vector<int> AliveMajors() const override {
        std::vector<int> ids;
        for (const auto* player : GameCore::Player::Manager::GetInstance().GetAliveMajors())
            ids.push_back(static_cast<int>(player->GetID()));
        return ids;
    }

    bool HasDiplomacy(int player) const override { return Player(player) != nullptr; }

    bool HasMet(int player, int other) const override {
        return Player(player)->GetDiplomacy().HasMet(static_cast<GameCore::PlayerTypes>(other));
    }

    bool HasCulture(int player) const override { return Player(player) != nullptr; }

    // Args::toValue casts the Lua number straight to the enum, so the
    // policy queries receive row hashes rather than indices.
    bool IsPolicyUnlocked(int player, Hash policy) const override {
        return Player(player)->GetCulture().IsPolicyUnlocked(PolicyArgument(policy));
    }

    bool IsPolicyObsolete(int player, Hash policy) const override {
        return Player(player)->GetCulture().IsPolicyObsolete(PolicyArgument(policy));
    }

    bool HasGreatPeople() const override { return GameCore::Context::Globals::GetGame() != nullptr; }

    bool IsClassAvailable(int index) const override {
        return GameCore::Game::GreatPeople::Get().IsClassAvailable(static_cast<GameCore::GreatPersonClassTypes>(index));
    }

private:
    static std::optional<int> EraChronology(const char* era) {
        if (!era) return std::nullopt;
        const auto* row = GameCore::Definitions::GetEraDefinitions().Find(era);
        if (!row) return std::nullopt;
        return row->GetChronologyIndex();
    }

    static GameCore::PolicyTypes PolicyArgument(Hash policy) {
        return static_cast<GameCore::PolicyTypes>(static_cast<int>(policy));
    }

    // IPlayer::GetPlayerInstance (0x2cd3130): the methods of Players[id]
    // return nil before player initialization or for an invalid player.
    static const GameCore::Player::Instance* Player(int id) {
        auto& players = GameCore::Player::Manager::GetInstance();
        const auto player = static_cast<GameCore::PlayerTypes>(id);
        if (!players.IsInitialized() || !players.IsValid(player)) return nullptr;
        return &players.GetPlayer(player);
    }
};

// The script state Scripting::Manager would hold for WorldCongress.lua.
std::unique_ptr<Script> g_script;

} // namespace

void Load() {
    static const NativeGame game;
    g_script.reset(new Script(game));
}

void Unload() { g_script.reset(); }

Script* Get() { return g_script.get(); }

} // namespace Host::Scripting::WorldCongress
