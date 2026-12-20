#include "PlayerArchiveFixture.hpp"
#include "Serialization/MessageStream.hpp"
#include "PlotRows.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/PlayerEconomyStream.hpp"
#include "Serialization/PlayerStream.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "ConstructionFixture.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace {
using namespace Simulation;
namespace init = Initialization;
using init::Hash;
using init::Id;
using init::ResourcesStream;
using init::TreasuryStream;
using MessageStream::Read;
using MessageStream::Write;

void check(bool value, const char* reason) {
    if (!value) throw std::runtime_error(reason);
}

template<class F>
void reject(F operation) {
    try { operation(); }
    catch (const std::invalid_argument&) { return; }
    catch (const std::runtime_error&) { return; }
    throw std::runtime_error("expected economy stream failure");
}

template<class... T>
std::string bytes(T... values) {
    std::ostringstream out;
    (Write(out, values), ...);
    return out.str();
}

constexpr Hash first = 0x9bbbbbbb, second = 0x44444444, unknown = 0x88888888;
constexpr Hash improvements[]{first, second};
constexpr GoldDealKey deal{0x80001234, 0xabcdef01};

void deal_key() {
    std::stringstream wire;
    TreasuryStream::WriteDeal(wire, deal);
    check(wire.str() == bytes(deal.first, deal.second), "unsigned deal pair");
    GoldDealKey key{};
    TreasuryStream::ReadDeal(wire, key);
    check(key == deal && wire.peek() == EOF, "deal key read");
    wire.setstate(std::ios::badbit);
    reject([&] { TreasuryStream::WriteDeal(wire, deal); });
    std::istringstream bad(bytes(1, std::uint8_t{2}));
    reject([&] { TreasuryStream::ReadDeal(bad, key); });
    check(key == GoldDealKey{1, deal.second}, "deal field order on truncation");
}

std::string gold_record(Id version) {
    auto body = bytes(version, -101, 102);
    if (version >= 9) body += bytes(-103);
    if (version >= 2) body += bytes(104);
    body += bytes(105);
    if (version >= 3) body += bytes(-106);
    if (version >= 7) body += bytes(107);
    if (version >= 8) body += bytes(108);
    if (version >= 5) body += bytes(-109);
    if (version >= 10) body += bytes(-110);
    if (version >= 4) body += bytes(2, first, -111, second, 112);
    if (version >= 6) body += bytes(2, deal.first, deal.second, deal.first, deal.second);
    return body;
}

