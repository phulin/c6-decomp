#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Message/Signal.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/IndexList.hpp"
#include "GameEffects/FactoryRepository.hpp"
#include "Types/VectorErase.hpp"
#include "FAutoVariable.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "FixedPointT.hpp"
#include "GameCore/PlotCoord.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"

#include <deque>
#include <map>
#include <stdexcept>
#include <string>

namespace {
void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
}

void collections() {
    struct Row {
        int id;
        unsigned hash;
        int GetDatabaseRowId() const { return id; }
        unsigned GetTypeHash() const { return hash; }
        int GetCollectionIndex() const { return id + 100; }
    };
    GameCore::Definition::DefinitionCollectionWithTypeIndex<Row> rows;
    rows.reserve(4);
    rows.push_back(nullptr);
    rows.push_back(std::make_unique<Row>(1, UINT32_MAX));
    rows.push_back(std::make_unique<Row>(2, 0));
    rows.push_back(std::make_unique<Row>(3, UINT32_MAX));
    check(rows.Find(0u) == rows.AtRow(1), "primary index wins over an equal hash");
    check(rows.FindIndex(UINT32_MAX) == 103 && rows.FindIndex(10u) == -1,
          "unsigned hash lookup takes the newest equal entry");
    GameCore::Definition::DefinitionReferenceCollection<Row> view;
    view.push_back(rows.At(2));
    view.push_back(nullptr);
    view.push_back(rows.At(2));
    check(view.Contains(nullptr) && view.At(0) == view.At(2) && view.GetCount() == 3, "reference identity");
    view = {};
    check(rows.AtRow(3) == rows.At(2), "reference release leaves ownership unchanged");
    rows.clear();
    check(!rows.Find(UINT32_MAX) && rows.begin() == rows.end(), "clear both indexes");
}

struct Catalog {
    unsigned size = 2;
    unsigned GetCount() const { return size; }
};
Catalog catalog;
const Catalog& get_catalog() { return catalog; }

void indexes() {
    GameCore::IndexList<bool, Catalog, get_catalog> flags(true);
    flags[-1] = false;
    check(flags[1] && !flags[9], "invalid writes share only the fallback");
    flags.Reset();
    check(!flags[1] && !flags[-1], "numeric reset clears fallback and values");
    enum class Improvement { none, farm };
    GameCore::IndexList<Improvement, Catalog, get_catalog> kinds(Improvement::farm);
    kinds[0] = Improvement::none;
    catalog.size = 3;
    kinds.Reset();
    check(kinds.IsValidIndex(2) && kinds[0] == Improvement::farm && kinds[2] == Improvement::farm,
          "enum reset refills from fallback after catalog growth");
    GameCore::IndexList<std::unique_ptr<int>, Catalog, get_catalog> owned;
    owned.Reset();
    owned[1] = std::make_unique<int>(10);
    owned.Reset();
    check(owned.IsValidIndex(1) && !owned[1], "move-only values replaced on reset");
}

void dispatch() {
    struct Collect {
        using CollectorResult = std::string;
        std::string result;
        bool operator()(char value) {
            result.push_back(value);
            return value != '!';
        }
        const std::string& Result() const { return result; }
    };
    using Signal = GameCore::Message::Signal<char(int), Collect>;
    Signal::CallbackFunction initial = [](int) { return 'a'; };
    Signal signal(initial);
    initial = {};
    check(signal.Dispatch(0) == "a" && signal.GetSubscriptionCount() == 0,
          "constructor copies the initial callback outside the subscription count");
    GameCore::Message::Handle first;
    first = signal.Subscribe([&](int) {
        first.Unsubscribe();
        return 'b';
    });
    auto stop = signal.Subscribe([](int x) { return x ? '!' : 'c'; });
    auto last = signal.Subscribe([](int) { return 'd'; });
    check(signal.Dispatch(1) == "ab!" && signal.GetSubscriptionCount() == 2,
          "self-removal and collector stop during dispatch");
    check(signal.Dispatch(0) == "acd", "collector resets and sentinel remains subscribed");
}

