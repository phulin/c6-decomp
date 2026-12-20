#include "Simulation/CityTransfer/Player.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "ASL/StdLib/Sort.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Unit/Promotions.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include <algorithm>
#include <array>
#include <optional>

namespace GameCore::AI {
namespace {
template<class Predicate>
std::vector<UnitAITypes> resolveTags(const std::vector<unsigned>& hashes, Predicate makePredicate) {
    std::vector<UnitAITypes> result;
    if (hashes.empty()) return result;
    const auto& types = Definitions::GetUnitAiTypeDefinitions();
    for (unsigned hash : hashes) {
        const auto matches = makePredicate(hash);
        for (const auto& type : types) {
            if (!type || !matches(type.get())) continue;
            result.push_back(static_cast<UnitAITypes>(type->GetCollectionIndex()));
            break;
        }
    }
    return result;
}

struct Maintenance {
    const Player::Resources& stock;
    FixedPoint supply;
    FixedPoint unitDemand;
};

// Off-turn calculation can precede the first unit activation in a host
// fixture. A missing demand vector is distinct from a measured zero.
std::optional<Maintenance> maintenance(const Player::Instance* player, int resource) {
    const auto* upkeep = player ? player->active_upkeep() : nullptr;
    const auto* activation = upkeep ? upkeep->unit_activation : nullptr;
    if (!activation || unsigned(resource) >= activation->demand.size() ||
        unsigned(resource) >= upkeep->resources.Stock().size()) return std::nullopt;
    const auto& stock = upkeep->resources;
    return Maintenance{stock, FixedPoint::FromRaw(stock.GetResourceAccumulationPerTurn(resource)),
                       FixedPoint::FromRaw(stock.GetUnitResourceDemandPerTurn(resource, *activation))};
}
} // namespace

// Linux XP2 RVA 0x20dfff0
UnitProduction::const_iterator UnitProduction::begin() const {
    return m_offenseUnits.data();
}

// Linux XP2 RVA 0x20e0000
UnitProduction::const_iterator UnitProduction::end() const {
    return m_offenseUnits.data() + m_offenseUnits.size();
}

// XP2 pending 0x2134550
GameCore::AI::UnitProduction & UnitProduction::operator=(const GameCore::AI::UnitProduction &) {
    /* XP2 assembly
    0x2134550: push   r14
    0x2134552: push   rbx
    0x2134553: push   rax
    0x2134554: mov    r14,rsi
    0x2134557: mov    rbx,rdi
    0x213455a: mov    rax,QWORD PTR [r14+0x8]
    0x213455e: mov    QWORD PTR [rbx+0x8],rax
    0x2134562: lea    rdi,[rbx+0x10]
    0x2134566: lea    rsi,[r14+0x10]
    0x213456a: call   1e5eef0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x213456f: mov    al,BYTE PTR [r14+0x28]
    0x2134573: mov    BYTE PTR [rbx+0x28],al
    0x2134576: mov    rax,rbx
    0x2134579: add    rsp,0x8
    0x213457d: pop    rbx
    0x213457e: pop    r14
    0x2134580: ret
    */
    xp2::unimplemented(0x2134550);
}

// Linux XP2 RVA 0x21bde90
UnitProduction::UnitProduction() {
    m_player = nullptr;
    m_hasTargets = false;
}

// Linux XP2 RVA 0x21bdec0
UnitProduction::~UnitProduction() = default;

// Linux XP2 RVA 0x21bdee0
void UnitProduction::Initialize(GameCore::Player::Instance * player) {
    m_player = player;
}

// Linux XP2 RVA 0x21bdef0
void UnitProduction::Uninitialize() {
    m_player = nullptr;
}

// Linux XP2 RVA 0x21bdf00
void UnitProduction::CalculateBestUnits() {
    std::vector<UnitEfficiencyInfo> rows;
    const auto sea = Utilities::MakeHash("DOMAIN_SEA");
    (void)Utilities::MakeHash("FORMATION_CLASS_CIVILIAN");
    m_hasTargets = true;
    if (!m_player) return;

    const auto unavailable = [&] {
        m_offenseUnits.clear();
        incomplete = true;
    };
    const auto* units = m_player->GetUnits();
    const auto* parameters = Context::Globals::GetParameters();
    if (!units || !units->unit_manager || !m_player->external_targets || !parameters ||
        !Context::Globals::GetContext() || !Context::Globals::GetDefinitions() ||
        !GlobalAi::IsInstanced()) return unavailable();
    const auto& training = units->unit_manager->training;
    const auto& definitions = Definitions::GetUnitDefinitions();
    const auto& extras = Definitions::GetUnit_XP2Definitions();
    const auto& yields = Definitions::GetPseudoYieldDefinitions();
    const int combat = yields.FindIndex("PSEUDOYIELD_UNIT_COMBAT");
    const int naval = yields.FindIndex("PSEUDOYIELD_UNIT_NAVAL_COMBAT");
    const int air = yields.FindIndex("PSEUDOYIELD_UNIT_AIR_COMBAT");
    if (definitions.GetCount() > training.definitions.size()) return unavailable();

    for (const auto& unit : definitions) {
        if (!unit) return unavailable();
        const unsigned index = unit->GetCollectionIndex();
        if (index >= definitions.GetCount() || definitions.At(index) != unit.get()) return unavailable();
        const auto& def = training.definitions[index];
        if (def.hash != unit->GetUnitTypeHash()) return unavailable();
        const auto type = UnitTypes(index);
        const auto* extra = extras.Find(index);
        const bool obsolete = training.IsUnitObsolete(index);
        const bool unlocked = training.HasPrerequisites(def);
        if (!training.CanEverTrain(index) || (obsolete && units->GetNumUnitsOfType(index) <= 0)) continue;
        if (!unlocked && (!m_player->player_signals ||
            !m_player->GetSignals().needs_unit_efficiency.Dispatch(type))) continue;

        UnitEfficiencyInfo row;
        row.UnitType = type;
        row.MaxDamage = parameters->COMBAT_MAX_HIT_POINTS();
        row.IsObsolete = obsolete;
        row.IsRanged = unit->GetRangedCombat() > 0 || unit->GetBombard() > 0;
        row.IsNaval = unit->GetDomainHash() == sea;
        row.HasZoneOfControl = unit->IsZoneOfControl();
        row.CivUnique = unit->GetTraitReference() != nullptr;
        const auto* pseudo = unit->GetPseudoYieldReference();
        if ((!pseudo && unit->m_PseudoYieldType) || (unit->m_TraitType && !row.CivUnique) ||
            (!unit->GetStrategicResourceReference() && (unit->m_StrategicResource || def.strategic_resource >= 0)))
            return unavailable();
        row.ExcludeFromEfficiencyCalculation = pseudo && int(pseudo->GetCollectionIndex()) != combat;
        row.CanBuild = training.HasPrerequisites(def);
        if (const auto* resource = unit->GetStrategicResourceReference(); resource && row.CanBuild) {
            const auto* stock = m_player->GetResources();
            if (!stock || resource->GetCollectionIndex() >= stock->Stock().size()) return unavailable();
            row.CanBuild = stock->GetResourceAmount(resource->GetCollectionIndex(),
                Simulation::ResourceOwnership::Owned, true) > 0;
        }
        row.Speed = unit->m_BaseMoves;
        row.Range = unit->GetRange();
        row.MainCombatStrength = std::max(unit->GetCombat(), unit->GetRangedCombat());
        row.Defense = unit->GetCombat();
        row.EfficiencyAgainstPlayer.assign(64, FixedPoint{});
        if (extra && extra->GetResourceMaintenanceType() && !extra->GetResourceReference()) return unavailable();
        if (extra && extra->GetResourceReference()) {
            row.MaintenainceResource = ResourceTypes(extra->GetResourceReference()->GetCollectionIndex());
            row.NumResourceNeeded = extra->GetResourceMaintenanceAmount();
        }
        rows.push_back(std::move(row));
    }

    const auto& matrix = Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager();
    const auto& targets = m_player->GetTargets();
    const auto& knowledge = targets.GetKnowledgeBase();
    const auto& game = m_player->roster->player.world.cities.grants.game;
    const auto* diplomacy = game.player_lifecycle.diplomacy;
    const auto* wars = diplomacy ? &diplomacy->contacts.relations : targets.relations;
    if (wars && (wars->player_count < 0 || wars->player_count > 65 ||
        wars->war_types.size() < std::size_t(wars->player_count * (wars->player_count - 1) / 2)))
        return unavailable();
    std::array<int, 64> counts{}, totals{};
    int everyone = 0, enemies = 0;
    const auto add = [](int a, int b) { return int(unsigned(a) + unsigned(b)); };
    for (unsigned i = 0; i < definitions.GetCount(); ++i) {
        const auto& unit = *definitions.At(i);
        if (!unit.GetCombat() || training.IsUnitObsolete(i)) continue;
        const auto* pseudo = unit.GetPseudoYieldReference();
        const int yield = pseudo ? int(pseudo->GetCollectionIndex()) : combat;
        if (yield != combat && yield != naval && yield != air) continue;
        int known = 0, hostile = 0;
        for (int other : game.GetAliveIDs()) {
            if (unsigned(other) >= counts.size()) return unavailable();
            if (wars && other != m_player->GetID() &&
                (other >= wars->player_count || unsigned(m_player->GetID()) >= unsigned(wars->player_count)))
                return unavailable();
            const bool atWar = wars && wars->IsAtWar(m_player->GetID(), other);
            const int count = knowledge.GetNumKnownUnits(PlayerTypes(other), UnitTypes(i));
            if (count && other != m_player->GetID() && !wars) return unavailable();
            counts[other] = count;
            known = add(known, count);
            if (atWar) hostile = add(hostile, count);
        }
        if (known <= 0) continue;
        for (unsigned p = 0; p < totals.size(); ++p) totals[p] = add(totals[p], counts[p]);
        everyone = add(everyone, known);
        enemies = add(enemies, hostile);
        for (auto& row : rows) {
            // The observed type is the aggressor. An uncomputed pair cannot
            // stand in for a combat result or trigger the no-observations path.
            if (!matrix.hasEfficiency(UnitTypes(i), row.UnitType)) return unavailable();
            const auto efficiency = matrix.GetEfficiency(UnitTypes(i), row.UnitType);
            const auto accumulate = [&](FixedPoint& sum, int count) {
                sum += efficiency * FixedPoint(count);
            };
            accumulate(row.EfficiencyAgainstEveryone, known);
            accumulate(row.EfficiencyAgainstAllEnemies, hostile);
            for (unsigned p = 0; p < counts.size(); ++p)
                if (counts[p] > 0) accumulate(row.EfficiencyAgainstPlayer[p], counts[p]);
        }
    }
    if (!everyone) {
        everyone = enemies = 1;
        totals.fill(1);
        for (auto& row : rows) {
            row.EfficiencyAgainstEveryone = row.EfficiencyAgainstAllEnemies = 1;
            row.EfficiencyAgainstPlayer.assign(64, FixedPoint(1));
        }
    }
    for (auto& row : rows) {
        // 0x21be81f..0x21be8be computes an adjusted production cost but
        // never reads that temporary again before overwriting it at 0x21beb8d.
        const auto& costs = training.player;
        const int index = int(row.UnitType);
        if (unsigned(index) >= costs.entries.size()) return unavailable();
        FixedPoint cost(costs.GetCost(index));
        const auto multiplier = FixedPoint::FromRaw(costs.GetUnitProductionMultiplier(index));
        const int copies = add(costs.GetExtraUnitCopy(index), 1);
        const auto rate = multiplier * FixedPoint(copies);
        if (!rate.raw) return unavailable();
        cost /= rate;
        if (!row.HasZoneOfControl)
            cost *= FixedPoint(1.0f + parameters->AI_ZONE_OF_CONTROL_DISCOUNT());

        auto& all = row.EfficiencyAgainstEveryone;
        auto& enemy = row.EfficiencyAgainstAllEnemies;
        if (all.raw > 0) {
            row.RawEfficiency = FixedPoint(everyone) / all;
            all = FixedPoint(everyone) / all;
            if (enemies > 0 && enemy.raw > 0) enemy = FixedPoint(enemies) / enemy;
            // Linux XP2 RVA 0x21c0140
            const auto perPlayer = [](const int& count, const FixedPoint& sum) {
                return FixedPoint(count) / std::max(sum, FixedPoint(1));
            };
            for (unsigned p = 0; p < totals.size(); ++p) {
                auto& value = row.EfficiencyAgainstPlayer[p];
                value = perPlayer(totals[p], value);
            }
        }
        if (row.CivUnique) {
            for (auto* value : {&row.RawEfficiency, &all, &enemy})
                *value *= FixedPoint(1.25f);
        }
        const int resource = int(row.MaintenainceResource);
        if (resource == -1) continue;
        const auto fuel = maintenance(m_player, resource);
        if (!fuel) return unavailable();
        const auto net = fuel->supply - fuel->unitDemand;
        const FixedPoint need(row.NumResourceNeeded);
        if (net < need) {
            const auto shortage = -net + need;
            if (shortage > FixedPoint(1))
                for (auto* value : {&row.RawEfficiency, &all, &enemy}) *value /= shortage;
        }
    }
    for (auto it = units->Begin(); it != units->End(); ++it) {
        const auto type = UnitTypes(it->second.GetType());
        const auto found = std::ranges::find(rows, type, &UnitEfficiencyInfo::UnitType);
        if (found != rows.end()) ++found->NumInUse;
    }
    std::stable_sort(rows.begin(), rows.end(), OffenseSort);
    m_offenseUnits = std::move(rows);
    incomplete = false;
}

// Linux XP2 RVA 0x21bedf0
bool UnitProduction::OffenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b) {
    if (a.CanBuild != b.CanBuild) return a.CanBuild;
    if (a.EfficiencyAgainstAllEnemies != b.EfficiencyAgainstAllEnemies)
        return a.EfficiencyAgainstAllEnemies.raw > b.EfficiencyAgainstAllEnemies.raw;
    if (a.EfficiencyAgainstEveryone != b.EfficiencyAgainstEveryone)
        return a.EfficiencyAgainstEveryone.raw > b.EfficiencyAgainstEveryone.raw;
    return a.MainCombatStrength > b.MainCombatStrength;
}