void gold() {
    Test::PlayerArchiveFixture sync;
    GameCore::Player::Treasury t{0, &sync};
    t.Initialize(0, true);
    const auto archive_id = t.archive_id;
    TreasuryStream stream{t, improvements};
    TreasuryInputs inputs;
    inputs.deal_items[deal] = {1, 0, 7};
    int signals = 0;
    t.gold_signal = [&](Id, Id) { ++signals; };
    t.gold_report = [&](Id) { ++signals; };
    for (Id version = 10; version; --version) {
        std::istringstream input(gold_record(version) + "!");
        stream.ReadTreasury(input);
        check(input.get() == '!' && t.GetGoldBalance() == -101 && t.GetGoldRateChange() == 102 &&
              t.GetLastIncomeExcludingTrade() == (version >= 9 ? -103 : 0) &&
              t.GetBankruptcyAmenities() == (version >= 2 ? 104 : 0) &&
              t.GetMaintDiscountPerUnit() == 105 && t.GetUnitUpgradeDiscountPercent() == (version >= 3 ? -106 : 0) &&
              t.GetLeviedUnitUpgradeDiscountPercent() == (version >= 8 ? 108 : 0) &&
              t.GetLastIncome() == (version >= 5 ? -109 : 0) &&
              t.GetGoldInterestPercent() == (version >= 10 ? -110 : 0), "treasury scalar gates");
        check(t.GetGoldDispersalForImprovmenet(0) == (version >= 4 ? -111 : 0) &&
              t.GetGoldDispersalForImprovmenet(1) == (version >= 4 ? 112 : 0) &&
              t.GetGoldYield(inputs) == 102 + 14 * 256, "deals retain duplicates and survive pre-v6 reads");
        std::ostringstream out;
        stream.WriteTreasury(out);
        if (version == 10) check(out.str() == gold_record(10), "treasury field order");
        if (version < 7) check(out.str().substr(28, 4) == bytes(0), "legacy scalar fallback");
    }
    check(!signals && t.archive_id == archive_id && sync.active->GetID() == archive_id &&
          sync.value<FixedPointT<8>>("m_xGoldBalance").raw == -101 &&
          sync.value<FixedPointT<8>>("m_xGoldRateChange").raw == 102,
          "silent load updates registered values and preserves the archive binding");

    t.ChangeGoldDispersalForImprovement(0, 70 - t.GetGoldDispersalForImprovmenet(0));
    t.ChangeGoldDispersalForImprovement(1, 80 - t.GetGoldDispersalForImprovmenet(1));
    auto patch = gold_record(10).substr(0, 44) + bytes(3, second, 123, unknown, 99, 1, 0, 0);
    std::istringstream input(patch);
    stream.ReadTreasury(input);
    check(t.GetGoldDispersalForImprovmenet(0) == 70 && t.GetGoldDispersalForImprovmenet(1) == 0 &&
          t.GetGoldYield(inputs) == 102, "partial improvement list, unknown key and empty deals");
    std::ostringstream bad;
    bad.setstate(std::ios::badbit);
    reject([&] { stream.WriteTreasury(bad); });
    const auto full = gold_record(10);
    for (std::size_t i = 0; i < full.size(); ++i) {
        std::istringstream truncated(full.substr(0, i));
        reject([&] { stream.ReadTreasury(truncated); });
    }
    check(!signals, "truncated treasury does not invoke balance observers");
}

struct Fixture : Test::ConstructionFixture {
    GameCore::Player::Instance& player = game.players[0];
    init::GrantPlayer& grant = grants.State(0);
    GameCore::Player::Influence influence;
    Test::PlayerArchiveFixture sync;
    GameCore::Player::Resources resources{Economic{100},
        {GameCore::Definition::Resource_Consumption{true, 0, 2, 50}, std::nullopt}, {}, &sync};
    PlayerUpkeep upkeep{techs, grant.techs, grant.treasury, culture, grant.culture, influence, resources};
    ResourcesStream stock{resources, defs};
    TreasuryStream gold{grant.treasury, improvements};

    Fixture() {
        game.InitializePlayerManager();
        game.AllocateInstance(0);
        player.game = &game;
        player.upkeep = &upkeep;
        defs.resources[0].hash = first;
        defs.resources[1].hash = second;
        resources.Initialize(player, viewer);
        gameplay.Initialize(318);
    }
};

void city_resource(Fixture& f) {
    std::stringstream wire;
    const CityResource row{0xf0000001, 1};
    f.stock.WriteCityResource(wire, row);
    check(wire.str() == bytes(row.city, second), "resource allocation uses type hash");
    CityResource restored{};
    f.stock.ReadCityResource(wire, restored);
    check(restored == row && wire.peek() == EOF, "allocation read");
    wire.setstate(std::ios::badbit);
    reject([&] { f.stock.WriteCityResource(wire, row); });
    std::istringstream input(bytes(432, unknown, 123));
    f.stock.ReadCityResource(input, restored);
    check(restored == CityResource{432, -1}, "unknown resource keeps city ID");
    reject([&] { f.stock.ReadCityResource(input, restored); });
    check(restored.city == 123, "short allocation read order");
}