void ordering() {
    const int initial[] = {1, 2, 3};
    GameCore::Utilities::Queue<int> queue(initial, 3);
    queue.InsertAt(1, 4);
    check(queue.Move(0, 3) && queue.Move(2, 1) && queue.Swap(0, 3), "both shift directions and swap");
    check(!queue.Move(0, 0) && !queue.Swap(1, 4), "reject equal and invalid indices");
    queue.RemoveAt(99);
    check(queue.toString([](int n) { return std::to_string(n); }) == "{(1), (3), (2)}",
          "past-end removal still pops the tail");
    GameCore::Utilities::WeightedVector<std::string, 1> choices;
    choices.push_back("low", -1);
    choices.push_back("first", 3);
    auto i = choices.push_back("second", 0);
    choices.SetWeight(i, 3);
    choices.StableSortItems();
    check(choices.GetElement(0) == "first" && choices.GetElement(1) == "second" &&
          choices.GetElement(2) == "low", "stable descending signed weight");
}

void regions() {
    struct Plot { unsigned region; int score; };
    Plot other{0, 9}, first{1, 5}, second{1, 1};
    const Plot* plots[] = {nullptr, &other, &first, &second, &first};
    GameCore::AI::RegionEvaluator<int, int, Plot> state;
    state.Initialize(3, 1, [](const Plot* plot, int& site, int& scratch) {
        site = plot->score + scratch++;
        return plot->score == 5;
    }, [](unsigned) { return std::optional{2u}; }, [](int& s) { s = 2; });
    state.Execute(plots, [](const Plot& plot) { return plot.region; });
    check(state.IsReady() && state.HasLocation() && state.sites == std::vector{4, 7} &&
          state.Scratchpad() == 4, "bounded scan of eligible plots retains earlier success");
    state.Reset();
    check(!state.IsReady() && state.HasLocation() && state.back() == 7, "reset only clears readiness");
    state.InitializeFromLoad({});
    state.Execute(plots, [](const Plot& plot) { return plot.region; });
    check(state.IsReady() && !state.HasLocation() && state.back() == 0, "no callback clears stale results");
}

void queues() {
    using Queue = GameCore::Utilities::Queue<int>;
    std::vector<int> rows{1, 2, 1};
    Queue::RemoveByValue(rows, 1);
    check(rows == std::vector{2, 1}, "first equal element only");
    Queue::PushFront(rows, 1);
    Queue::Remove(rows, &rows.back());
    check(rows == std::vector{1, 2}, "remove exact address");
    Queue::PushBack(rows, 1);
    const int excluded[] = {1};
    Queue::Remove(rows, excluded + 0); // A foreign address is never a match.
    check(Queue::GetSize(rows) == 3, "foreign slot");
    Queue::Remove(rows, std::span<const int>(excluded));
    check(Queue::GetSize(rows) == 1 && *Queue::Front(rows) == 2, "all excluded values");
    Queue::PopFront(rows);
    check(!Queue::Front(rows) && !Queue::GetAt(rows, 0), "empty queue");
    using Strings = Simulation::Types::Vector<std::string>;
    std::vector<std::string> names{"a", "b"};
    check(Strings::Erase(names, 2) == names.end(), "out of range erase");
    check(*Strings::Erase(names, 0) == "b", "erase successor");
    std::string fallback;
    GameCore::IndexList<std::string>::At(names, UINT32_MAX, fallback) = "missing";
    check(fallback == "missing" && names.front() == "b", "writable fallback");
}

