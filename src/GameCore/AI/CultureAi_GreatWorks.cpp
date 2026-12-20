#include "GameCore/AI/CultureAi_GreatWorks.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/GreatWorkBuildingInfo.hpp"
#include "GameCore/AI/GreatWorkComboInfo.hpp"
#include "GameCore/BoundedKnapsack.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GreatWorkScores.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x203de40
GameCore::AI::CultureAi_GreatWorks & CultureAi_GreatWorks::operator=(const GameCore::AI::CultureAi_GreatWorks &) = default;

// Linux XP2 RVA 0x2059b20
// Linux XP2 RVA 0x2046c80
CultureAi_GreatWorks::~CultureAi_GreatWorks() = default;

// Linux XP2 RVA 0x2046d00
GameCore::AI::CultureAi_GreatWorks & CultureAi_GreatWorks::operator=(GameCore::AI::CultureAi_GreatWorks &&) = default;

// Linux XP2 RVA 0x2051800
void CultureAi_GreatWorks::ResetTurn() {
    m_doneOffTurn = false;
    m_requests.clear();
}

// Linux XP2 RVA 0x2053f40
AutoVariableString CultureAi_GreatWorks::toString() const {
    AutoVariableString result;
    result.reserve(0x40);
    return result;
}

// Linux XP2 RVA 0x2053f80
CultureAi_GreatWorks::CultureAi_GreatWorks() : m_doneOffTurn(false) {}

// Linux XP2 RVA 0x2054010
void CultureAi_GreatWorks::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
    m_doneOffTurn = false;
    m_requests.clear();
}

// Linux XP2 RVA 0x2054050
void CultureAi_GreatWorks::DoTurnActivate() {
    m_greatWorkValues = m_workingGreatWorkValues;
}

::Types::Vector<GameCore::Player::Operations::Request, ::Types::LinearAlloc::Default<1, 0>>& CultureAi_GreatWorks::requests() {
    return m_requests;
}

// Linux XP2 RVA 0x2054060
void CultureAi_GreatWorks::ExecuteRequests() {
    auto* player = m_player.get();
    auto* game = player ? player->game : nullptr;
    const auto* operations = game && game->messages
        ? game->messages->FindPlayerOperations(player->GetID())
        : nullptr;
    if (operations) {
        for (const auto& request : m_requests) {
            if (operations->CanStart(request, false)) {
                Messages::PlayerOperation{player->GetID(), request}.Execute(*operations);
            }
        }
    }
    m_requests.clear();
}

// Linux XP2 RVA 0x2054130
FixedPointT<8> CultureAi_GreatWorks::GetGreatWorkValue(GameCore::GreatWorkListIndex index) const {
    const int i = static_cast<int>(index);
    if (i < 0 || i >= static_cast<int>(m_greatWorkValues.size())) return FixedPointT<8>{100000};
    return m_greatWorkValues[i];
}

namespace {

template<class Visit>
void visitGreatWorkBuildings(const Player::Instance& player, Visit visit) {
    const auto* cities = player.GetCities();
    if (!cities) return;
    for (const auto& [id, city] : cities->GetList()) {
        const auto* production = city.GetBuildQueue().effects.buildings;
        if (!production || !production->great_works) continue;
        for (const auto& building : production->great_works->GetGreatWorkBuildings())
            visit(city, *production->great_works, building, Definitions::GetBuildingDefinitions().At(building.building));
    }
}

} // namespace

