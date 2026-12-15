#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "Simulation/Initialization/GrantPlayer.hpp"

#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/AI/Operation/Relations.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/WMDs.hpp"

#include <algorithm>
#include <cmath>

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x214eba0
unsigned OperationEvaluator::GetRunningOperation() const { return m_operationBackupId; }

// Linux XP2 RVA 0x214ebb0
const GameCore::AI::Operation::OperationDef * OperationEvaluator::GetOp() const { return m_operation; }

// Linux XP2 RVA 0x214ebc0
bool OperationEvaluator::IsValid() const { return m_isValid; }

// Linux XP2 RVA 0x214ed30
const Simulation::PlotCoord & OperationEvaluator::GetTarget() const { return m_target; }

// Linux XP2 RVA 0x214ed40
const Simulation::PlotCoord & OperationEvaluator::GetRally() const { return m_rally; }

// Linux XP2 RVA 0x214f0e0
float OperationEvaluator::GetOdds() const { return m_successRate; }

// Linux XP2 RVA 0x214f0f0
FixedPointT<8> OperationEvaluator::Value() const { return m_presentValue; }

// Linux XP2 RVA 0x2159710
OperationEvaluator::OperationEvaluator(const GameCore::AI::Operation::OperationEvaluator &) = default;

// XP2 pending 0x216fde0
void OperationEvaluator::StartupGame() {
    /* XP2 assembly
    0x216fde0: ret
    */
    xp2::unimplemented(0x216fde0);
}

// XP2 pending 0x216fdf0
void OperationEvaluator::ShutdownGame() {
    /* XP2 assembly
    0x216fdf0: lea    rdi,[rip+0x1a91089]        # 3c00e80 <GameCore::AI::Operation::ms_kVariantManager>
    0x216fdf7: jmp    1e45800 <Data::VariantManager::Clear()@plt>
    */
    xp2::unimplemented(0x216fdf0);
}

// Linux XP2 RVA 0x216fe00
OperationEvaluator::OperationEvaluator(const GameCore::Player::Instance * player)
    : m_operation(nullptr), m_owner(player), m_enemy(nullptr), m_searchPoint(Simulation::PlotCoord::Default()),
      m_combatStrength(-1), m_operationBackupId(UINT32_MAX), m_isValid(false), m_successRate(0),
      m_presentValue{}, m_rally(Simulation::PlotCoord::Default()), m_target(Simulation::PlotCoord::Default()) {}

// Linux XP2 RVA 0x216fe90
// Linux XP2 RVA 0x216fea0
OperationEvaluator::~OperationEvaluator() = default;

// Linux XP2 RVA 0x216fec0
void OperationEvaluator::Reset() {
    m_operation = nullptr;
    m_enemy = nullptr;
    m_operationBackupId = UINT32_MAX;
}

// Linux XP2 RVA 0x216fee0
void OperationEvaluator::Initialize(const GameCore::AI::Operation::OperationDef & op, GameCore::PlayerTypes enemy) {
    m_operation = &op;
    m_enemy = m_owner->game->EditValidPlayer(static_cast<int>(enemy));
    m_isValid = false;
    m_operationBackupId = UINT32_MAX;
}

// Linux XP2 RVA 0x216ff20
void OperationEvaluator::SetBackupTargetSearch(const Simulation::PlotCoord & searchFrom, int searchStrength, GameCore::AI::Operation::Operation * op) {
    m_searchPoint = searchFrom;
    m_combatStrength = searchStrength;
    m_operationBackupId = op->GetControlId();
}