void rates(Fixture& f) {
    f.resources.ChangeAccumulatedResourcesPerTurn(0, 7);
    std::istringstream in(bytes(3, second, 730, unknown, 17, 1, -257) + "!");
    f.stock.ReadRates(in);
    check(f.resources.GetResourceAccumulationPerTurn(0) == 0 &&
          f.resources.GetResourceAccumulationPerTurn(1) == -257 && in.get() == '!',
          "rate list reset, unknown definition and duplicate");
    std::ostringstream out;
    f.stock.WriteRates(out);
    check(out.str() == bytes(2, first, 0, second, -257), "rate list Q8 and definition order");
    out.setstate(std::ios::badbit);
    reject([&] { f.stock.WriteRates(out); });
    std::istringstream short_rate(bytes(1, first));
    reject([&] { f.stock.ReadRates(short_rate); });
    check(f.resources.GetResourceAccumulationPerTurn(1) == 0, "rate list reset before truncated row");
}

std::string resource_record(Id version, Id reserved = 4) {
    auto body = bytes(version);
    if (version <= 1) body += bytes(2, first, 77, second, 78);
    if (version >= 3) body += bytes(2, first, true, second, false);
    if (version >= 4) body += bytes(1);
    if (version >= 5) body += bytes(-2);
    if (version >= 8) body += bytes(true);
    if (version >= 10) body += bytes(3);
    if (version >= 6) body += bytes(2, first, 3, 7, -8, 9, second, 3, -10, 11, 12);
    auto list = [&](Id a, Id b) { body += bytes(2, first, a, second, b); };
    if (version >= 9) list(-257, 509);
    if (version >= 7) body += bytes(2, 43, second, 42, first);
    if (version >= 9) list(reserved, 5);
    if (version >= 11) {
        list(13, -14);
        list(-15, 16);
    }
    if (version >= 12) {
        list(-17, 18);
        list(19, -20);
        list(21, -22);
    }
    if (version >= 13) list(23, 24);
    if (version >= 14) list(25, -26);
    if (version >= 15) {
        list(-271, 280);
        list(291, -301);
    }
    return body;
}