// Linux XP2 RVA 0x2054d10
void CultureAi_GreatWorks::Execute(const uint32_t) {
    using namespace GENERALIZEDASSIGNMENT_ALGORITHM;
    using Combo = GreatWorkComboInfo;
    Combo::Vector<GreatWorkBuildingInfo> buildings;
    Combo::Vector<Combo> works;
    const auto* culture = civicRules(*m_player).works;
    if (const auto* cities = m_player->GetCities()) buildings.reserve(cities->Size() * 5);
    const unsigned count = culture ? culture->works.size() : 0;
    works.reserve(count * count);
    visitGreatWorkBuildings(*m_player, [&](const auto& city, const auto&, const auto& building, const auto* def) {
        unsigned offset = 0;
        for (const auto* row : def->GetGreatWorkCollection()) {
            const int index = buildings.size();
            auto& info = buildings.emplace_back(BuildingTypes(building.building), city.GetID(), index, row, m_player.get());
            for (int i = 0; i < row->GetNumSlots(); ++i) {
                const unsigned slot = offset + i;
                const int work = building.slots.at(slot).work;
                if (work == -1) info.EmptySlots.push_back(slot);
                else works.emplace_back(GreatWorkListIndex(work), works.size(), index, slot, m_player.get());
            }
            offset += row->GetNumSlots();
        }
    });

    const unsigned originalSize = works.size();
    for (unsigned i = 0; i < originalSize; ++i) {
        for (unsigned j = i + 1; j < originalSize; ++j) {
            if (!works[i].CanCombine(works[j])) continue;
            works.emplace_back(works[i] + works[j]);
            works.back().Index = works.size() - 1;
            const auto pair = works.back();
            for (unsigned k = j + 1; k < originalSize; ++k) {
                if (!pair.CanCombine(works[k])) continue;
                works.emplace_back(pair + works[k]);
                works.back().Index = works.size() - 1;
            }
        }
    }

    // Linux XP2 RVA 0x2056a10
    const auto profit = [&](unsigned i, unsigned j, unsigned) {
        const auto& b = buildings[j];
        const auto& w = works[i];
        for (auto object : w.ObjectTypes) {
            bool valid = false;
            for (const auto& rule : Definitions::GetGreatWork_ValidSubTypeDefinitions()) {
                if (GreatWorkSlotTypes(rule->GetSlotReference()->GetCollectionIndex()) == b.SlotType &&
                    GreatWorkObjectTypes(rule->GetObjectReference()->GetCollectionIndex()) == object) {
                    valid = true;
                    break;
                }
            }
            if (!valid) return -1000;
        }
        const int n = w.GreatWorkListIndices.size();
        FixedPoint score{std::max(0, n - 1)};
        if (w.Building == int(j)) score += FixedPoint{1};
        const bool themed = b.ThemedByCreator ? w.ThemedByCreator : b.ThemedByEra && w.ThemedByEra;
        const int duplicates = b.ThemedByCreator ? w.DuplicateCreators : w.DuplicateEras;
        if (themed && n == 3) {
            const auto tourism = w.BaseTourismScore.ScaleByPercentage(FixedPoint{100 + b.ThemedTourismBonus}, nullptr);
            const auto yields = w.BaseYieldScore.ScaleByPercentage(FixedPoint{100 + b.ThemedYieldBonus}, nullptr);
            score += (tourism + yields) * FixedPoint{n};
        } else if (!themed && (b.ThemedByCreator || b.ThemedByEra)) {
            score += (w.BaseTourismScore + w.BaseYieldScore) * FixedPoint{n - duplicates} +
                     (b.NonUniqueTourismScore + b.NonUniqueYieldScore) * FixedPoint{duplicates};
        } else {
            score += (w.BaseTourismScore + w.BaseYieldScore) * FixedPoint{n};
        }
        return (score - w.AssignedScore).AsInt();
    };
    // Linux XP2 RVA 0x2056fa0
    const auto weight = [&](unsigned i, unsigned) { return works[i].GreatWorkListIndices.size(); };
    // Linux XP2 RVA 0x2057090
    const auto capacity = [&](unsigned j) { return buildings[j].Capacity; };
    // Linux XP2 RVA 0x2057170
    const auto assign = [&](unsigned i, unsigned j, unsigned, int) {
        const auto& w = works[i];
        const auto& b = buildings[j];
        const bool themed = w.GreatWorkListIndices.size() == 3 && (w.ThemedByCreator || w.ThemedByEra);
        const bool duplicate = !themed && (w.DuplicateCreators || w.DuplicateEras);
        FixedPoint delta{1};
        if (themed) {
            delta = (w.BaseTourismScore * FixedPoint{3}).ScaleByPercentage(FixedPoint{b.ThemedTourismBonus}, nullptr) +
                    (w.BaseYieldScore * FixedPoint{3}).ScaleByPercentage(FixedPoint{b.ThemedYieldBonus}, nullptr);
        } else if (duplicate) {
            delta = (b.NonUniqueTourismScore - w.BaseTourismScore) + (b.NonUniqueYieldScore - w.BaseYieldScore);
        }
        for (unsigned k = 0; k < w.GreatWorkListIndices.size(); ++k) {
            const auto repeated = [k](const auto& rows) {
                return std::find(rows.begin(), rows.begin() + k, rows[k]) != rows.begin() + k;
            };
            if (duplicate && !repeated(w.Creators) && !repeated(w.Civilizations)) continue;
            for (auto& other : works) {
                const auto& ids = other.GreatWorkListIndices;
                if (std::ranges::find(ids, w.GreatWorkListIndices[k]) != ids.end()) other.AssignedScore += delta;
            }
        }
        // The function adapter at 0x205712a clears eax after the callback.
        return 0;
    };
    // Linux XP2 RVA 0x20577d0
    const auto knapsack = [&](IntVector, IntVector profits, unsigned limit) {
        for (unsigned i = 0; i < profits.size(); ++i) works[i].WorkingScore = profits[i];
        auto candidates = works;
        // Linux XP2 RVA 0x2057f30
        const auto better = [](const Combo& a, const Combo& b) { return a.WorkingScore > b.WorkingScore; };
        // Linux XP2 RVA 0x2057f10
        const auto size = [](const Combo& item) { return item.GreatWorkListIndices.size(); };
        const auto last = BOUNDEDKNAPSACK_ALGORITHM::bounded_knapsack(
            candidates.begin(), candidates.end(), limit, better, size);
        IntVector selected(works.size(), 0);
        int order = 0;
        for (auto it = candidates.begin(); it != last; ++it) {
            // Linux XP2 RVA 0x2058a70
            const auto matches = [it](const Combo& item) { return item.Index == it->Index; };
            const auto found = std::find_if(works.begin(), works.end(), matches);
            selected[found - works.begin()] = ++order;
        }
        return selected;
    };
    const auto assignments = generalized_assignment(works.size(), buildings.size(), [](IntVector&) {},
        profit, weight, capacity, assign, knapsack, 1);
    for (unsigned i = 0; i < assignments.size(); ++i) {
        if (assignments[i] < 0) continue;
        for (auto id : works[i].GreatWorkListIndices)
            for (unsigned k = 0; k < originalSize; ++k)
                if (works[k].GreatWorkListIndices[0] == id) works[k].GoalBuilding = assignments[i];
    }

    namespace ops = Simulation::PlayerOperations;
    for (unsigned i = 0; i < originalSize; ++i) {
        auto& work = works[i];
        if (work.GoalBuilding < 0 || work.GoalBuilding == work.Building) continue;
        auto& from = buildings[work.Building];
        auto& to = buildings[work.GoalBuilding];
        ops::Parameters params{
            {ops::Key::player_one, unsigned(m_player->GetID()), {}, true},
            {ops::Key::city_src, from.CityId}, {ops::Key::building_src, unsigned(from.BuildingType), {}, true},
            {ops::Key::city_dest, to.CityId}, {ops::Key::building_dest, unsigned(to.BuildingType), {}, true},
            {ops::Key::great_work, unsigned(work.GreatWorkListIndices[0]), {}, true}};
        if (!to.EmptySlots.empty()) {
            const int slot = to.EmptySlots.back();
            params.set({ops::Key::slot, unsigned(slot), {}, true});
            to.EmptySlots.resize(to.EmptySlots.size() - 1);
            from.EmptySlots.push_back(work.OriginalSlot);
            work.OriginalSlot = slot;
            work.Building = work.GoalBuilding;
        } else {
            for (unsigned k = 0; k < originalSize; ++k) {
                auto& other = works[k];
                if (other.Building != work.GoalBuilding || other.GoalBuilding == work.GoalBuilding) continue;
                params.set({ops::Key::slot, unsigned(other.OriginalSlot), {}, true});
                std::swap(other.Building, work.Building);
                std::swap(other.OriginalSlot, work.OriginalSlot);
                break;
            }
        }
        auto& request = m_requests.emplace_back();
        if (auto* messages = m_player->game->messages)
            if (const auto* manager = messages->FindPlayerOperations(m_player->GetID()))
                (void)manager->MakeRequest(ops::Operation::move_great_work, params, request);
    }
    CalculateGreatWorkValues();
    m_doneOffTurn = true;
}

