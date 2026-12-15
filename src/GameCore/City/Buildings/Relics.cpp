#include "GameCore/City/Buildings.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/City/Buildings/Relics.hpp"

#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Culture.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Simulation::Relics {
namespace {

Int add(Int a, Int b) {
    return static_cast<Int>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}

const Slot* lookup(const Buildings& city, Int building, Int slot) {
    if (slot < 0) return nullptr;
    for (const auto& row : city.works)
        if (row.building == building)
            return std::size_t(slot) < row.slots.size() ? &row.slots[slot] : nullptr;
    return nullptr;
}

Int first_free(const GameCore::City::GreatWorkBuilding& row, std::optional<Int> type = {}) {
    for (std::size_t i = 0; i < row.slots.size(); ++i)
        if (row.slots[i].work == -1 && (!type || row.slots[i].type == *type))
            return static_cast<Int>(i);
    return -1;
}

// Keep the existing identity view synchronized with the contents of this city.
void refresh_count(Buildings& city) {
    Int count = 0;
    for (const auto& row : city.works)
        for (const auto& slot : row.slots)
            count += slot.work != -1;
    city.city.great_works = count;
}

} // namespace

}

namespace GameCore::City {

GreatWorkBuilding::GreatWorkBuilding(Simulation::Relics::Int building, std::vector<Simulation::Relics::Slot> slots)
    : building(building), slots(std::move(slots)) {}

// Linux XP2 RVA 0x2863510
GreatWorkBuilding::GreatWorkBuilding(const GreatWorkBuilding& rhs) {
    building = rhs.building;
    slots = rhs.slots;
}

} // namespace GameCore::City

namespace Simulation::Relics {

// Linux XP2 RVA 0x2002b20
const std::vector<GameCore::City::GreatWorkBuilding>& Buildings::GetGreatWorkBuildings() const {
    return works;
}

// Linux XP2 RVA 0x2866ba0
Int Buildings::GetExtraGreatWorkSlotsAnyType(Int building) const {
    Int count = 0;
    for (const auto& row : extra)
        if (row.building == building) count = add(count, row.count);
    return count;
}

// Linux XP2 RVA 0x2866bf0
Int Buildings::GetExtraGreatWorkSlots(Int building, Int slot) const {
    for (const auto& row : extra)
        if (row.building == building && row.slot == slot) return row.count;
    return 0;
}

// Linux XP2 RVA 0x28640c0
void Buildings::AddGreatWorkSlots(Int building, const Rules& rules) {
    if (std::size_t(building) >= rules.buildings.size()) return;
    const auto& rows = rules.buildings[building].rows;
    if (rows.empty() && GetExtraGreatWorkSlotsAnyType(building) <= 0) return;
    GameCore::City::GreatWorkBuilding result{building};
    for (const auto& row : rows)
        if (row.type != -1 && row.count > 0)
            result.slots.insert(result.slots.end(), row.count, Slot{row.type});
    for (const auto& row : extra)
        if (row.building == building && row.count > 0)
            result.slots.insert(result.slots.end(), row.count, Slot{row.slot});
    works.push_back(std::move(result));
}

// Linux XP2 RVA 0x2864470
void Buildings::RemoveGreatWorkSlots(Int building) {
    std::erase_if(works, [&](const GameCore::City::GreatWorkBuilding& row) { return row.building == building; });
    refresh_count(*this);
}

// Linux XP2 RVA 0x2864ab0
void Buildings::ChangeExtraGreatWorkSlots(Int building, Int slot, Int delta, const Rules& rules) {
    const auto it = std::ranges::find_if(extra, [&](const Extra& row) {
        return row.building == building && row.slot == slot;
    });
    if (it == extra.end()) extra.push_back({building, slot, delta});
    else it->count = add(it->count, delta);
    if (delta != 0 && buildings.HasBuilding(building)) {
        RemoveGreatWorkSlots(building);
        AddGreatWorkSlots(building, rules);
    }
}

// Linux XP2 RVA 0x28665c0
Int Buildings::GetNumGreatWorkSlots(Int building) const {
    for (const auto& row : works)
        if (row.building == building) return static_cast<Int>(row.slots.size());
    return 0;
}

// Linux XP2 RVA 0x2866620
Int Buildings::GetGreatWorkInSlot(Int building, Int slot) const {
    const auto* found = lookup(*this, building, slot);
    return found ? found->work : -1;
}

// Linux XP2 RVA 0x28666b0
Int Buildings::GetGreatWorkSlotType(Int building, Int slot) const {
    const auto* found = lookup(*this, building, slot);
    return found ? found->type : -1;
}

// Linux XP2 RVA 0x2866740
Int Buildings::GetFreeSlot(Int building) const {
    for (const auto& row : works)
        if (row.building == building)
            if (const auto slot = first_free(row); slot != -1) return slot;
    return -1;
}

// Linux XP2 RVA 0x28667f0
Int Buildings::GetFreeSlotOfType(Int building, Int type) const {
    for (const auto& row : works)
        if (row.building == building)
            if (const auto slot = first_free(row, type); slot != -1) return slot;
    return -1;
}

// Linux XP2 RVA 0x28668b0
Int Buildings::GetNumFreeSlots(Int type) const {
    Int count = 0;
    for (const auto& row : works)
        for (const auto& slot : row.slots)
            count += slot.type == type && slot.work == -1;
    return count;
}

// Linux XP2 RVA 0x2866360
Int Buildings::GetNumGreatWorks(const Culture& game, Int object) const {
    Int count = 0;
    for (const auto& row : works) {
        for (const auto& slot : row.slots) {
            if (slot.work == -1) continue;
            if (object != -1) {
                const auto type = game.works.at(slot.work).type;
                const auto& defs = game.rules.definitions;
                if (std::size_t(type) >= defs.size() || defs[type].object != object) continue;
            }
            ++count;
        }
    }
    return count;
}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2977590
GreatWork::GreatWork() : type(-1), player(-1), turn(-1) {}

} // namespace GameCore::Game