void stockpile(Fixture& f) {
    auto& r = f.resources;
    const auto archive_id = r.archive_id;
    const CityResource assignments[]{{43, 1}, {42, 0}};
    for (Id v = 16; v; --v) {
        std::istringstream in(resource_record(v) + "!");
        f.stock.ReadResources(in);
        check(f.sync.active->GetID() == archive_id &&
              f.sync.value<eastl::vector<int>>("m_iExportResourceExtracted")[0] == (v >= 12 ? -17 : 0),
              "resource stream reuses the live archive columns");
        check(in.get() == '!' && r.archive_id == archive_id && &r.GetPlayer() == &f.player &&
              f.viewer.unlocked[0] == (v >= 3) && !f.viewer.unlocked[1] &&
              r.extra_per_owned_luxury == (v >= 4) && r.extra_per_owned_bonus == (v >= 5 ? -2 : 0) &&
              r.IsFullAccessOneStrategic() == (v >= 8) && r.IsPreventHarvestResource() == (v >= 10),
              "versioned modifiers and visibility");
        check(r.GetResourceAmount(0, ResourceOwnership::Owned) == (v >= 9 ? 3 : v >= 6 ? 7 : 0) &&
              r.GetResourceAmount(0, ResourceOwnership::Imported) == (v >= 6 ? -8 : 0) &&
              r.GetResourceAmount(0, ResourceOwnership::Exported) == (v >= 6 ? 9 : 0) &&
              r.GetResourceAccumulationPerTurn(1) == (v >= 9 ? 509 : 0) &&
              std::ranges::equal(r.Assignments(), assignments), "ownership, rates and pre-v7 allocation fallback");
        check(r.IsBannedResource(0) == (v >= 11) && r.IsNoCapResource(1) == (v >= 11) &&
              r.GetResourceExportedExtracted(0) == (v >= 12 ? -17 : 0) &&
              r.GetResourceImportedExtracted(0) == (v >= 12 ? 19 : 0) &&
              r.GetFreeResourcesExtracted(0) == (v >= 12 ? 21 : 0) &&
              r.GetExtraAccumulationModifier(0) == (v >= 13 ? 23 : 0) &&
              r.GetResourceStockpileCap(0) == (v >= 14 ? 75 : 50) &&
              r.GetPowerResourceDemandPerTurn(1) == (v >= 15 ? -301 : 0), "versioned stockpile lists");
        std::ostringstream out;
        f.stock.WriteResources(out);
        if (v >= 15) check(out.str() == resource_record(16), "all resource fields in wire order");
        else check(out.str().ends_with(bytes(2, first, 0, second, 0, 2, first, 0, second, 0)),
                   "pre-v15 demand defaults");
    }

    std::istringstream negative(resource_record(16, -7));
    f.stock.ReadResources(negative);
    std::ostringstream converted;
    f.stock.WriteResources(converted);
    check(converted.str() == resource_record(16, 0), "reservations clamped, other signed fields retained");
    std::swap(f.defs.resources[0], f.defs.resources[1]);
    std::istringstream reordered(resource_record(16));
    f.stock.ReadResources(reordered);
    check(f.viewer.unlocked[1] && r.Stock()[1].amounts[0] == 7 && r.Stock()[0].reserved == 5 &&
          r.GetResourceAccumulationPerTurn(1) == -257 && r.Assignments()[0] == CityResource{43, 0} &&
          r.GetPowerResourceDemandPerTurn(0) == -301, "definition remapping across lists and allocations");
    std::swap(f.defs.resources[0], f.defs.resources[1]);

    std::istringstream partial(bytes(7, 1, unknown, true, 7, 8, 2, unknown, 2, -5, -6,
                                     first, 3, 9, 10, 11, 0) + "!");
    f.stock.ReadResources(partial);
    check(!f.viewer.unlocked[0] && r.Stock()[0].amounts[2] == 11 && r.Stock()[1].amounts[2] == 0 &&
          r.Assignments().empty() && partial.get() == '!', "discard unknown vectors and reset missing entries");
    std::istringstream invalid(bytes(6, 0, 0, 0, 1, second, 4, 1, 2, 3, 4));
    reject([&] { f.stock.ReadResources(invalid); });
    r.Stock()[0].reserved = 9;
    std::istringstream missing;
    reject([&] { f.stock.ReadResources(missing); });
    check(r.Stock()[0].reserved == 9, "version read precedes reset");
    std::istringstream version_only(bytes(16));
    reject([&] { f.stock.ReadResources(version_only); });
    check(r.Stock()[0].reserved == 0, "failed first array still follows reset");
    const auto full = resource_record(16);
    for (std::size_t i = 0; i < full.size(); ++i) {
        std::istringstream truncated(full.substr(0, i));
        reject([&] { f.stock.ReadResources(truncated); });
    }
    f.viewer.unlocked.clear();
    std::ostringstream out;
    reject([&] { f.stock.WriteResources(out); });
    check(out.str().empty(), "stale visibility binding rejected before write");
    f.resources.Reset();
    f.defs.resources.pop_back();
    reject([&] { f.stock.WriteResources(out); });
    std::istringstream body(full);
    reject([&] { f.stock.ReadResources(body); });
    check(body.tellg() == 0, "mismatched definitions rejected before read");
}