// Linux XP2 RVA 0x216ff40
void OperationEvaluator::Execute(const uint32_t threadId) {
    const auto atWar = [&] {
        if (!m_enemy) return false;
        const auto& game = *m_owner->game;
        const auto* relations = Simulation::Diplomacy::operationRelations(game);
        const auto* wars = relations ? relations : m_owner->GetTargets().relations;
        if (!wars) throw std::logic_error("missing operation diplomacy");
        return wars->IsAtWar(m_owner->GetID(), m_enemy->GetID());
    };
    if (!m_operation || !m_owner || (m_operation->MustBeAtWar && !atWar()) ||
        (m_operation->MustHaveNukes && m_owner->GetWMDs().GetAllWMDCounts() <= 0) ||
        (m_operation->MustHaveMinUnits > 0 &&
         m_owner->GetUnits()->GetCount() < unsigned(m_operation->MustHaveMinUnits))) {
        m_isValid = false;
        return;
    }

    const auto* map = m_owner->game->map_instance;
    const auto& targets = m_owner->GetTargets();
    const auto& knowledge = targets.GetKnowledgeBase();
    m_successRate = -1.0f;
    int i = 0, strength = 0;
    PlotCoord location = PlotCoord::Default();
    FixedPoint targetValue{0};
    while (GetNextPotentialTarget(i, location, strength, targetValue)) {
        if (m_enemy && targetValue.raw <= 0) continue;
        if (!map) throw std::logic_error("operation evaluation requires a map");
        const auto* target = map->grid.GetPlot(location);
        const bool scripted = m_operation->TargetType == targets.resolve("TARGET_SCRIPT_SUPPLIED");
        if (!target && !scripted) return;
        for (const auto& start : targets.GetOperationStartPoints()) {
            const auto rally = m_searchPoint.IsValid() ? m_searchPoint : start;
            const int distance = map->grid.GetPlotDistance(rally, location);
            if (!distance && m_operation->TargetType != targets.resolve("TARGET_FRIENDLY_CITY")) continue;
            const auto* origin = map->grid.GetPlot(rally);
            if (!origin) continue;
            if (!scripted) {
                const Map::Plot::Instance from{map->terrain, *origin, map->regions.owners};
                const Map::Plot::Instance to{map->terrain, *target, map->regions.owners};
                const int limit = from.GetArea() != to.GetArea() ? m_operation->MaxDistInWorld :
                    from.GetRegion() != to.GetRegion() ? m_operation->MaxDistInArea : m_operation->MaxDistInRegion;
                if (limit >= 0 && distance > limit) continue;
            }

            int combat = m_combatStrength;
            if (combat < 0) {
                CivKnowledge::ArmyInfo info;
                combat = knowledge.GetArmyAt(PlayerTypes(m_owner->GetID()), rally, 10, info, 0, 2, false);
            }
            const int enemy = m_enemy ? std::max(1, m_enemy->GetStats()->GetMaxMeleeStrengthTrained()) : 1;
            const int own = std::max(1, m_owner->GetStats()->GetMaxMeleeStrengthTrained());
            const int advantage = int(unsigned(combat) - unsigned(strength));
            const int deficit = std::max(0, int(unsigned(strength) - unsigned(combat)));
            const float base = std::min(0.9f, (float(advantage) / float(std::min(own, enemy)) + 1.0f) * 0.5f);
            const int delay = int(unsigned(deficit) + unsigned(int(float(distance) * 0.75f)));
            float odds = std::pow(0.97f, float(delay)) * base;
            if (m_enemy) {
                if (own < enemy) odds = std::min(odds, float(enemy - own) * -0.75f / 25.0f + 1.0f);
                else odds = std::max(odds, std::min(float(own - enemy) * 0.75f / 25.0f, 1.0f));
            }
            if ((m_operation->MinOddsOfSuccess <= 0 || odds > m_operation->MinOddsOfSuccess) &&
                (!m_target.IsValid() ||
                 targetValue * FixedPoint{odds} >= m_presentValue * FixedPoint{m_successRate})) {
                m_isValid = true;
                m_successRate = odds;
                m_target = location;
                m_rally = rally;
                m_presentValue = targetValue;
            }
            if (m_searchPoint.IsValid()) break;
        }
        if (scripted) {
            m_successRate = 1.0f;
            m_target = m_rally = location;
            m_presentValue = targetValue;
            m_isValid = m_target.IsValid();
        }
    }
}

