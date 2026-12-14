#include "GameCore/AI/region_evaluator.hpp"
#include "GameCore/Utilities/queue.hpp"
#include "GameCore/index_list.hpp"
#include "GameEffects/factory_repository.hpp"
#include "c6/Types/vector.hpp"
#include "c6/auto_variable.hpp"
#include "c6/fixed_point.hpp"
#include "c6/geometry.hpp"
#include "c6/recycled_id_container.hpp"
#include "c6/weighted/utilities_weighted_vector.hpp"

#include <deque>
#include <map>
#include <stdexcept>
#include <string>

namespace {
void check(bool result, const char* message) {
    if (!result) throw std::runtime_error(message);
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
    using Strings = c6::Types::Vector<std::string>;
    std::vector<std::string> names{"a", "b"};
    check(Strings::Erase(names, 2) == names.end(), "out of range erase");
    check(*Strings::Erase(names, 0) == "b", "erase successor");
    std::string fallback;
    GameCore::IndexList<std::string>::At(names, UINT32_MAX, fallback) = "missing";
    check(fallback == "missing" && names.front() == "b", "writable fallback");
}

void numeric() {
    using Q8 = c6::FixedPointT<8>;
    check(Q8::AsInt(-1) == -1 && Q8::Round(-128) == 0 && Q8::Round(-129) == -1, "negative half");
    check(Q8::FromFloat(-1.25f) == -320, "negative fraction");
    bool overflow = false;
    check(Q8::AddClamped(INT32_MAX, 1, &overflow) == INT32_MAX && overflow, "positive clamp");
    check(Q8::AddClamped(2, 3, &overflow) == 5 && overflow, "sticky overflow");
    c6::TPlotCoord2<std::int16_t> p{INT16_MAX, 0};
    p += {1, -1};
    check(p.x == INT16_MIN && p.y == -1, "coordinate width");
}

void slots() {
    using Slots = c6::RecycledIDContainer<int>;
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
    using Weighted = c6::weighted::WeightedVector<int, 1>;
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
    c6::FAutoVariable<int>::Edit(value, [&](int prior) { observed = prior; }) = 4;
    check(observed == 3 && value == 4, "mark before edit");
    std::map<unsigned, std::shared_ptr<int>> factories;
    using Repo = GameEffects::FactoryRepository<int>;
    check(!Repo::Register(factories, 1, {}) && Repo::Register(factories, 1, std::make_shared<int>(2)),
          "reject null factory");
    check(!Repo::Register(factories, 1, std::make_shared<int>(3)) && *factories.at(1) == 2,
          "retain first factory");
}
} // namespace

int main() {
    queues();
    numeric();
    slots();
    draws();
    callbacks();
}