void player_body(Fixture& f) {
    using Part = init::PlayerPart;
    init::PlayerStream stream{f.config};
    GameCore::Player::Bonuses bonuses{f.player};
    init::PlayerRecords::Goodies goodies;
    init::PlayerRecords records{f.grant.movement.formations, goodies, bonuses};
    records.resources_stream = &f.stock;
    records.treasury_stream = &f.gold;
    auto& t = f.upkeep.treasury;
    auto& r = f.upkeep.resources;
    t.SetGoldBalance(3001);
    t.ChangeGoldDispersalForImprovement(1, 99);
    r.Stock()[1].amounts[0] = 11;
    f.viewer.unlocked[1] = true;
    r.ChangeImportResourceExtracted(0, 2);
    std::stringstream wire;
    auto write = [](Part part, std::ostream& out, const auto&) {
        Write(out, part);
        return part != Part::resources && part != Part::treasury;
    };
    auto read = [](Part part, std::istream& in, auto&) {
        Part stored;
        Read(in, stored);
        return stored == part && part != Part::resources && part != Part::treasury;
    };
    stream.WritePlayer(wire, f.player, records, write);
    t.Reset();
    r.Reset();
    stream.ReadPlayer(wire, f.player, records, read);
    check(wire.peek() == EOF && f.player.GetTreasury()->GetGoldBalance() == 3001 &&
          t.GetGoldDispersalForImprovmenet(1) == 99 && f.viewer.unlocked[1] &&
          f.player.GetResources()->GetAvailableResourceAmount(1) == 11, "bound player records");
    r.IncrementAccumulatedResources({});
    check(r.GetAvailableResourceAmount(0) == 2, "activation uses restored extraction");
    GameCore::Player::Treasury other{0};
    TreasuryStream wrong{other, improvements};
    records.treasury_stream = &wrong;
    std::stringstream untouched("!");
    reject([&] { stream.WritePlayer(untouched, f.player, records, write); });
    records.treasury_stream = nullptr;
    f.player.upkeep = nullptr;
    reject([&] { stream.ReadPlayer(untouched, f.player, records, read); });
    f.player.upkeep = &f.upkeep;
    check(untouched.str() == "!" && untouched.tellg() == 0, "check live manager identity before IO");
}