// Linux XP2 RVA 0x21bee70
void UnitProduction::Reset() {
    m_hasTargets = false;
}

// Linux XP2 RVA 0x21bee80
bool UnitProduction::IsReady() const {
    return m_hasTargets && !m_offenseUnits.empty();
}

// Linux XP2 RVA 0x21beea0
GameCore::UnitTypes UnitProduction::GetBestUnitWith(std::vector<unsigned int> desiredUnitTagHash, std::vector<unsigned int> forbiddenUnitTagHash, GameCore::PlayerTypes enemy) const {
    GameCore::Utilities::WeightedVector<UnitTypes, 1> choices;
    choices.reserve(unsigned(m_offenseUnits.size()));
    const auto desired = resolveTags(desiredUnitTagHash, [](unsigned hash) {
        // Linux XP2 RVA 0x21c01a0
        return [hash](const Definition::UnitAiType* const& type) { return type->GetAiTypeHash() == hash; };
    });
    const auto forbidden = resolveTags(forbiddenUnitTagHash, [](unsigned hash) {
        // Linux XP2 RVA 0x21c01c0
        return [hash](const Definition::UnitAiType* const& type) { return type->GetAiTypeHash() == hash; };
    });
    auto sorted = m_offenseUnits;
    // Unlike CalculateBestUnits, 0x21bf470 partitions above 32 rows.
    // A tie cannot replace the first winner during the strict comparisons.
    Simulation::Detail::AslSort(std::span{sorted}, sorted.size(),
        // Linux XP2 RVA 0x21c0920
        [enemy](const UnitEfficiencyInfo& a, const UnitEfficiencyInfo& b) {
            return OffenseSortAgainst(a, b, enemy);
        });
    FixedPoint bestOverall(-1), bestEnemies(-1);
    bool priority = false;
    UnitTypes best{-1};
    for (const auto& row : sorted) {
        if (!row.CanBuild || row.IsObsolete) continue;
        auto has = [&](UnitAITypes type) { return HasUnitAiType(row.UnitType, type); };
        const auto match = std::ranges::find_if(desired, has);
        const bool preferred = match != desired.end() &&
            Definitions::GetUnitAiTypeDefinitions().At(unsigned(*match))->IsPriority().value_or(false);
        if (std::ranges::any_of(forbidden, has) || match == desired.end() || (priority && !preferred))
            continue;
        const auto resource = int(row.MaintenainceResource);
        if (resource != -1) {
            const auto fuel = maintenance(m_player, resource);
            if (!fuel) continue;
            const auto power = FixedPoint::FromRaw(fuel->stock.GetPowerResourceDemandPerTurn(resource));
            if (fuel->supply <= fuel->unitDemand + power) continue;
        }
        const auto overall = row.EfficiencyAgainstEveryone;
        const auto enemies = row.EfficiencyAgainstAllEnemies;
        if ((priority || !preferred) && (overall <= bestOverall || enemies <= bestEnemies)) continue;
        best = row.UnitType;
        choices.push_back(best, 1);
        bestOverall = overall;
        bestEnemies = enemies;
        priority = preferred;
    }
    return choices.size() ? best : UnitTypes{-1};
}