// Linux XP2 RVA 0x2170530
bool OperationEvaluator::GetNextPotentialTarget(int & i, GameCore::PlotCoord & location, int & strength, FixedPointT<8> & targetValue) const {
    targetValue = 0;
    const auto& targets = m_owner->GetTargets();
    const auto& knowledge = targets.GetKnowledgeBase();
    const auto* running = m_operationBackupId == UINT32_MAX ? nullptr :
        m_owner->GetMilitaryAI().GetOperation(m_operationBackupId);
    const auto& game = *m_owner->game;
    const int owner = m_owner->GetID();
    const auto matches = [&](const char* name) { return m_operation->TargetType == targets.resolve(name); };
    for (;;) {
        float defense = 0.0f;
        bool countArmy = !m_enemy || int(unsigned(m_enemy->GetStats()->GetMaxMeleeStrengthTrained()) + 30u)
            < m_owner->GetStats()->GetMaxMeleeStrengthTrained();
        if (matches("TARGET_ENEMY_COMBAT_DISTRICT") || matches("TARGET_ENEMY_PASSIVE_DISTRICT")) {
            if (!m_enemy) return false;
            const int count = int(knowledge.NumKnownCities());
            for (;;) {
                if (i >= count) return false;
                const auto& city = knowledge.GetKnownCity(unsigned(i++));
                if (!city.OwnedBy(GetEnemy()) || !city.GetLocation().IsValid()) continue;
                // XP2 only fetches another city after an owner or location mismatch.
                // Later rejections increment the cursor while retaining this report.
                if ((!m_operation->TargetParameter && city.GetNumDefenses() > city.GetNumDefensiveDistricts()) ||
                    (running && running->GetTargetPoint() == city.GetLocation()) ||
                    m_owner->GetMilitaryAI().IsActivelyTargeting(city.GetLocation()) ||
                    !std::ranges::any_of(m_owner->GetCities()->GetList(), [&](const auto& entry) {
                        return entry.second.GetCityBuildAI().GetTrade().HasTradePathTo(city.GetId());
                    })) {
                    i = count + 1;
                    break;
                }
                location = city.GetLocation();
                if (!m_operation->MustHaveNukes || !Game::Fallout::Manager::Get(*game.components)->HasFallout(location))
                    targetValue = ValueManager::CityCaptureValue(city.GetId(), m_owner->GetGrandStrategicAI().GetPlayerDiscount(),
                                                                 *m_owner, m_operation->MustHaveNukes, true);
                break;
            }
        } else if (matches("TARGET_ALLY_SUPPORT")) {
            const int count = int(knowledge.NumKnownCities());
            if (!m_enemy || i >= count) return false;
            const auto& city = knowledge.GetKnownCity(unsigned(i));
            const auto* relations = Simulation::Diplomacy::operationRelations(game);
            const auto* wars = relations ? relations : targets.relations;
            if (!wars) throw std::logic_error("missing operation diplomacy");
            CivKnowledge::ArmyInfo info;
            while (i++ < count) {
                if (city.OwnedBy(GetEnemy()) && wars->IsAllied(owner, m_enemy->GetID())) {
                    for (int other : game.GetAliveMajorIDs())
                        if (wars->IsAtWar(owner, other))
                            defense += float(knowledge.GetArmyAt(PlayerTypes(other), city.GetLocation(), 5, info, 0, 2, false));
                } else if (wars->IsAtWar(owner, int(city.GetOwner()))) {
                    defense += float(knowledge.GetArmyAt(GetEnemy(), city.GetLocation(), 5, info, 0, 2, false));
                }
                if (defense > 0) {
                    targetValue = 100;
                    location = city.GetLocation();
                    break;
                }
            }
            countArmy = false;
        } else if (matches("TARGET_BARBARIAN_CAMP")) {
            const auto& camps = knowledge.GetKnownBarbCamps();
            if (i >= int(camps.size())) return false;
            const bool barbarian = game.IsBarbarian(owner);
            if (!barbarian && m_enemy && !game.IsBarbarian(m_enemy->GetID())) return false;
            const auto& camp = camps[i++];
            defense = 6.0f;
            if (!barbarian && !m_enemy) {
                CivKnowledge::ArmyInfo info;
                for (int other : game.GetAliveBarbarianIDs())
                    defense += float(knowledge.GetArmyAt(PlayerTypes(other), camp.GetLocation(), 3, info, 0, 2, false));
            }
            location = camp.GetLocation();
            targetValue = int(camps.size() * 50u);
        } else if (matches("TARGET_FRIENDLY_CITY")) {
            if (m_enemy) return false;
            const int count = int(knowledge.NumKnownCities());
            for (;;) {
                if (i >= count) return false;
                const auto& city = knowledge.GetKnownCity(unsigned(i++));
                if (!city.OwnedBy(PlayerTypes(owner))) continue;
                const auto& list = m_owner->GetCities()->GetList();
                const auto found = list.find(city.GetId().GetID());
                if (found != list.end() && (m_operation->TargetParameter <= 0 ||
                                            found->second.GetCityBuildAI().IsUnderThreat())) {
                    defense = float(city.GetDefense(false));
                    if (city.GetNumDefenses() >= 2) defense *= 1.5f;
                    if (city.GetNumDefensiveDistricts() >= 2) defense *= 1.5f;
                    if (m_operation->MaxTargetStrength < 0 || defense <= float(m_operation->MaxTargetStrength)) {
                        location = city.GetLocation();
                        break;
                    }
                }
                i = count + 1;
                break;
            }
        } else if (matches("TARGET_SETTLE_LOCATION")) {
            const auto excluded = running ? running->GetTargetPoint() : PlotCoord::Default();
            if (i++) return false;
            targetValue = m_owner->GetGrandStrategicAI().GetBestSettleLocation(location, excluded);
            if (targetValue.raw <= 0) return false;
        } else if (matches("TARGET_NAVAL_SUPERIORITY")) {
            if (i++) return false;
            const auto& map = *game.map_instance;
            int population = 0;
            for (const auto& [slot, city] : m_owner->GetCities()->GetList()) {
                if (city.city.GetPopulation() <= population) continue;
                const auto& effects = city.GetBuildQueue().effects;
                const auto* training = effects.units;
                if (!training || !training->creation) throw std::logic_error("missing naval training state");
                if (!training->creation->CanBuildUnitsOfDomain(effects.districts, 0, training->sea_domain_valid)) continue;
                PlotCoord sea = PlotCoord::Default();
                // XP2 callback 0x21715e0 keeps the first non-lake water plot.
                map.grid.IterateNeighbors(map.grid.GetPlot(city.GetLocation()), 4, [&](const Map::IInstance::Plot* tile) {
                    if (!sea.IsValid() && map.build.yields.plots.at(tile->index).IsWater(map.build.yields.defs) &&
                        !map.terrain.land.IsLake(*tile)) sea = tile->GetLocation();
                });
                if (!sea.IsValid()) continue;
                population = city.city.GetPopulation();
                location = sea;
            }
            if (location.IsValid()) {
                for (int id : game.GetAliveMajors())
                    defense = std::max(defense, float(game.GetPlayer(id)->GetStats()->GetMaxMeleeStrengthTrained()));
                targetValue = 100;
            }
        } else if (matches("TARGET_DISASTER_CAPABLE") || matches("TARGET_SCRIPT_SUPPLIED")) {
            throw std::logic_error("unsupported non-stock operation target");
        }

        strength = int(defense);
        if (m_enemy && countArmy) {
            CivKnowledge::ArmyInfo info;
            strength = int(unsigned(strength) + knowledge.GetArmyAt(GetEnemy(), location, 3, info, 0, 2, false));
            if (m_operation->MaxTargetDefense >= 0 && strength > m_operation->MaxTargetDefense) continue;
        }
        return location.IsValid() || matches("TARGET_SCRIPT_SUPPLIED");
    }
}