// Linux XP2 RVA 0x2055950
void CultureAi_GreatWorks::CalculateGreatWorkValues() {
    using namespace Definitions;
    using Counts = GreatWorkComboInfo::Vector<int>;
    struct OwnedArtifacts {
        int NumFromEra = 0;
        Counts NumFromCiv;
        // Linux XP2 RVA 0x2058c10
        OwnedArtifacts() { NumFromCiv.assign(64, 0); }
        // Linux XP2 RVA 0x2058cc0
        OwnedArtifacts(OwnedArtifacts&&) = default;
        // Linux XP2 RVA 0x2058b30
        ~OwnedArtifacts() = default;
    };
    struct OwnedArt {
        int NumOfType = 0;
        Counts NumFromCreator;
        // Linux XP2 RVA 0x2058e70
        OwnedArt() { NumFromCreator.assign(GetGreatPersonIndividualDefinitions().GetCount(), 0); }
        // Linux XP2 RVA 0x2058f30
        OwnedArt(OwnedArt&&) = default;
        // Linux XP2 RVA 0x2058d90
        ~OwnedArt() = default;
    };
    const auto* culture = civicRules(*m_player).works;
    auto& values = m_workingGreatWorkValues;
    values.assign(culture ? culture->works.size() : 0, FixedPoint{0});
    if (!culture) return;
    GreatWorkComboInfo::Vector<OwnedArtifacts> artifacts;
    const auto eras = GetEraDefinitions().GetCount();
    artifacts.reserve(eras);
    while (artifacts.size() < eras) artifacts.emplace_back();
    const auto& objects = GetGreatWorkObjectTypeDefinitions();
    GreatWorkComboInfo::Vector<OwnedArt> art;
    const auto types = objects.GetCount();
    art.reserve(types);
    while (art.size() < types) art.emplace_back();
    const auto isArtifact = [&](int type) {
        return type == objects.FindIndex("GREATWORKOBJECT_ARTIFACT") || type == objects.FindIndex("GREATWORKOBJECT_HERO");
    };
    const auto isArt = [&](int type) {
        return type == objects.FindIndex("GREATWORKOBJECT_LANDSCAPE") || type == objects.FindIndex("GREATWORKOBJECT_PORTRAIT") ||
               type == objects.FindIndex("GREATWORKOBJECT_SCULPTURE") || type == objects.FindIndex("GREATWORKOBJECT_RELIGIOUS");
    };
    visitGreatWorkBuildings(*m_player, [&](const auto&, const auto& slots, const auto& building, const auto* def) {
        FixedPoint yields{1}, tourism{1};
        if (def) {
            for (const auto* row : def->GetGreatWorkCollection()) {
                if (!row) continue;
                yields += FixedPoint{row->GetThemingYieldMultiplier() * 0.01f};
                tourism += FixedPoint{row->GetThemingTourismMultiplier() * 0.01f};
            }
        }
        const bool themed = slots.IsBuildingThemedCorrectly(building.building, *culture, m_player->GetCulture());
        for (const auto& slot : building.slots) {
            if (slot.work == -1) continue;
            const auto& work = culture->works.at(slot.work);
            const auto& row = *GetGreatWorkDefinitions().At(work.type);
            auto& value = values[slot.work];
            GreatWorkScores::addYields(value, row, m_player.get(), themed ? yields : FixedPoint{1});
            value += GreatWorkScores::tourism(row.GetTourism(), m_player.get()) * (themed ? tourism : FixedPoint{1});
            if (themed) continue;
            const int type = row.GetGreatWorkObjectReference()->GetCollectionIndex();
            if (isArtifact(type)) {
                const auto* era = row.GetEraReference();
                if (!era || int(era->GetCollectionIndex()) == -1) continue;
                auto& group = artifacts[era->GetCollectionIndex()];
                ++group.NumFromEra;
                ++group.NumFromCiv.at(work.player);
            } else if (isArt(type)) {
                const auto* creator = row.GetGreatPersonReference();
                if (!creator || int(creator->GetCollectionIndex()) == -1) continue;
                ++art[type].NumOfType;
                ++art[type].NumFromCreator[creator->GetCollectionIndex()];
            }
        }
    });

    const auto discount = m_player->GetGrandStrategicAI().GetPlayerDiscount();
    const int horizon = Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::STANDARD);
    for (unsigned i = 0; i < values.size(); ++i) {
        auto& value = values[i];
        if (value <= FixedPoint{0}) {
            const auto& work = culture->works[i];
            const auto* row = GetGreatWorkDefinitions().At(work.type);
            if (!row) continue;
            const int type = row->GetGreatWorkObjectReference()->GetCollectionIndex();
            GreatWorkScores::addYields(value, *row, m_player.get());
            value += GreatWorkScores::tourism(row->GetTourism(), m_player.get());
            const auto adjust = [&](int count, const Counts& seen, int index) {
                if (!count || seen.at(index) > 0) value *= FixedPoint{0.5f};
                else if (count >= 2) value *= FixedPoint{2};
            };
            if (isArtifact(type)) {
                const auto* era = row->GetEraReference();
                if (era && int(era->GetCollectionIndex()) != -1) {
                    const auto& group = artifacts[era->GetCollectionIndex()];
                    adjust(group.NumFromEra, group.NumFromCiv, work.player);
                }
            } else if (type != objects.FindIndex("GREATWORKOBJECT_WRITING") && type != objects.FindIndex("GREATWORKOBJECT_MUSIC") &&
                       type != objects.FindIndex("GREATWORKOBJECT_RELIC") && type != objects.FindIndex("GREATWORKOBJECT_PRODUCT")) {
                const auto* creator = row->GetGreatPersonReference();
                if (creator && int(creator->GetCollectionIndex()) != -1)
                    adjust(art[type].NumOfType, art[type].NumFromCreator, creator->GetCollectionIndex());
            }
        }
        value = ValueManager::DiscountTimedIncomeStream(value, discount, 0, horizon);
    }
}

::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>& CultureAi_GreatWorks::workingGreatWorkValues() { return m_workingGreatWorkValues; }

} // namespace GameCore::AI