namespace Simulation::Relics {

// Linux XP2 RVA 0x2978790
Int Culture::FindOrAddGreatWork(Int type) {
    for (Int i = 0; i < std::ssize(works); ++i)
        if (works[i].type == type) return i;
    GameCore::Game::GreatWork work;
    work.type = type;
    work.turn = current_turn;
    works.push_back(work);
    return static_cast<Int>(works.size() - 1);
}

}

namespace GameCore::Game {

// Linux XP2 RVA 0x29775b0
GreatWork::GreatWork(Simulation::Relics::Int type, Simulation::Relics::Int player, std::string name, Simulation::Relics::Int current_turn)
    : type(type), player(player), turn(current_turn), name(std::move(name)) {}

} // namespace GameCore::Game

namespace Simulation::Relics {

// Linux XP2 RVA 0x2978660
bool Culture::HasGreatWorkBeenCreated(Int type) const {
    return std::ranges::any_of(works, [&](const GameCore::Game::GreatWork& work) { return work.type == type; });
}

// Linux XP2 RVA 0x29794b0
bool Culture::IsValidObjectForSlot(Int slot, Int object) const {
    for (const auto& row : rules.valid)
        if (row.slot == slot && row.object == object) return true;
    return false;
}

// Linux XP2 RVA 0x2865ee0
bool Buildings::CanTradeGreatWorks(Int existing, Int traded, const Culture& game) const {
    for (const auto& row : works) {
        for (const auto& slot : row.slots) {
            if (slot.work != existing) continue;
            const auto type = game.works.at(traded).type;
            if (type != -1 && game.IsValidObjectForSlot(slot.type, game.rules.definitions.at(type).object))
                return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2866480
void Buildings::GetGreatWorks(const Culture& game, std::vector<Int>& output, Int object) const {
    for (const auto& row : works) {
        for (const auto& slot : row.slots) {
            if (std::size_t(slot.work) >= game.works.size()) continue;
            const auto type = game.works[slot.work].type;
            if (std::size_t(type) >= game.rules.definitions.size()) continue;
            const auto& definition = game.rules.definitions[type];
            if (definition.has_object_name && (object == -1 || definition.object == object))
                output.push_back(slot.work);
        }
    }
}

// Linux XP2 RVA 0x2867ae0
bool Buildings::IsBuildingThemedCorrectly(Int building, const Culture& game,
                                         const GameCore::Player::Culture* player) const {
    if (std::size_t(building) >= game.rules.buildings.size()) return true;
    const auto& def = game.rules.buildings[building];
    AutoTheme live;
    const auto* theme = auto_theme;
    if (!theme && player) {
        live = {player->GetAutoThemedBuilding(), player->GetAutoThemedBuildingsWithXSlots(),
                player->GetAutoThemedWondersWithXSlots()};
        theme = &live;
    }
    if (theme) {
        const auto it = std::ranges::find(works, building, &GameCore::City::GreatWorkBuilding::building);
        if (it != works.end()) {
            auto slots = GetExtraGreatWorkSlotsAnyType(building);
            for (const auto& row : def.rows) slots = add(slots, row.count);
            const auto threshold = def.wonder ? theme->wonders_with_slots
                                              : theme->buildings_with_slots;
            if (building == theme->building || slots >= threshold)
                return std::ranges::all_of(it->slots, [](const Slot& s) { return s.work != -1; });
        }
    }
    if (def.rows.size() != 1) return false;
    const auto& rule = def.rows.front();
    if (rule.tourism_multiplier <= 0 && rule.yield_multiplier <= 0) return false;
    std::vector<const GameCore::Game::GreatWork*> collection;
    for (const auto& row : works) {
        if (row.building != building) continue;
        for (const auto& slot : row.slots) {
            if (slot.work == -1) return false;
            collection.push_back(&game.works.at(slot.work));
        }
    }
    const auto& defs = game.rules.definitions;
    if (rule.unique_person) {
        for (std::size_t i = 0; i + 1 < collection.size(); ++i) {
            const auto type = collection[i]->type;
            if (type == -1 || !defs.at(type).person) continue;
            for (std::size_t j = i + 1; j < collection.size(); ++j) {
                const auto other = collection[j]->type;
                if (other != -1 && defs.at(type).person == defs.at(other).person) return false;
            }
        }
    }
    if (rule.unique_civs) {
        for (std::size_t i = 0; i < collection.size(); ++i)
            for (std::size_t j = i + 1; j < collection.size(); ++j)
                if (collection[j]->player != -1 && collection[i]->player == collection[j]->player)
                    return false;
    }
    if (collection.empty()) return !rule.same_object && !rule.same_eras;
    const auto first = collection.front()->type;
    if (rule.same_object && first != -1) {
        const auto object = defs.at(first).object;
        for (std::size_t i = 1; i < collection.size(); ++i)
            if (collection[i]->type == -1 || defs.at(collection[i]->type).object != object)
                return false;
    }
    if (rule.same_eras) {
        const auto era = defs.at(first).era;
        for (std::size_t i = 1; i < collection.size(); ++i)
            if (era == -1 || defs.at(collection[i]->type).era != era) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2866300
void Buildings::CheckForThemedBuilding(Int building, const Culture& game) const {
    if (IsBuildingThemedCorrectly(building, game) && game.themed) game.themed(*this, building);
}

// Linux XP2 RVA 0x28661e0
void Buildings::AddGreatWorkToSlot(Int work, Int building, Int slot, const Culture& game) {
    for (auto& row : works) {
        if (row.building != building) continue;
        if (slot < 0) slot = first_free(row);
        if (std::size_t(slot) >= row.slots.size()) return;
        row.slots[slot].work = work;
        refresh_count(*this);
        CheckForThemedBuilding(building, game);
        return;
    }
}

// Linux XP2 RVA 0x2865de0
bool Buildings::CanAddGreatWork(Int work, const Culture& game, Int* building) const {
    for (const auto& row : works) {
        for (const auto& slot : row.slots) {
            if (slot.work != -1) continue;
            const auto type = game.works.at(work).type;
            if (type == -1 || !game.IsValidObjectForSlot(slot.type, game.rules.definitions.at(type).object))
                continue;
            if (building) *building = row.building;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2866950
void Buildings::AddGreatWork(Int work, const Culture& game) {
    for (auto& row : works) {
        for (auto& slot : row.slots) {
            if (slot.work != -1) continue;
            const auto type = game.works.at(work).type;
            if (!game.IsValidObjectForSlot(slot.type, game.rules.definitions.at(type).object)) continue;
            slot.work = work;
            refresh_count(*this);
            CheckForThemedBuilding(row.building, game);
            return;
        }
    }
}

// Linux XP2 RVA 0x2a5a8f0
void Player::AddGreatWork(Int work) const {
    for (auto& city : cities) {
        if (!city.CanAddGreatWork(work, culture)) continue;
        city.AddGreatWork(work, culture);
        return;
    }
}

// Linux XP2 RVA 0x297aaa0
Int ChooseAtRandom(std::span<const Int> candidates, GameCore::Random& gameplay) {
    if (candidates.empty()) throw std::invalid_argument("empty relic candidate list");
    return GameCore::Utilities::WeightedVector<Int, 30>::ChooseAtRandom(candidates, gameplay);
}

// Linux XP2 RVA 0x2978a70
Int Culture::AddRelic(Buildings& city, Int building, Int slot, Hash source) {
    std::vector<Int> candidates;
    for (std::size_t index = 0; index < rules.definitions.size(); ++index) {
        const auto type = static_cast<Int>(index);
        const auto& def = rules.definitions[index];
        if (def.object != RelicObject() || HasGreatWorkBeenCreated(type)) continue;
        if (def.required_governor != -1) {
            if (source != governor || !city.governors ||
                !city.governors->HasGovernor(def.required_governor)) continue;
        } else if (source == governor) {
            continue;
        }
        candidates.push_back(type);
    }
    if (candidates.empty()) return -1;
    const auto type = ChooseAtRandom(candidates, gameplay);
    std::string name;
    switch (source) {
    case martyred_apostle: name = "LOC_RELIGION_MARTYRED_APOSTLE"; break;
    case tribal_village: name = "LOC_RELIC_TRIBAL_VILLAGE"; break;
    case city_state: name = "LOC_RELIC_CITY_STATE"; break;
    case natural_wonder: name = "LOC_NATURAL_WONDER_NAME"; break;
    case governor: name = rules.definitions[type].governor_name; break;
    }
    const auto index = static_cast<Int>(works.size());
    works.emplace_back(type, city.city.owner, std::move(name), current_turn);
    city.AddGreatWorkToSlot(index, building, slot, *this);
    if (created) created(city.city.owner, type);
    if (notify) notify({city.city.owner, city.city.location, building, index});
    return type;
}

// Linux XP2 RVA 0x2b613c0
Buildings* Player::GetNearestRelicSlot(PlotCoord origin, Int& building, Int& slot) const {
    if (culture.RelicObject() == -1) return nullptr;
    Buildings* nearest = nullptr;
    Int best = std::numeric_limits<Int>::max(), best_building = -1, best_slot = -1;
    for (const auto type : culture.rules.relic_buildings) {
        if (type == -1) continue;
        for (auto& city : cities) {
            if (!city.buildings.HasBuilding(type)) continue;
            const auto free = city.GetFreeSlot(type);
            if (free == -1) continue;
            const auto site = map.GetPlotXY(city.buildings.GetBuildingLocation(type));
            // XP2 returns immediately on an invalid origin, leaving both outputs untouched.
            if (!origin.IsValid()) return &city;
            const auto distance = GameCore::Map::IInstance::GetPlotDistance(site, origin, map.GetGridWidth(),
                map.GetGridHeight(), map.IsWrapX(), map.IsWrapY());
            if (distance >= best) continue;
            best = distance;
            nearest = &city;
            best_building = type;
            best_slot = free;
        }
    }
    if (nearest) {
        building = best_building;
        slot = best_slot;
    }
    return nearest;
}

// Linux XP2 RVA 0x2b612c0
void Player::CreateRelic(PlotCoord origin, Hash source) const {
    Int building = -1, slot = -1;
    auto* city = GetNearestRelicSlot(origin, building, slot);
    if (!city || culture.AddRelic(*city, building, slot, source) == -1) return;
    const auto work = city->GetGreatWorkInSlot(building, slot);
    if (culture.report) culture.report({owner.id, 0xffffffffu, city->city.location, building, work});
}

} // namespace Simulation::Relics

namespace GameCore::City {

// XP2 pending 0x28634f0
void GreatWorkBuilding::Construct() {
    /* XP2 assembly
    0x28634f0: push   rbx
    0x28634f1: mov    rbx,rdi
    0x28634f4: lea    rdi,[rbx+0x8]
    0x28634f8: call   1f44e10 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x28634fd: mov    DWORD PTR [rbx],0xffffffff
    0x2863503: pop    rbx
    0x2863504: ret
    */
    ::xp2::unimplemented(0x28634f0);
}

// XP2 pending 0x2863560
GameCore::City::GreatWorkBuilding & GreatWorkBuilding::Assign(const GameCore::City::GreatWorkBuilding & rhs) {
    /* XP2 assembly
    0x2863560: push   rbx
    0x2863561: mov    rbx,rdi
    0x2863564: mov    eax,DWORD PTR [rsi]
    0x2863566: mov    DWORD PTR [rbx],eax
    0x2863568: add    rsi,0x8
    0x286356c: lea    rdi,[rbx+0x8]
    0x2863570: call   1e328d0 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2863575: mov    rax,rbx
    0x2863578: pop    rbx
    0x2863579: ret
    */
    ::xp2::unimplemented(0x2863560);
}

// XP2 pending 0x2868c30
void GreatWorkBuilding::Destruct() {
    /* XP2 assembly
    0x2868c30: add    rdi,0x8
    0x2868c34: jmp    1f21520 <Types::Vector<GameCore::City::GreatWorkSlot, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    ::xp2::unimplemented(0x2868c30);
}

} // namespace GameCore::City

namespace GameCore::Game {

// XP2 pending 0x29074c0
void GreatWork::Construct(const GameCore::Game::GreatWork &) {
    /* XP2 assembly
    0x29074c0: mov    eax,DWORD PTR [rsi+0x8]
    0x29074c3: mov    DWORD PTR [rdi+0x8],eax
    0x29074c6: mov    rax,QWORD PTR [rsi]
    0x29074c9: mov    QWORD PTR [rdi],rax
    0x29074cc: add    rdi,0x10
    0x29074d0: add    rsi,0x10
    0x29074d4: jmp    1f8f2f0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    */
    ::xp2::unimplemented(0x29074c0);
}

// XP2 pending 0x29074e0
void GreatWork::Destruct() {
    /* XP2 assembly
    0x29074e0: add    rdi,0x10
    0x29074e4: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    ::xp2::unimplemented(0x29074e0);
}

// XP2 pending 0x2977600
AutoVariableString GreatWork::toString() const {
    /* XP2 assembly
    0x2977600: push   rbp
    0x2977601: push   r15
    0x2977603: push   r14
    0x2977605: push   r12
    0x2977607: push   rbx
    0x2977608: mov    rbp,rsi
    0x297760b: mov    rbx,rdi
    0x297760e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2977613: mov    esi,0x200
    0x2977618: mov    rdi,rbx
    0x297761b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2977620: mov    r14d,DWORD PTR [rbp+0x0]
    0x2977624: mov    r15d,DWORD PTR [rbp+0x4]
    0x2977628: mov    r12d,DWORD PTR [rbp+0x8]
    0x297762c: add    rbp,0x10
    0x2977630: mov    rdi,rbp
    0x2977633: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2977638: mov    rbp,rax
    0x297763b: lea    rsi,[rip+0x5bfcda]        # 2f3731c <typeinfo name for GameCore::Game::Culture+0x9c>
    0x2977642: xor    eax,eax
    0x2977644: mov    rdi,rbx
    0x2977647: mov    edx,r14d
    0x297764a: mov    ecx,r15d
    0x297764d: mov    r8d,r12d
    0x2977650: mov    r9,rbp
    0x2977653: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2977658: mov    rax,rbx
    0x297765b: pop    rbx
    0x297765c: pop    r12
    0x297765e: pop    r14
    0x2977660: pop    r15
    0x2977662: pop    rbp
    0x2977663: ret
    0x2977664: mov    rbp,rax
    0x2977667: mov    rdi,rbx
    0x297766a: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x297766f: mov    rdi,rbp
    0x2977672: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2977600);
}

// XP2 pending 0x297e890
void GreatWork::Construct(GameCore::Game::GreatWork &&) {
    /* XP2 assembly
    0x297e890: mov    eax,DWORD PTR [rsi+0x8]
    0x297e893: mov    DWORD PTR [rdi+0x8],eax
    0x297e896: mov    rax,QWORD PTR [rsi]
    0x297e899: mov    QWORD PTR [rdi],rax
    0x297e89c: add    rdi,0x10
    0x297e8a0: add    rsi,0x10
    0x297e8a4: jmp    1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    */
    ::xp2::unimplemented(0x297e890);
}

// XP2 pending 0x297e9f0
GameCore::Game::GreatWork & GreatWork::Assign(GameCore::Game::GreatWork &&) {
    /* XP2 assembly
    0x297e9f0: push   rbx
    0x297e9f1: mov    rbx,rdi
    0x297e9f4: mov    eax,DWORD PTR [rsi+0x8]
    0x297e9f7: mov    DWORD PTR [rbx+0x8],eax
    0x297e9fa: mov    rax,QWORD PTR [rsi]
    0x297e9fd: mov    QWORD PTR [rbx],rax
    0x297ea00: lea    rdi,[rbx+0x10]
    0x297ea04: add    rsi,0x10
    0x297ea08: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x297ea0d: mov    rax,rbx
    0x297ea10: pop    rbx
    0x297ea11: ret
    */
    ::xp2::unimplemented(0x297e9f0);
}

// XP2 pending 0x297f030
GameCore::Game::GreatWork & GreatWork::Assign(const GameCore::Game::GreatWork &) {
    /* XP2 assembly
    0x297f030: push   rbx
    0x297f031: mov    rbx,rdi
    0x297f034: mov    eax,DWORD PTR [rsi+0x8]
    0x297f037: mov    DWORD PTR [rbx+0x8],eax
    0x297f03a: mov    rax,QWORD PTR [rsi]
    0x297f03d: mov    QWORD PTR [rbx],rax
    0x297f040: lea    rdi,[rbx+0x10]
    0x297f044: add    rsi,0x10
    0x297f048: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x297f04d: mov    rax,rbx
    0x297f050: pop    rbx
    0x297f051: ret
    */
    ::xp2::unimplemented(0x297f030);
}

} // namespace GameCore::Game

namespace Simulation::Relics {

Int Culture::RelicObject() const { return objects ? objects->relic : rules.relic_object; }

} // namespace Simulation::Relics