// Linux XP2 RVA 0x21bf4a0
bool UnitProduction::HasUnitAiType(GameCore::UnitTypes unit, GameCore::UnitAITypes aiType) {
    if (unit == UnitTypes{-1} || aiType == UnitAITypes{-1}) return false;
    if (!GlobalAi::IsInstanced() || !GlobalAi::Get().IsInitialized()) return false;
    return Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager().HasAiType(unit, aiType);
}

// XP2 pending 0x21bf500
GameCore::UnitTypes UnitProduction::GetBestUnitWith(unsigned int unitTagHash) const {
    /* XP2 assembly
    0x21bf500: push   rbp
    0x21bf501: push   r15
    0x21bf503: push   r14
    0x21bf505: push   r13
    0x21bf507: push   r12
    0x21bf509: push   rbx
    0x21bf50a: sub    rsp,0x18
    0x21bf50e: mov    r14,rdi
    0x21bf511: mov    DWORD PTR [rsp+0x4],esi
    0x21bf515: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x21bf51a: mov    r15,rax
    0x21bf51d: mov    rdi,r15
    0x21bf520: call   1f5ad50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::begin() const@plt>
    0x21bf525: mov    rbx,rax
    0x21bf528: mov    rdi,r15
    0x21bf52b: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bf530: mov    r12,rax
    0x21bf533: lea    rax,[rsp+0x4]
    0x21bf538: mov    QWORD PTR [rsp+0x10],rax
    0x21bf53d: cmp    rbx,r12
    0x21bf540: je     21bf570
    0x21bf542: lea    r13,[rsp+0x10]
    0x21bf547: lea    rbp,[rsp+0x8]
    0x21bf54c: nop    DWORD PTR [rax+0x0]
    0x21bf550: mov    rax,QWORD PTR [rbx]
    0x21bf553: mov    QWORD PTR [rsp+0x8],rax
    0x21bf558: mov    rdi,r13
    0x21bf55b: mov    rsi,rbp
    0x21bf55e: call   21c0e80 <GameCore::AI::UnitProduction::GetBestUnitWith(unsigned int) const::$_4::operator()(GameCore::Definition::UnitAiType const* const&) const>
    0x21bf563: test   al,al
    0x21bf565: jne    21bf570
    0x21bf567: add    rbx,0x8
    0x21bf56b: cmp    r12,rbx
    0x21bf56e: jne    21bf550
    0x21bf570: mov    rdi,r15
    0x21bf573: call   1e53350 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType>::end() const@plt>
    0x21bf578: cmp    rbx,rax
    0x21bf57b: je     21bf591
    0x21bf57d: mov    rdi,QWORD PTR [rbx]
    0x21bf580: call   1e85010 <GameCore::Definition::UnitAiType::GetCollectionIndex() const@plt>
    0x21bf585: mov    rdi,r14
    0x21bf588: mov    esi,eax
    0x21bf58a: call   1fb7160 <GameCore::AI::UnitProduction::GetBestUnitWith(GameCore::UnitAITypes) const@plt>
    0x21bf58f: jmp    21bf596
    0x21bf591: mov    eax,0xffffffff
    0x21bf596: add    rsp,0x18
    0x21bf59a: pop    rbx
    0x21bf59b: pop    r12
    0x21bf59d: pop    r13
    0x21bf59f: pop    r14
    0x21bf5a1: pop    r15
    0x21bf5a3: pop    rbp
    0x21bf5a4: ret
    */
    xp2::unimplemented(0x21bf500);
}