// File offsets are for isolated component comparisons. These archives share the Granary catalog.
void archived(const std::filesystem::path& root) {
    const auto granary = root / "linux-granary-growth/native-1/action";
    const auto iron = root / "linux-iron-mine-stockpile/native-2/action";
    const auto plantation = root / "linux-plantation-luxury/native-1/action";
    std::ifstream sample(granary / "before-player-0-0.bin", std::ios::binary);
    auto keys = [&](int offset, Hash expected, int width) {
        sample.seekg(offset);
        Hash size;
        Read(sample, size);
        check(size == expected, "archived catalog size");
        std::vector<Hash> result(size);
        for (auto& key : result) {
            Read(sample, key);
            sample.ignore(width);
        }
        return result;
    };
    const auto catalogs = keys(46971 + 44, 42, 4);
    GameCore::AI::ValueManager defs{};
    for (Hash key : keys(36317 + 4, 52, 1)) defs.resources.push_back(PlotRows::resource({key, 0, {}}));
    GameCore::Player::Instance player;
    PlotYield::Player viewer;
    GameCore::Player::Treasury t{0};
    GameCore::Player::Resources r{Economic{100}, std::vector<std::optional<GameCore::Definition::Resource_Consumption>>(defs.resources.size())};
    TreasuryStream treasury{t, catalogs};
    ResourcesStream resources{r, defs};
    std::size_t total = 0;
    int snapshots = 0;
    auto extract = [](std::ifstream& file, int start, int length) {
        file.seekg(start);
        std::string body(length, ' ');
        if (!file.read(body.data(), length)) throw std::runtime_error("missing archived economy record");
        return body;
    };
    auto compare = [&](const auto& dir, const char* label, Id owner, int stock, int gold, int allocations = 0) {
        const auto file_name = std::string(label) + "-player-" + std::to_string(owner) + "-0.bin";
        std::ifstream file(dir / file_name, std::ios::binary);
        const auto body = extract(file, stock, 5949 + 8 * allocations);
        const auto balance = extract(file, gold, 388);
        player.id = owner;
        r.Initialize(player, viewer);
        t.Initialize(owner, true);
        std::istringstream input(body + balance);
        resources.ReadResources(input);
        check(input.tellg() == std::streamoff(body.size()), "archived resources boundary");
        treasury.ReadTreasury(input);
        std::ostringstream output;
        resources.WriteResources(output);
        treasury.WriteTreasury(output);
        check(input.peek() == EOF && output.str() == body + balance, "archived economy bytes");
        total += body.size() + balance.size();
        ++snapshots;
    };
    for (const auto& dir : {granary, iron, plantation}) {
        compare(dir, "before", 1, 17144, 27798);
        compare(dir, "after", 1, 17144, 27802);
        compare(dir, "before", 62, 16888, 27542);
        compare(dir, "after", 62, 16892, 27550);
        compare(dir, "before", 63, 16888, 27542);
        compare(dir, "after", 63, dir == granary ? 17148 : 17516, dir == granary ? 27806 : 28174);
        compare(dir, "before", 0, dir == granary ? 36317 : 36321, dir == granary ? 46971 : 46975);
    }
    compare(granary, "after", 0, 36261, 46919);
    check(t.GetGoldBalance() == 6144 && t.GetLastIncome() == 1792, "Granary final income");
    compare(iron, "after", 0, 55389, 66043);
    check(r.GetAvailableResourceAmount(43) == 2 && r.GetResourceAccumulationPerTurn(43) == 512,
          "Iron Mine stock and rate");
    compare(plantation, "after", 0, 55387, 66077, 4);
    const CityResource assignments[]{{0x20001, 30}, {0x10000, 30}, {0x20001, 50}, {0x10000, 50}};
    check(std::ranges::equal(r.Assignments(), assignments), "Plantation allocation order");
    std::cout << "Matched " << snapshots * 2 << " current economy records (" << total << " bytes)\n";

    std::ifstream save(root / "saves/xp2-gamecore-stream.bin", std::ios::binary);
    auto old_resources = extract(save, 4952640, 4701);
    const auto old_treasury = extract(save, 4961623, 772);
    std::istringstream input(old_resources + old_treasury);
    resources.ReadResources(input);
    check(input.tellg() == 4701 && r.Assignments().size() == 54 && r.GetAvailableResourceAmount(43) == 1345,
          "legacy resource state");
    treasury.ReadTreasury(input);
    check(input.peek() == EOF && t.GetGoldBalance() == 1491130 && t.GetLastIncome() == 91274,
          "legacy treasury state");
    // Update the two versions, insert defaulted lists and scalars, and change
    // only the three negative reservation values in the old resource arrays.
    old_resources.replace(0, 4, bytes(16));
    constexpr std::size_t reserved = 4701 - 6 * 420;
    for (auto [i, value] : {std::pair{42, -40}, {43, -100}, {44, -20}}) {
        const auto pos = reserved + 8 + i * 8;
        check(old_resources.substr(pos, 4) == bytes(value), "legacy negative reservation");
        old_resources.replace(pos, 4, bytes(0));
    }
    for (int i = 0; i < 4; ++i) {
        old_resources += bytes(52);
        for (const auto& row : defs.resources) old_resources += bytes(row.hash, 0);
    }
    const auto updated = bytes(10) + old_treasury.substr(4, 8) + bytes(0) +
                         old_treasury.substr(12, 24) + bytes(0) + old_treasury.substr(36);
    std::ostringstream output;
    resources.WriteResources(output);
    treasury.WriteTreasury(output);
    check(output.str() == old_resources + updated, "legacy field conversion including 49 deal keys");
    std::cout << "Verified conversion of one version 12 Resources and one version 8 Treasury record\n";
}
} // namespace

int main(int argc, char** argv) try {
    Fixture f;
    const auto seed = f.gameplay.seed, calls = f.gameplay.calls, resets = f.gameplay.resets;
    deal_key();
    gold();
    city_resource(f);
    rates(f);
    player_body(f);
    stockpile(f);
    check(f.gameplay.seed == seed && f.gameplay.calls == calls && f.gameplay.resets == resets,
          "gameplay RNG changed during economy checks");
    if (argc == 2) archived(argv[1]);
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