void fixedPointArithmetic() {
    using Q8 = FixedPointT<8>;
    constexpr auto low = Q8::FromRaw(INT32_MIN);
    constexpr auto high = Q8::FromRaw(INT32_MAX);
    constexpr auto negative = Q8::FromRaw(-257);
    constexpr auto tick = Q8::FromRaw(1);

    Q8 value{negative};
    const Q8 copy{value};
    value.SetRaw(1);
    check(copy == negative && value != copy && &(value = copy) == &value && value == negative,
          "copies preserve the signed raw word independently");
    check(low <= high && high >= low && copy <= value && copy >= value && !(tick <= negative) && !(low >= tick),
          "signed inclusive raw comparisons");
    check(Q8{}.IsZero() && Q8{}.IsPositive() && !tick.IsZero() && !negative.IsPositive() &&
          negative.IsPositive(0) && !tick.IsPositive(INT32_MIN), "both sign tests include zero");
    check(negative.Floor() == -2 && negative.Ceil() == -1 && Q8{-1}.Ceil() == -1 &&
          tick.Floor() == 0 && tick.Ceil() == 1 && low.Ceil() == -8388608 && high.Ceil() == 8388608,
          "ceiling increments the signed whole part only for fractional values");
    check(negative.AsFloat() == -1.00390625f && tick.AsFloat() == 0.00390625f &&
          high.AsFloat() == 8388608.0f, "add the unsigned fractional byte at float precision");

    check((negative * tick).raw == -2 && (high * Q8{2}).raw == -2 && (low * Q8{-1}) == low,
          "multiply shifts before narrowing and rounds negative fractions down");
    check(&(value /= Q8{2}) == &value && value.raw == -128 && (value /= value) == Q8{1},
          "division truncates toward zero and accepts an aliased divisor");
    value = high;
    check((value /= tick).raw == -256, "division keeps the low quotient word");

    bool overflow = false;
    check(negative.ScaleByPercentage(Q8{50}, &overflow).raw == -128 &&
          Q8{100}.ScaleByPercentageClamped(tick, &overflow) == tick &&
          low.ScaleByPercentage(Q8{100}, &overflow) == low &&
          high.ScaleByPercentageClamped(Q8{100}, &overflow) == high && !overflow,
          "divide by exactly 25600 before narrowing and accept both limits");
    check(low.ScaleByPercentage(Q8{-100}, &overflow) == low && overflow &&
          tick.ScaleByPercentage(Q8{}, &overflow).IsZero() && overflow,
          "unclamped positive overflow wraps and remains reported");
    overflow = false;
    check(low.ScaleByPercentage(Q8{200}, &overflow).IsZero() && overflow &&
          high.ScaleByPercentage(Q8{200}, nullptr).raw == -2, "negative overflow and optional reporting");
    overflow = false;
    check(low.ScaleByPercentageClamped(Q8{200}, &overflow) == low && overflow &&
          tick.ScaleByPercentageClamped(Q8{100}, &overflow) == tick && overflow &&
          low.ScaleByPercentageClamped(Q8{-100}, nullptr) == high, "clamp both signs with sticky reporting");
    overflow = false;
    check(negative.ScaleByPercentageInvertedClamped({}, &overflow) == negative &&
          negative.ScaleByPercentageInvertedClamped(Q8{-200}, &overflow).raw == 128 &&
          tick.ScaleByPercentageInvertedClamped(tick, &overflow) == Q8{100} && !overflow,
          "inverse scaling copies on zero and divides by the signed raw percentage");
    check(high.ScaleByPercentageInvertedClamped(tick, &overflow) == high && overflow &&
          negative.ScaleByPercentageInvertedClamped({}, &overflow) == negative && overflow &&
          low.ScaleByPercentageInvertedClamped(tick, nullptr) == low, "inverse saturation and sticky zero path");
}