// XP2 pending 0x21bf5b0
GameCore::UnitTypes UnitProduction::GetBestUnitWith(GameCore::UnitAITypes unitType) const {
    /* XP2 assembly
    0x21bf5b0: push   rbp
    0x21bf5b1: push   r15
    0x21bf5b3: push   r14
    0x21bf5b5: push   r13
    0x21bf5b7: push   r12
    0x21bf5b9: push   rbx
    0x21bf5ba: sub    rsp,0x68
    0x21bf5be: mov    r12d,esi
    0x21bf5c1: mov    rbx,rdi
    0x21bf5c4: lea    rbp,[rsp+0x38]
    0x21bf5c9: mov    rdi,rbp
    0x21bf5cc: call   1f2fa60 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::WeightedVector()@plt>
    0x21bf5d1: add    rbx,0x10
    0x21bf5d5: mov    rdi,rbx
    0x21bf5d8: call   1e341b0 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21bf5dd: mov    rdi,rbp
    0x21bf5e0: mov    esi,eax
    0x21bf5e2: call   1f43db0 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::reserve(unsigned int)@plt>
    0x21bf5e7: lea    rdi,[rsp+0x18]
    0x21bf5ec: mov    esi,0xffffffff
    0x21bf5f1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bf5f6: lea    rdi,[rsp+0x10]
    0x21bf5fb: mov    r15d,0xffffffff
    0x21bf601: mov    esi,0xffffffff
    0x21bf606: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bf60b: mov    rdi,rbx
    0x21bf60e: call   1f8e780 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21bf613: mov    rbp,rax
    0x21bf616: mov    rdi,rbx
    0x21bf619: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf61e: mov    rbx,rax
    0x21bf621: cmp    rbp,rbx
    0x21bf624: je     21bf740
    0x21bf62a: mov    r15d,0xffffffff
    0x21bf630: lea    r13,[rsp+0x30]
    0x21bf635: lea    r14,[rsp+0x28]
    0x21bf63a: mov    QWORD PTR [rsp+0x20],rbx
    0x21bf63f: nop
    0x21bf640: cmp    BYTE PTR [rbp+0xe],0x0
    0x21bf644: je     21bf730
    0x21bf64a: mov    edi,DWORD PTR [rbp+0x0]
    0x21bf64d: mov    esi,r12d
    0x21bf650: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x21bf655: test   al,al
    0x21bf657: je     21bf730
    0x21bf65d: lea    rsi,[rbp+0x30]
    0x21bf661: mov    rdi,r13
    0x21bf664: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21bf669: lea    rsi,[rbp+0x2c]
    0x21bf66d: lea    rdi,[rsp+0x8]
    0x21bf672: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21bf677: cmp    r12d,0x2
    0x21bf67b: jne    21bf6cb
    0x21bf67d: mov    eax,r15d
    0x21bf680: mov    r15d,r12d
    0x21bf683: mov    rbx,r13
    0x21bf686: mov    r12d,eax
    0x21bf689: mov    esi,DWORD PTR [rbp+0x10]
    0x21bf68c: mov    r13,r14
    0x21bf68f: mov    rdi,r13
    0x21bf692: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bf697: mov    rdi,rbx
    0x21bf69a: mov    rsi,r13
    0x21bf69d: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21bf6a2: mov    esi,DWORD PTR [rbp+0x10]
    0x21bf6a5: mov    rdi,r13
    0x21bf6a8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bf6ad: lea    rdi,[rsp+0x8]
    0x21bf6b2: mov    rsi,r13
    0x21bf6b5: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21bf6ba: mov    eax,r12d
    0x21bf6bd: mov    r13,rbx
    0x21bf6c0: mov    r12d,r15d
    0x21bf6c3: mov    r15d,eax
    0x21bf6c6: mov    rbx,QWORD PTR [rsp+0x20]
    0x21bf6cb: mov    rdi,r13
    0x21bf6ce: lea    rsi,[rsp+0x18]
    0x21bf6d3: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21bf6d8: test   al,al
    0x21bf6da: je     21bf730
    0x21bf6dc: lea    rdi,[rsp+0x8]
    0x21bf6e1: lea    rsi,[rsp+0x10]
    0x21bf6e6: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21bf6eb: test   al,al
    0x21bf6ed: je     21bf730
    0x21bf6ef: mov    r15d,DWORD PTR [rbp+0x0]
    0x21bf6f3: mov    edx,0x1
    0x21bf6f8: lea    rdi,[rsp+0x38]
    0x21bf6fd: mov    rsi,rbp
    0x21bf700: call   1f14d90 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::push_back(GameCore::UnitTypes const&, int)@plt>
    0x21bf705: lea    rdi,[rsp+0x18]
    0x21bf70a: mov    rsi,r13
    0x21bf70d: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bf712: lea    rdi,[rsp+0x10]
    0x21bf717: lea    rsi,[rsp+0x8]
    0x21bf71c: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bf721: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bf730: add    rbp,0x168
    0x21bf737: cmp    rbx,rbp
    0x21bf73a: jne    21bf640
    0x21bf740: lea    rdi,[rsp+0x38]
    0x21bf745: call   1e6a210 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::size() const@plt>
    0x21bf74a: cmp    eax,0x1
    0x21bf74d: je     21bf765
    0x21bf74f: lea    rdi,[rsp+0x38]
    0x21bf754: call   1e6a210 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::size() const@plt>
    0x21bf759: cmp    eax,0x1
    0x21bf75c: mov    eax,0xffffffff
    0x21bf761: cmovle r15d,eax
    0x21bf765: lea    rdi,[rsp+0x38]
    0x21bf76a: call   1f0d280 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::~WeightedVector()@plt>
    0x21bf76f: mov    eax,r15d
    0x21bf772: add    rsp,0x68
    0x21bf776: pop    rbx
    0x21bf777: pop    r12
    0x21bf779: pop    r13
    0x21bf77b: pop    r14
    0x21bf77d: pop    r15
    0x21bf77f: pop    rbp
    0x21bf780: ret
    0x21bf781: jmp    21bf78f
    0x21bf783: jmp    21bf78f
    0x21bf785: jmp    21bf78f
    0x21bf787: jmp    21bf78f
    0x21bf789: jmp    21bf78f
    0x21bf78b: jmp    21bf78f
    0x21bf78d: jmp    21bf78f
    0x21bf78f: mov    rbx,rax
    0x21bf792: lea    rdi,[rsp+0x38]
    0x21bf797: call   1f0d280 <GameCore::Utilities::WeightedVector<GameCore::UnitTypes, 1>::~WeightedVector()@plt>
    0x21bf79c: mov    rdi,rbx
    0x21bf79f: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21bf5b0);
}

// Linux XP2 RVA 0x21bf7b0
bool UnitProduction::IsUnitOfConcern(GameCore::UnitTypes unit, bool ignoreObsoleteUnits) const {
    const auto* row = std::find_if(begin(), end(),
        // Linux XP2 RVA 0x21c0ea0
        [unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != end() && (!ignoreObsoleteUnits || !row->IsObsolete);
}

// Linux XP2 RVA 0x21bf840
bool UnitProduction::IsObsoleteUnitOfConcern(GameCore::UnitTypes unit) const {
    const auto* row = std::find_if(begin(), end(),
        // Linux XP2 RVA 0x21c0eb0
        [unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != end() && row->IsObsolete;
}

// XP2 pending 0x21bf8c0
GameCore::FixedPoint UnitProduction::GetUnitEfficiencyAgainstEnemy(GameCore::UnitTypes unit) const {
    /* XP2 assembly
    0x21bf8c0: push   r15
    0x21bf8c2: push   r14
    0x21bf8c4: push   r13
    0x21bf8c6: push   r12
    0x21bf8c8: push   rbx
    0x21bf8c9: sub    rsp,0x10
    0x21bf8cd: mov    r15,rsi
    0x21bf8d0: mov    r14,rdi
    0x21bf8d3: mov    DWORD PTR [rsp+0x4],edx
    0x21bf8d7: add    r15,0x10
    0x21bf8db: mov    rdi,r15
    0x21bf8de: call   1f8e780 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21bf8e3: mov    rbx,rax
    0x21bf8e6: mov    rdi,r15
    0x21bf8e9: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf8ee: mov    r12,rax
    0x21bf8f1: lea    rax,[rsp+0x4]
    0x21bf8f6: mov    QWORD PTR [rsp+0x8],rax
    0x21bf8fb: cmp    rbx,r12
    0x21bf8fe: je     21bf92b
    0x21bf900: lea    r13,[rsp+0x8]
    0x21bf905: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bf910: mov    rdi,r13
    0x21bf913: mov    rsi,rbx
    0x21bf916: call   21c0ec0 <GameCore::AI::UnitProduction::GetUnitEfficiencyAgainstEnemy(GameCore::UnitTypes) const::$_7::operator()(GameCore::AI::UnitEfficiencyInfo const&) const>
    0x21bf91b: test   al,al
    0x21bf91d: jne    21bf92b
    0x21bf91f: add    rbx,0x168
    0x21bf926: cmp    r12,rbx
    0x21bf929: jne    21bf910
    0x21bf92b: mov    rdi,r15
    0x21bf92e: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bf933: cmp    rbx,rax
    0x21bf936: je     21bf949
    0x21bf938: add    rbx,0x2c
    0x21bf93c: mov    rdi,r14
    0x21bf93f: mov    rsi,rbx
    0x21bf942: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x21bf947: jmp    21bf959
    0x21bf949: movss  xmm0,DWORD PTR [rip+0xc6857b]        # 2e27ecc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x8c>
    0x21bf951: mov    rdi,r14
    0x21bf954: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bf959: mov    rax,r14
    0x21bf95c: add    rsp,0x10
    0x21bf960: pop    rbx
    0x21bf961: pop    r12
    0x21bf963: pop    r13
    0x21bf965: pop    r14
    0x21bf967: pop    r15
    0x21bf969: ret
    */
    xp2::unimplemented(0x21bf8c0);
}