// Linux XP2 RVA 0x2171420
GameCore::PlayerTypes OperationEvaluator::GetEnemy() const { return PlayerTypes{m_enemy ? m_enemy->GetID() : -1}; }

// XP2 pending 0x2171460
bool OperationEvaluator::GetNextPotentialStartPoint(unsigned int & i, GameCore::PlotCoord & location) const {
    /* XP2 assembly
    0x2171460: push   rbp
    0x2171461: push   r15
    0x2171463: push   r14
    0x2171465: push   r12
    0x2171467: push   rbx
    0x2171468: mov    r14,rdx
    0x217146b: mov    rbx,rsi
    0x217146e: mov    r15,rdi
    0x2171471: lea    r12,[r15+0x40]
    0x2171475: mov    rdi,r12
    0x2171478: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x217147d: test   al,al
    0x217147f: je     2171496
    0x2171481: mov    rax,QWORD PTR [r12]
    0x2171485: mov    QWORD PTR [r14],rax
    0x2171488: mov    eax,DWORD PTR [rbx]
    0x217148a: lea    ecx,[rax+0x1]
    0x217148d: mov    DWORD PTR [rbx],ecx
    0x217148f: test   eax,eax
    0x2171491: sete   al
    0x2171494: jmp    21714f9
    0x2171496: mov    ebp,DWORD PTR [rbx]
    0x2171498: mov    rdi,QWORD PTR [r15+0x30]
    0x217149c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21714a1: mov    rdi,rax
    0x21714a4: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21714a9: mov    rdi,rax
    0x21714ac: call   1f7e3f0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::Size() const@plt>
    0x21714b1: cmp    ebp,eax
    0x21714b3: jae    21714f7
    0x21714b5: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21714c0: mov    rdi,QWORD PTR [r15+0x30]
    0x21714c4: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21714c9: mov    rdi,rax
    0x21714cc: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21714d1: mov    esi,DWORD PTR [rbx]
    0x21714d3: lea    ecx,[rsi+0x1]
    0x21714d6: mov    DWORD PTR [rbx],ecx
    0x21714d8: mov    rdi,rax
    0x21714db: call   1e8c0b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::GetAtIndex(int) const@plt>
    0x21714e0: test   rax,rax
    0x21714e3: je     21714c0
    0x21714e5: mov    rdi,rax
    0x21714e8: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21714ed: mov    rax,QWORD PTR [rax]
    0x21714f0: mov    QWORD PTR [r14],rax
    0x21714f3: mov    al,0x1
    0x21714f5: jmp    21714f9
    0x21714f7: xor    eax,eax
    0x21714f9: pop    rbx
    0x21714fa: pop    r12
    0x21714fc: pop    r14
    0x21714fe: pop    r15
    0x2171500: pop    rbp
    0x2171501: ret
    */
    xp2::unimplemented(0x2171460);
}

} // namespace GameCore::AI::Operation