void numeric() {
    using Q8 = FixedPointT<8>;
    static_assert(Q8{}.GetRaw() == 0);
    static_assert(Q8{1}.GetRaw() == 256 && Q8{-3}.GetRaw() == -768);
    static_assert(Q8{0x00800000}.GetRaw() == INT32_MIN && Q8{0x01000001}.GetRaw() == 256);
    static_assert(Q8::FromRaw(-257).GetRaw() == -257 && Q8::FromRaw(-257).AsInt() == -2);
    Q8 assigned;
    check(&(assigned = -3) == &assigned && assigned == Q8{-3}, "integer construction delegates to assignment");
    check(&(assigned = -1.0001f) == &assigned && assigned == Q8{-1.0001f} &&
          assigned.GetRaw() == -257 && Q8(1.5f).GetRaw() == 384, "float construction retains fractions");
    check(Q8::AsInt(-1) == -1 && Q8::Round(-128) == 0 && Q8::Round(-129) == -1, "negative half");
    check(Q8::FromFloat(-1.25f) == -320, "negative fraction");
    bool overflow = false;
    check(Q8::FromRaw(-257).AddClamped(Q8{1}, &overflow).GetRaw() == -1 && !overflow,
          "addition preserves fractional bits");
    check(Q8::FromRaw(INT32_MIN).AddClamped(Q8::FromRaw(-1), &overflow).GetRaw() == INT32_MIN &&
          overflow, "negative clamp preserves raw limit");
    overflow = false;
    check(Q8::AddClamped(INT32_MAX, 1, &overflow) == INT32_MAX && overflow, "positive clamp");
    check(Q8::AddClamped(2, 3, &overflow) == 5 && overflow, "sticky overflow");
    GameCore::TPlotCoord2<Q8> point{Q8{2}, Q8::FromRaw(128)};
    Q8* first = point;
    first->raw = -256;
    check(point == GameCore::TPlotCoord2<Q8>{Q8{-1}, Q8::FromRaw(128)}, "coordinate conversion aliases x");
    Simulation::Diplomacy::DiplomaticRelationship<bool> relation;
    check(!relation.value.has_value() && relation.game_turn == -1, "unset relationship before manager assignment");
    GameCore::TPlotCoord2<std::int16_t> p{INT16_MAX, 0};
    p += {1, -1};
    check(p.x == INT16_MIN && p.y == -1, "coordinate width");
}

void slots() {
    using Slots = RecycledIDContainer<int>;
    std::map<unsigned, int> entries{{2, 41}};
    check(Slots::Find(entries, 0x90002) == &entries.begin()->second, "ignore stale generation");
    check(!Slots::Find(entries, UINT32_MAX) && !Slots::Find(entries, 1), "invalid slot");
    std::uint32_t capacity = 0;
    std::deque<std::uint16_t> free;
    Slots::AddBlock(capacity, free);
    check(free.front() == 0 && free.back() == 7 && capacity == 8, "free slot order");
    check(Slots::Capacity(9, "overflow") == 16, "round up to block");
    bool failed = false;
    try { Slots::Capacity(65537, "overflow"); } catch (const std::length_error&) { failed = true; }
    check(failed, "slot bit limit");
}

void draws() {
    using Weighted = GameCore::Utilities::WeightedVector<int, 1>;
    Weighted choices{{{7, 0}, {8, 65537}}};
    unsigned calls = 0;
    const auto value = choices.ChooseByWeight([&](std::uint16_t bound, const char*) {
        ++calls;
        check(bound == 1, "16-bit bound");
        return 0;
    }, "test");
    check(value == 8 && calls == 1, "zero weight skipped with a single draw");
}

void callbacks() {
    struct Plot { int region; };
    const std::vector<Plot> plots{{1}, {2}, {1}, {1}};
    std::vector<int> sites(2);
    bool found = false, complete = false;
    int calls = 0;
    GameCore::AI::RegionEvaluator<int>::Execute(1, sites, found, complete, plots,
        [&](int i, int& site, int& scratch) {
            ++calls;
            site = 10 - i + scratch++;
            return i == 0;
        });
    check(found && complete && calls == 2 && sites == std::vector{9, 10}, "bounded region scan");
    int value = 3;
    int observed = 0;
    FAutoVariable<int>::Edit(value, [&](int prior) { observed = prior; }) = 4;
    check(observed == 3 && value == 4, "mark before edit");
    GameEffects::FactoryRepository<unsigned, std::shared_ptr<int>> repo;
    repo.Register(10, std::make_shared<int>(42));
    auto retained = repo.Find(10);
    repo.entries.clear();
    check(!repo.Find(10) && *retained == 42, "factory lookup transfers shared ownership");
    std::map<unsigned, std::shared_ptr<int>> factories;
    using Repo = GameEffects::FactoryRepository<unsigned, std::shared_ptr<int>>;
    check(!Repo::Register(factories, 1, {}) && Repo::Register(factories, 1, std::make_shared<int>(2)),
          "reject null factory");
    check(!Repo::Register(factories, 1, std::make_shared<int>(3)) && *factories.at(1) == 2,
          "retain first factory");
}
} // namespace

int main() {
    collections();
    indexes();
    dispatch();
    ordering();
    regions();
    queues();
    numeric();
    fixedPointArithmetic();
    slots();
    draws();
    callbacks();
}