// Linux XP2 RVA 0x21bf970
GameCore::FixedPoint UnitProduction::GetUnitEfficiency(GameCore::UnitTypes unit) const {
    const auto* row = std::find_if(begin(), end(),
        // Linux XP2 RVA 0x21c0ed0
        [&unit](const UnitEfficiencyInfo& entry) { return entry.UnitType == unit; });
    return row != end() ? row->RawEfficiency : FixedPoint{0.0f};
}

// Linux XP2 RVA 0x21bfa20
void UnitProduction::CalculateBestUnitsInCity(const GameCore::City::Instance * city, GameCore::AI::EfficiencyInfoList & efficiencies) const {
    if (!city) return;
    efficiencies.clear();
    efficiencies.push_back(m_offenseUnits.data(), unsigned(m_offenseUnits.size()));
    const auto& queue = city->queue;
    for (auto& row : efficiencies) {
        if (row.UnitType == UnitTypes{-1}) continue;
        const auto scale = [&](FixedPoint& value) {
            const int copies = int(1u + unsigned(queue.GetExtraUnitCopy(int(row.UnitType))));
            value.raw = int((std::int64_t(value.raw) * FixedPoint(copies).raw) >> 8);
        };
        scale(row.EfficiencyAgainstEveryone);
        scale(row.EfficiencyAgainstAllEnemies);
    }
    if (efficiencies.size() > 1) std::stable_sort(efficiencies.begin(), efficiencies.end(), OffenseSort);
}

// XP2 pending 0x21bfb80
GameCore::UnitTypes UnitProduction::GetBestUnitWith(GameCore::UnitAITypes unitType1, GameCore::UnitAITypes unitType2) const {
    /* XP2 assembly
    0x21bfb80: push   rbp
    0x21bfb81: push   r15
    0x21bfb83: push   r14
    0x21bfb85: push   r13
    0x21bfb87: push   r12
    0x21bfb89: push   rbx
    0x21bfb8a: sub    rsp,0x18
    0x21bfb8e: mov    r14d,edx
    0x21bfb91: mov    r15d,esi
    0x21bfb94: mov    rbp,rdi
    0x21bfb97: add    rbp,0x10
    0x21bfb9b: lea    rdi,[rsp+0x8]
    0x21bfba0: movss  xmm0,DWORD PTR [rip+0xc68324]        # 2e27ecc <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x8c>
    0x21bfba8: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21bfbad: mov    rdi,rbp
    0x21bfbb0: call   1f8e780 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21bfbb5: mov    rbx,rax
    0x21bfbb8: mov    rdi,rbp
    0x21bfbbb: call   1eab030 <Types::Vector<GameCore::AI::UnitEfficiencyInfo, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21bfbc0: mov    rbp,rax
    0x21bfbc3: cmp    rbx,rbp
    0x21bfbc6: je     21bfc62
    0x21bfbcc: sub    rbp,rbx
    0x21bfbcf: add    rbx,0x2c
    0x21bfbd3: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x21bfbdb: lea    r12,[rsp+0x10]
    0x21bfbe0: lea    r13,[rsp+0x8]
    0x21bfbe5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21bfbf0: cmp    BYTE PTR [rbx-0x1e],0x0
    0x21bfbf4: je     21bfc50
    0x21bfbf6: xor    esi,esi
    0x21bfbf8: mov    rdi,r12
    0x21bfbfb: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21bfc00: mov    rdi,r13
    0x21bfc03: mov    rsi,r12
    0x21bfc06: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x21bfc0b: test   al,al
    0x21bfc0d: jne    21bfc1e
    0x21bfc0f: mov    rdi,rbx
    0x21bfc12: mov    rsi,r13
    0x21bfc15: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21bfc1a: test   al,al
    0x21bfc1c: je     21bfc50
    0x21bfc1e: mov    edi,DWORD PTR [rbx-0x2c]
    0x21bfc21: mov    esi,r15d
    0x21bfc24: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x21bfc29: test   al,al
    0x21bfc2b: je     21bfc50
    0x21bfc2d: mov    edi,DWORD PTR [rbx-0x2c]
    0x21bfc30: mov    esi,r14d
    0x21bfc33: call   1f756d0 <GameCore::AI::UnitProduction::HasUnitAiType(GameCore::UnitTypes, GameCore::UnitAITypes)@plt>
    0x21bfc38: test   al,al
    0x21bfc3a: je     21bfc50
    0x21bfc3c: mov    rdi,r13
    0x21bfc3f: mov    rsi,rbx
    0x21bfc42: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21bfc47: mov    eax,DWORD PTR [rbx-0x2c]
    0x21bfc4a: mov    DWORD PTR [rsp+0x4],eax
    0x21bfc4e: xchg   ax,ax
    0x21bfc50: add    rbx,0x168
    0x21bfc57: add    rbp,0xfffffffffffffe98
    0x21bfc5e: jne    21bfbf0
    0x21bfc60: jmp    21bfc6a
    0x21bfc62: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x21bfc6a: mov    eax,DWORD PTR [rsp+0x4]
    0x21bfc6e: add    rsp,0x18
    0x21bfc72: pop    rbx
    0x21bfc73: pop    r12
    0x21bfc75: pop    r13
    0x21bfc77: pop    r14
    0x21bfc79: pop    r15
    0x21bfc7b: pop    rbp
    0x21bfc7c: ret
    */
    xp2::unimplemented(0x21bfb80);
}

// Linux XP2 RVA 0x21bfc80
GameCore::UnitAITypes UnitProduction::DefaultUnitAi(GameCore::UnitTypes unit) {
    if (!GlobalAi::IsInstanced() || !GlobalAi::Get().IsInitialized()) return UnitAITypes{-1};
    const auto& manager = Context::Globals::GetGame()->GetGlobalAi().GetUnitEfficiencyManager();
    for (int role = 3; role >= 0; --role)
        if (manager.HasAiType(unit, UnitAITypes(role))) return UnitAITypes(role);
    return UnitAITypes{-1};
}

// Linux XP2 RVA 0x21bfd00
bool UnitProduction::HasUnitTagHashes(GameCore::UnitTypes unit, std::vector<unsigned int> desiredUnitTagHash, std::vector<unsigned int> forbiddenUnitTagHash) {
    const auto desired = resolveTags(desiredUnitTagHash, [](unsigned hash) {
        // Linux XP2 RVA 0x21c0ee0
        return [hash](const Definition::UnitAiType* const& type) { return type->GetAiTypeHash() == hash; };
    });
    const auto forbidden = resolveTags(forbiddenUnitTagHash, [](unsigned hash) {
        // Linux XP2 RVA 0x21c0f00
        return [hash](const Definition::UnitAiType* const& type) { return type->GetAiTypeHash() == hash; };
    });
    for (const auto& row : m_offenseUnits) {
        if (row.UnitType != unit || !row.CanBuild || row.IsObsolete) continue;
        auto has = [unit](UnitAITypes type) { return HasUnitAiType(unit, type); };
        const bool wanted = std::ranges::any_of(desired, has);
        const bool excluded = std::ranges::any_of(forbidden, has);
        if (wanted && !excluded) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21c0030
void UnitProduction::Init(int) {}

// Linux XP2 RVA 0x21c0040
bool UnitProduction::OffenseSortAgainst(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b, GameCore::PlayerTypes enemy) {
    if (a.CanBuild != b.CanBuild) return a.CanBuild;
    if (int(enemy) != -1) {
        const int left = a.EfficiencyAgainstPlayer.at(unsigned(enemy)).raw;
        const int right = b.EfficiencyAgainstPlayer.at(unsigned(enemy)).raw;
        if (left != right) return left > right;
    }
    if (a.EfficiencyAgainstAllEnemies != b.EfficiencyAgainstAllEnemies)
        return a.EfficiencyAgainstAllEnemies.raw > b.EfficiencyAgainstAllEnemies.raw;
    if (a.EfficiencyAgainstEveryone != b.EfficiencyAgainstEveryone)
        return a.EfficiencyAgainstEveryone.raw > b.EfficiencyAgainstEveryone.raw;
    return a.MainCombatStrength > b.MainCombatStrength;
}

// XP2 pending 0x21c0120
bool UnitProduction::DefenseSort(const GameCore::AI::UnitEfficiencyInfo & a, const GameCore::AI::UnitEfficiencyInfo & b) {
    /* XP2 assembly
    0x21c0120: add    rdi,0x30
    0x21c0124: add    rsi,0x30
    0x21c0128: jmp    1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    */
    xp2::unimplemented(0x21c0120);
}

bool UnitProduction::calculationIncomplete() const { return incomplete; }

} // namespace GameCore::AI
