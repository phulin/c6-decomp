#include "c6/apostle_operations.hpp"

#include "c6/unit_owner.hpp"

#include <stdexcept>

namespace c6::apostle_operations {
namespace {

Unit& actor(const Rules& rules, const ops::Manager& manager) {
    auto& player = rules.world.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("apostle operation requires the live unit and queue");
    return unit;
}

const Definition* definition(const Rules& rules, Id type) {
    if (Hash(type) >= rules.world.grants.types.size() || Hash(type) >= rules.definitions.size())
        return nullptr;
    return &rules.definitions[type];
}

bool full_check(const Rules& rules, const Unit& unit, bool require_full) {
    if (require_full && unit.religion.GetSpreadCharges() < rules.world.grants.types.at(unit.type).spread_charges) {
        if (rules.failures) rules.failures->push_back(Failure::charges);
        return false;
    }
    const auto* plot = rules.world.religions.map.GetPlot(unit.operations.location);
    if (plot && rules.world.plots.at(plot->index).owner == unit.owner) return true;
    if (rules.failures) rules.failures->push_back(Failure::territory);
    return false;
}

void report_start(const Rules& rules, ops::Manager& manager, Hash hash, Hash visible_event) {
    if (rules.observer_can_see_player)
        manager.Send({ops::EventType(0xb6b48d9c), 0, manager.operations.location.x, manager.operations.location.y});
    manager.Send({ops::EventType::started, hash, 0});
    if (rules.visible_to_local_player) manager.Send({ops::EventType(0x981a9186), visible_event});
}

void consume(const Rules& rules, ops::Manager& manager, Unit& unit) {
    manager.Send({ops::EventType(0xc1300ee7), 0, 0});
    rules.world.DelayedDestroy(&unit);
}

void finish_moves(const Rules& rules, Unit& unit) {
    auto& grants = rules.world.grants;
    grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
}

// CanStart stops on the first barbarian. Start snapshots all keys before
// calling ChangeOwner, which modifies both rosters and the plot containers.
bool find_barbarians(const Rules& rules, const Unit& unit,
                     std::vector<initialization::Occupant>* targets) {
    const auto& grants = rules.world.grants;
    const auto scan = [&](PlotCoord location) {
        for (const auto key : grants.occupants.GetUnits(location, 0)) {
            if (!grants.game.IsBarbarian(key.owner)) continue;
            if (!targets) return true;
            targets->push_back(key);
        }
        return false;
    };
    for (Id direction = 0; direction < 6; ++direction) {
        const auto* plot = rules.world.religions.map.GetAdjacentPlot(unit.operations.location, direction);
        if (plot && scan(plot->location)) return true;
    }
    return scan(unit.operations.location);
}

} // namespace

// Linux XP2 RVA 0x213cce0
bool Definition::IsEvangelizeBelief() const { return evangelize; }

// Linux XP2 RVA 0x2273880
void Definition::SetIsEvangelizeBelief(bool value) { evangelize = value; }

// Linux XP2 RVA 0x26d76c0
bool Definition::IsLaunchInquisition() const { return inquisition; }

// Linux XP2 RVA 0x2273950
void Definition::SetIsLaunchInquisition(bool value) { inquisition = value; }

// Linux XP2 RVA 0x23a5520
bool AdjustInquisitionStartCharges::Initialize(std::optional<religion::Q8> amount_q8) {
    amount = amount_q8.value_or(-256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a55b0
bool AdjustInquisitionStartCharges::Apply(religion::PlayerReligion& player) const {
    player.SetStartInquisitionCharges(amount);
    return true;
}

// Linux XP2 RVA 0x23a55d0
bool AdjustInquisitionStartCharges::Remove(religion::PlayerReligion& player) const {
    player.SetStartInquisitionCharges(-1);
    return true;
}

// Linux XP2 RVA 0x23a55f0
bool AdjustInquisitionStartCharges::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23568d0
bool AdjustUnitConvertsBarbarians::Initialize(std::optional<bool> value) {
    converts = value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x2356940
bool AdjustUnitConvertsBarbarians::Apply(Unit& unit) const {
    unit.religion.SetConvertsBarbarians(converts != 0);
    return true;
}

// Linux XP2 RVA 0x2356970
bool AdjustUnitConvertsBarbarians::Remove(Unit& unit) const {
    unit.religion.SetConvertsBarbarians(converts == 0);
    return true;
}

// Linux XP2 RVA 0x2d9cd70
EvangelizeBelief::EvangelizeBelief(Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2d9d090
Hash EvangelizeBelief::GetOperationHash() { return 0xa4a61aed; }

// Linux XP2 RVA 0x2d9cd40
Id EvangelizeBelief::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9cd00
std::unique_ptr<EvangelizeBelief> EvangelizeBelief::Create(Rules& rules) {
    return std::make_unique<EvangelizeBelief>(rules);
}

// Linux XP2 RVA 0x2d9ccd0
bool EvangelizeBelief::Register(Registry& registry, Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2d9cda0
bool EvangelizeBelief::CanStart(const ops::Manager& manager, const ops::Operation&,
                                std::optional<PlotCoord>, bool visible_only) const {
    const auto& unit = actor(rules, manager);
    const auto* def = definition(rules, unit.type);
    if (!def || !def->IsEvangelizeBelief()) return false;
    const auto& player = rules.world.grants.players.at(unit.owner).religion;
    const auto& game = rules.world.religions;
    if (!player.HasCreatedReligion(game) ||
        game.HasBeliefEachType(player.GetReligionTypeCreated(game), player) ||
        !manager.unit.CanMove()) return false;
    return visible_only || full_check(rules, unit, true);
}

// Linux XP2 RVA 0x2d9cf40
void EvangelizeBelief::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = actor(rules, manager);
    report_start(rules, manager, hash, 0x16f63841);
    auto& player = rules.world.grants.players.at(unit.owner).religion;
    player.ChangeNumBeliefsEarned(1, rules.world.religions, rules.effects);
    consume(rules, manager, unit);
    data.remove = true;
}

// Linux XP2 RVA 0x2da0040
LaunchInquisition::LaunchInquisition(Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2da03e0
Hash LaunchInquisition::GetOperationHash() { return 0xbcc1d2a7; }

// Linux XP2 RVA 0x2da0010
Id LaunchInquisition::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9ffd0
std::unique_ptr<LaunchInquisition> LaunchInquisition::Create(Rules& rules) {
    return std::make_unique<LaunchInquisition>(rules);
}

// Linux XP2 RVA 0x2d9ffa0
bool LaunchInquisition::Register(Registry& registry, Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2da0070
bool LaunchInquisition::CanStart(const ops::Manager& manager, const ops::Operation&,
                                 std::optional<PlotCoord>, bool visible_only) const {
    const auto& unit = actor(rules, manager);
    const auto* def = definition(rules, unit.type);
    if (!def || !def->IsLaunchInquisition() || !manager.unit.CanMove()) return false;
    const auto& player = rules.world.grants.players.at(unit.owner).religion;
    if (!player.HasCreatedReligion(rules.world.religions) || player.HasLaunchedInquisition()) return false;
    return visible_only || full_check(rules, unit, player.GetStartInquisitionCharges() == -1);
}

// Linux XP2 RVA 0x2da0200
void LaunchInquisition::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = actor(rules, manager);
    report_start(rules, manager, hash, 0x63136d46);
    auto& player = rules.world.grants.players.at(unit.owner).religion;
    player.SetLaunchedInquisition(true);
    const auto type = player.GetReligionTypeCreated(rules.world.religions);
    rules.world.religions.inquisition_launched.Emit(player.id, type);
    if (rules.inquisition_launched) rules.inquisition_launched(player.id, type);
    const auto cost = player.GetStartInquisitionCharges();
    if (cost != -1 && cost < unit.religion.GetSpreadCharges()) {
        unit.religion.ChangeSpreadCharges(Id(0u - Hash(cost)), manager.effects);
        finish_moves(rules, unit);
    } else {
        consume(rules, manager, unit);
    }
    data.remove = true;
}

// Linux XP2 RVA 0x2d9b320
ConvertBarbarians::ConvertBarbarians(Rules& rules) : BaseHandler(GetOperationHash()), rules(rules) {}

// Linux XP2 RVA 0x2d9b900
Hash ConvertBarbarians::GetOperationHash() { return 0x4cab9003; }

// Linux XP2 RVA 0x2d9b2f0
Id ConvertBarbarians::GetOperationType(const ops::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9b2b0
std::unique_ptr<ConvertBarbarians> ConvertBarbarians::Create(Rules& rules) {
    return std::make_unique<ConvertBarbarians>(rules);
}

// Linux XP2 RVA 0x2d9b280
bool ConvertBarbarians::Register(Registry& registry, Rules& rules) {
    return registry.Register(Create(rules));
}

// Linux XP2 RVA 0x2d9b350
bool ConvertBarbarians::CanStart(const ops::Manager& manager, const ops::Operation&,
                                 std::optional<PlotCoord>, bool visible_only) const {
    const auto& unit = actor(rules, manager);
    if (unit.religion.GetSpreadCharges() <= 0 || !unit.religion.IsConvertsBarbarians() ||
        !manager.unit.CanMove()) return false;
    return visible_only || find_barbarians(rules, unit, nullptr);
}

// Linux XP2 RVA 0x2d9b500
void ConvertBarbarians::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = actor(rules, manager);
    report_start(rules, manager, hash, 0x70d07fde);
    std::vector<initialization::Occupant> targets;
    find_barbarians(rules, unit, &targets);
    for (const auto key : targets) {
        if (!rules.transfer || &rules.transfer->lifetime.world != &rules.world)
            throw std::invalid_argument("conversion requires the live ownership manager");
        auto* target = rules.world.grants.players.at(key.owner).FindByID(key.id);
        rules.transfer->ChangeOwner(target, unit.owner, false, true);
    }
    unit.religion.ChangeSpreadCharges(-1, manager.effects);
    if (unit.religion.GetSpreadCharges() > 0) finish_moves(rules, unit);
    else consume(rules, manager, unit);
    data.action = true;
}

} // namespace c6::apostle_operations

#if 0 // XP2 scaffold
// GameCore::Definition::Unit
// XP2 pending 0x2273330
GameCore::Definition::Unit::Unit() {
    throw "TODO: reconstruct 0x2273330";
}
// XP2 pending 0x22811d0
GameCore::Definition::Unit::~Unit() {
    throw "TODO: reconstruct 0x22811d0";
}
// XP2 pending 0x2281360
GameCore::Definition::Unit::~Unit() {
    throw "TODO: reconstruct 0x2281360";
}
// XP2 pending 0x2114a70
int32 GameCore::Definition::Unit::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2114a70";
}
// XP2 pending 0x22736f0
void GameCore::Definition::Unit::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x22736f0";
}
// XP2 pending 0x1fcccb0
uint32 GameCore::Definition::Unit::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x1fcccb0";
}
// XP2 pending 0x230f6e0
void GameCore::Definition::Unit::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x230f6e0";
}
// XP2 pending 0x1fe52c0
uint32 GameCore::Definition::Unit::GetTypeHash() const {
    throw "TODO: reconstruct 0x1fe52c0";
}
// XP2 pending 0x20e2c00
const char * GameCore::Definition::Unit::GetTypeName() const {
    throw "TODO: reconstruct 0x20e2c00";
}
// XP2 pending 0x221af40
void GameCore::Definition::Unit::SetAdvisorType(const char * advisorType) {
    throw "TODO: reconstruct 0x221af40";
}
// XP2 pending 0x2c2c580
int32 GameCore::Definition::Unit::GetAirSlots() const {
    throw "TODO: reconstruct 0x2c2c580";
}
// XP2 pending 0x2273700
void GameCore::Definition::Unit::SetAirSlots(int32 airSlots) {
    throw "TODO: reconstruct 0x2273700";
}
// XP2 pending 0x2bab600
bool GameCore::Definition::Unit::IsAllowBarbarians() const {
    throw "TODO: reconstruct 0x2bab600";
}
// XP2 pending 0x2273710
void GameCore::Definition::Unit::SetIsAllowBarbarians(bool allowBarbarians) {
    throw "TODO: reconstruct 0x2273710";
}
// XP2 pending 0x21c1010
int32 GameCore::Definition::Unit::GetAntiAirCombat() const {
    throw "TODO: reconstruct 0x21c1010";
}
// XP2 pending 0x2273730
void GameCore::Definition::Unit::SetAntiAirCombat(int32 antiAirCombat) {
    throw "TODO: reconstruct 0x2273730";
}
// XP2 pending 0x2273740
void GameCore::Definition::Unit::SetBaseMoves(int32 baseMoves) {
    throw "TODO: reconstruct 0x2273740";
}
// XP2 pending 0x2c2c110
int32 GameCore::Definition::Unit::GetBaseSightRange() const {
    throw "TODO: reconstruct 0x2c2c110";
}
// XP2 pending 0x2273750
void GameCore::Definition::Unit::SetBaseSightRange(int32 baseSightRange) {
    throw "TODO: reconstruct 0x2273750";
}
// XP2 pending 0x1fe4c30
int32 GameCore::Definition::Unit::GetBombard() const {
    throw "TODO: reconstruct 0x1fe4c30";
}
// XP2 pending 0x2273760
void GameCore::Definition::Unit::SetBombard(int32 bombard) {
    throw "TODO: reconstruct 0x2273760";
}
// XP2 pending 0x2273770
void GameCore::Definition::Unit::SetBuildCharges(int32 buildCharges) {
    throw "TODO: reconstruct 0x2273770";
}
// XP2 pending 0x293eb10
bool GameCore::Definition::Unit::IsCanCapture() const {
    throw "TODO: reconstruct 0x293eb10";
}
// XP2 pending 0x2273780
void GameCore::Definition::Unit::SetIsCanCapture(bool canCapture) {
    throw "TODO: reconstruct 0x2273780";
}
// XP2 pending 0x2c19270
bool GameCore::Definition::Unit::IsCanEarnExperience() const {
    throw "TODO: reconstruct 0x2c19270";
}
// XP2 pending 0x22737a0
void GameCore::Definition::Unit::SetIsCanEarnExperience(bool canEarnExperience) {
    throw "TODO: reconstruct 0x22737a0";
}
// XP2 pending 0x28e1420
bool GameCore::Definition::Unit::IsCanRetreatWhenCaptured() const {
    throw "TODO: reconstruct 0x28e1420";
}
// XP2 pending 0x22737c0
void GameCore::Definition::Unit::SetIsCanRetreatWhenCaptured(bool canRetreatWhenCaptured) {
    throw "TODO: reconstruct 0x22737c0";
}
// XP2 pending 0x2be2470
bool GameCore::Definition::Unit::IsCanTargetAir() const {
    throw "TODO: reconstruct 0x2be2470";
}
// XP2 pending 0x22737e0
void GameCore::Definition::Unit::SetIsCanTargetAir(bool canTargetAir) {
    throw "TODO: reconstruct 0x22737e0";
}
// XP2 pending 0x2bab5e0
bool GameCore::Definition::Unit::IsCanTrain() const {
    throw "TODO: reconstruct 0x2bab5e0";
}
// XP2 pending 0x2273800
void GameCore::Definition::Unit::SetIsCanTrain(bool canTrain) {
    throw "TODO: reconstruct 0x2273800";
}
// XP2 pending 0x1fe4c20
int32 GameCore::Definition::Unit::GetCombat() const {
    throw "TODO: reconstruct 0x1fe4c20";
}
// XP2 pending 0x2273820
void GameCore::Definition::Unit::SetCombat(int32 combat) {
    throw "TODO: reconstruct 0x2273820";
}
// XP2 pending 0x20037d0
int32 GameCore::Definition::Unit::GetCost() const {
    throw "TODO: reconstruct 0x20037d0";
}
// XP2 pending 0x2273830
void GameCore::Definition::Unit::SetCost(int32 cost) {
    throw "TODO: reconstruct 0x2273830";
}
// XP2 pending 0x2baaa30
uint32 GameCore::Definition::Unit::GetCostProgressionModelHash() const {
    throw "TODO: reconstruct 0x2baaa30";
}
// XP2 pending 0x221afb0
void GameCore::Definition::Unit::SetCostProgressionModel(const char * costProgressionModel) {
    throw "TODO: reconstruct 0x221afb0";
}
// XP2 pending 0x2baaa40
int32 GameCore::Definition::Unit::GetCostProgressionParam1() const {
    throw "TODO: reconstruct 0x2baaa40";
}
// XP2 pending 0x2273840
void GameCore::Definition::Unit::SetCostProgressionParam1(int32 costProgressionParam1) {
    throw "TODO: reconstruct 0x2273840";
}
// XP2 pending 0x221aff0
void GameCore::Definition::Unit::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x221aff0";
}
// XP2 pending 0x2c2c120
int32 GameCore::Definition::Unit::GetDisasterCharges() const {
    throw "TODO: reconstruct 0x2c2c120";
}
// XP2 pending 0x2273850
void GameCore::Definition::Unit::SetDisasterCharges(int32 disasterCharges) {
    throw "TODO: reconstruct 0x2273850";
}
// XP2 pending 0x1fcd140
const char * GameCore::Definition::Unit::GetDomain() const {
    throw "TODO: reconstruct 0x1fcd140";
}
// XP2 pending 0x1fe5870
uint32 GameCore::Definition::Unit::GetDomainHash() const {
    throw "TODO: reconstruct 0x1fe5870";
}
// XP2 pending 0x221b060
void GameCore::Definition::Unit::SetDomain(const char * domain) {
    throw "TODO: reconstruct 0x221b060";
}
// XP2 pending 0x285fa40
bool GameCore::Definition::Unit::IsEnabledByReligion() const {
    throw "TODO: reconstruct 0x285fa40";
}
// XP2 pending 0x2273860
void GameCore::Definition::Unit::SetIsEnabledByReligion(bool enabledByReligion) {
    throw "TODO: reconstruct 0x2273860";
}
// XP2 pending 0x206dff0
bool GameCore::Definition::Unit::IsExtractsArtifacts() const {
    throw "TODO: reconstruct 0x206dff0";
}
// XP2 pending 0x22738a0
void GameCore::Definition::Unit::SetIsExtractsArtifacts(bool extractsArtifacts) {
    throw "TODO: reconstruct 0x22738a0";
}
// XP2 pending 0x221b0a0
void GameCore::Definition::Unit::SetFlavor(const char * flavor) {
    throw "TODO: reconstruct 0x221b0a0";
}
// XP2 pending 0x241ff50
const char * GameCore::Definition::Unit::GetFormationClass() const {
    throw "TODO: reconstruct 0x241ff50";
}
// XP2 pending 0x2429d80
uint32 GameCore::Definition::Unit::GetFormationClassHash() const {
    throw "TODO: reconstruct 0x2429d80";
}
// XP2 pending 0x221b110
void GameCore::Definition::Unit::SetFormationClass(const char * formationClass) {
    throw "TODO: reconstruct 0x221b110";
}
// XP2 pending 0x1fe5270
bool GameCore::Definition::Unit::IsFoundCity() const {
    throw "TODO: reconstruct 0x1fe5270";
}
// XP2 pending 0x22738c0
void GameCore::Definition::Unit::SetIsFoundCity(bool foundCity) {
    throw "TODO: reconstruct 0x22738c0";
}
// XP2 pending 0x22738e0
void GameCore::Definition::Unit::SetIsFoundReligion(bool foundReligion) {
    throw "TODO: reconstruct 0x22738e0";
}
// XP2 pending 0x2273900
void GameCore::Definition::Unit::SetIsIgnoreMoves(bool ignoreMoves) {
    throw "TODO: reconstruct 0x2273900";
}
// XP2 pending 0x2d8ce50
bool GameCore::Definition::Unit::IsImmediatelyName() const {
    throw "TODO: reconstruct 0x2d8ce50";
}
// XP2 pending 0x2273920
void GameCore::Definition::Unit::SetIsImmediatelyName(bool immediatelyName) {
    throw "TODO: reconstruct 0x2273920";
}
// XP2 pending 0x2273940
void GameCore::Definition::Unit::SetInitialLevel(int32 initialLevel) {
    throw "TODO: reconstruct 0x2273940";
}
// XP2 pending 0x221b150
void GameCore::Definition::Unit::SetLeaderType(const char * leaderType) {
    throw "TODO: reconstruct 0x221b150";
}
// XP2 pending 0x20a8e30
int32 GameCore::Definition::Unit::GetMaintenance() const {
    throw "TODO: reconstruct 0x20a8e30";
}
// XP2 pending 0x2273970
void GameCore::Definition::Unit::SetMaintenance(int32 maintenance) {
    throw "TODO: reconstruct 0x2273970";
}
// XP2 pending 0x2273980
void GameCore::Definition::Unit::SetIsMakeTradeRoute(bool makeTradeRoute) {
    throw "TODO: reconstruct 0x2273980";
}
// XP2 pending 0x221b1c0
void GameCore::Definition::Unit::SetMandatoryObsoleteCivic(const char * mandatoryObsoleteCivic) {
    throw "TODO: reconstruct 0x221b1c0";
}
// XP2 pending 0x221b230
void GameCore::Definition::Unit::SetMandatoryObsoleteTech(const char * mandatoryObsoleteTech) {
    throw "TODO: reconstruct 0x221b230";
}
// XP2 pending 0x1fe2730
bool GameCore::Definition::Unit::IsMustPurchase() const {
    throw "TODO: reconstruct 0x1fe2730";
}
// XP2 pending 0x22739a0
void GameCore::Definition::Unit::SetIsMustPurchase(bool mustPurchase) {
    throw "TODO: reconstruct 0x22739a0";
}
// XP2 pending 0x21e3aa0
const char * GameCore::Definition::Unit::GetName() const {
    throw "TODO: reconstruct 0x21e3aa0";
}
// XP2 pending 0x221b2a0
void GameCore::Definition::Unit::SetName(const char * name) {
    throw "TODO: reconstruct 0x221b2a0";
}
// XP2 pending 0x2baa480
int32 GameCore::Definition::Unit::GetNumRandomChoices() const {
    throw "TODO: reconstruct 0x2baa480";
}
// XP2 pending 0x22739c0
void GameCore::Definition::Unit::SetNumRandomChoices(int32 numRandomChoices) {
    throw "TODO: reconstruct 0x22739c0";
}
// XP2 pending 0x221b2c0
void GameCore::Definition::Unit::SetObsoleteCivic(const char * obsoleteCivic) {
    throw "TODO: reconstruct 0x221b2c0";
}
// XP2 pending 0x221b330
void GameCore::Definition::Unit::SetObsoleteTech(const char * obsoleteTech) {
    throw "TODO: reconstruct 0x221b330";
}
// XP2 pending 0x203b6f0
int32 GameCore::Definition::Unit::GetParkCharges() const {
    throw "TODO: reconstruct 0x203b6f0";
}
// XP2 pending 0x22739d0
void GameCore::Definition::Unit::SetParkCharges(int32 parkCharges) {
    throw "TODO: reconstruct 0x22739d0";
}
// XP2 pending 0x281db00
GameCore::Optional<int> GameCore::Definition::Unit::GetPopulationCost() const {
    throw "TODO: reconstruct 0x281db00";
}
// XP2 pending 0x22739e0
void GameCore::Definition::Unit::SetPopulationCost(const GameCore::Optional<int> & populationCost) {
    throw "TODO: reconstruct 0x22739e0";
}
// XP2 pending 0x2a811f0
const char * GameCore::Definition::Unit::GetPrereqCivic() const {
    throw "TODO: reconstruct 0x2a811f0";
}
// XP2 pending 0x221b3a0
void GameCore::Definition::Unit::SetPrereqCivic(const char * prereqCivic) {
    throw "TODO: reconstruct 0x221b3a0";
}
// XP2 pending 0x221b410
void GameCore::Definition::Unit::SetPrereqDistrict(const char * prereqDistrict) {
    throw "TODO: reconstruct 0x221b410";
}
// XP2 pending 0x285fa90
GameCore::Optional<int> GameCore::Definition::Unit::GetPrereqPopulation() const {
    throw "TODO: reconstruct 0x285fa90";
}
// XP2 pending 0x22739f0
void GameCore::Definition::Unit::SetPrereqPopulation(const GameCore::Optional<int> & prereqPopulation) {
    throw "TODO: reconstruct 0x22739f0";
}
// XP2 pending 0x2b8e7d0
const char * GameCore::Definition::Unit::GetPrereqTech() const {
    throw "TODO: reconstruct 0x2b8e7d0";
}
// XP2 pending 0x221b480
void GameCore::Definition::Unit::SetPrereqTech(const char * prereqTech) {
    throw "TODO: reconstruct 0x221b480";
}
// XP2 pending 0x242d1e0
uint32 GameCore::Definition::Unit::GetPromotionClassHash() const {
    throw "TODO: reconstruct 0x242d1e0";
}
// XP2 pending 0x221b4f0
void GameCore::Definition::Unit::SetPromotionClass(const char * promotionClass) {
    throw "TODO: reconstruct 0x221b4f0";
}
// XP2 pending 0x221b570
void GameCore::Definition::Unit::SetPseudoYieldType(const char * pseudoYieldType) {
    throw "TODO: reconstruct 0x221b570";
}
// XP2 pending 0x200dd30
uint32 GameCore::Definition::Unit::GetPurchaseYieldHash() const {
    throw "TODO: reconstruct 0x200dd30";
}
// XP2 pending 0x221b5e0
void GameCore::Definition::Unit::SetPurchaseYield(const char * purchaseYield) {
    throw "TODO: reconstruct 0x221b5e0";
}
// XP2 pending 0x21c1000
int32 GameCore::Definition::Unit::GetRange() const {
    throw "TODO: reconstruct 0x21c1000";
}
// XP2 pending 0x2273a00
void GameCore::Definition::Unit::SetRange(int32 range) {
    throw "TODO: reconstruct 0x2273a00";
}
// XP2 pending 0x1fe56b0
int32 GameCore::Definition::Unit::GetRangedCombat() const {
    throw "TODO: reconstruct 0x1fe56b0";
}
// XP2 pending 0x2273a10
void GameCore::Definition::Unit::SetRangedCombat(int32 rangedCombat) {
    throw "TODO: reconstruct 0x2273a10";
}
// XP2 pending 0x21d6420
int32 GameCore::Definition::Unit::GetReligionEvictPercent() const {
    throw "TODO: reconstruct 0x21d6420";
}
// XP2 pending 0x2273a20
void GameCore::Definition::Unit::SetReligionEvictPercent(int32 religionEvictPercent) {
    throw "TODO: reconstruct 0x2273a20";
}
// XP2 pending 0x21d63f0
int32 GameCore::Definition::Unit::GetReligiousHealCharges() const {
    throw "TODO: reconstruct 0x21d63f0";
}
// XP2 pending 0x2273a30
void GameCore::Definition::Unit::SetReligiousHealCharges(int32 religiousHealCharges) {
    throw "TODO: reconstruct 0x2273a30";
}
// XP2 pending 0x2179f40
int32 GameCore::Definition::Unit::GetReligiousStrength() const {
    throw "TODO: reconstruct 0x2179f40";
}
// XP2 pending 0x2273a40
void GameCore::Definition::Unit::SetReligiousStrength(int32 religiousStrength) {
    throw "TODO: reconstruct 0x2273a40";
}
// XP2 pending 0x21d6400
bool GameCore::Definition::Unit::IsRequiresInquisition() const {
    throw "TODO: reconstruct 0x21d6400";
}
// XP2 pending 0x2273a50
void GameCore::Definition::Unit::SetIsRequiresInquisition(bool requiresInquisition) {
    throw "TODO: reconstruct 0x2273a50";
}
// XP2 pending 0x21d63e0
int32 GameCore::Definition::Unit::GetSpreadCharges() const {
    throw "TODO: reconstruct 0x21d63e0";
}
// XP2 pending 0x2273a70
void GameCore::Definition::Unit::SetSpreadCharges(int32 spreadCharges) {
    throw "TODO: reconstruct 0x2273a70";
}
// XP2 pending 0x2273a80
void GameCore::Definition::Unit::SetIsSpy(bool spy) {
    throw "TODO: reconstruct 0x2273a80";
}
// XP2 pending 0x2889800
bool GameCore::Definition::Unit::IsStackable() const {
    throw "TODO: reconstruct 0x2889800";
}
// XP2 pending 0x2273aa0
void GameCore::Definition::Unit::SetIsStackable(bool stackable) {
    throw "TODO: reconstruct 0x2273aa0";
}
// XP2 pending 0x285f7f0
const char * GameCore::Definition::Unit::GetStrategicResource() const {
    throw "TODO: reconstruct 0x285f7f0";
}
// XP2 pending 0x221b660
void GameCore::Definition::Unit::SetStrategicResource(const char * strategicResource) {
    throw "TODO: reconstruct 0x221b660";
}
// XP2 pending 0x27f5320
bool GameCore::Definition::Unit::IsTeamVisibility() const {
    throw "TODO: reconstruct 0x27f5320";
}
// XP2 pending 0x2273ac0
void GameCore::Definition::Unit::SetIsTeamVisibility(bool teamVisibility) {
    throw "TODO: reconstruct 0x2273ac0";
}
// XP2 pending 0x2889820
bool GameCore::Definition::Unit::IsTrackReligion() const {
    throw "TODO: reconstruct 0x2889820";
}
// XP2 pending 0x2273ae0
void GameCore::Definition::Unit::SetIsTrackReligion(bool trackReligion) {
    throw "TODO: reconstruct 0x2273ae0";
}
// XP2 pending 0x29c75d0
const char * GameCore::Definition::Unit::GetTraitType() const {
    throw "TODO: reconstruct 0x29c75d0";
}
// XP2 pending 0x221b6d0
void GameCore::Definition::Unit::SetTraitType(const char * traitType) {
    throw "TODO: reconstruct 0x221b6d0";
}
// XP2 pending 0x1fe4b00
const char * GameCore::Definition::Unit::GetUnitType() const {
    throw "TODO: reconstruct 0x1fe4b00";
}
// XP2 pending 0x1fe5a70
uint32 GameCore::Definition::Unit::GetUnitTypeHash() const {
    throw "TODO: reconstruct 0x1fe5a70";
}
// XP2 pending 0x221b740
void GameCore::Definition::Unit::SetUnitType(const char * unitType) {
    throw "TODO: reconstruct 0x221b740";
}
// XP2 pending 0x21a3b60
bool GameCore::Definition::Unit::IsUseMaxMeleeTrainedStrength() const {
    throw "TODO: reconstruct 0x21a3b60";
}
// XP2 pending 0x2273b00
void GameCore::Definition::Unit::SetIsUseMaxMeleeTrainedStrength(bool useMaxMeleeTrainedStrength) {
    throw "TODO: reconstruct 0x2273b00";
}
// XP2 pending 0x21d64f0
bool GameCore::Definition::Unit::IsWMDCapable() const {
    throw "TODO: reconstruct 0x21d64f0";
}
// XP2 pending 0x2273b20
void GameCore::Definition::Unit::SetIsWMDCapable(bool wMDCapable) {
    throw "TODO: reconstruct 0x2273b20";
}
// XP2 pending 0x21c1180
bool GameCore::Definition::Unit::IsZoneOfControl() const {
    throw "TODO: reconstruct 0x21c1180";
}
// XP2 pending 0x2273b40
void GameCore::Definition::Unit::SetIsZoneOfControl(bool zoneOfControl) {
    throw "TODO: reconstruct 0x2273b40";
}
// XP2 pending 0x2166960
const GameCore::Definition::UnitAiInfoReferenceCollection & GameCore::Definition::Unit::GetAiInfoCollection() const {
    throw "TODO: reconstruct 0x2166960";
}
// XP2 pending 0x2323b40
void GameCore::Definition::Unit::SetAiInfoCollection(GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection) {
    throw "TODO: reconstruct 0x2323b40";
}
// XP2 pending 0x21d55e0
const GameCore::Definition::UnitUpgradeReferenceCollection & GameCore::Definition::Unit::GetBaseUnitCollection() const {
    throw "TODO: reconstruct 0x21d55e0";
}
// XP2 pending 0x2323ec0
void GameCore::Definition::Unit::SetBaseUnitCollection(GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection) {
    throw "TODO: reconstruct 0x2323ec0";
}
// XP2 pending 0x2323f80
void GameCore::Definition::Unit::SetBonusMinorStartingUnitCollection(GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    throw "TODO: reconstruct 0x2323f80";
}
// XP2 pending 0x21d65b0
const GameCore::Definition::UnitCaptureReferenceCollection & GameCore::Definition::Unit::GetCaptureCollection() const {
    throw "TODO: reconstruct 0x21d65b0";
}
// XP2 pending 0x2324270
void GameCore::Definition::Unit::SetCaptureCollection(GameCore::Definition::UnitCaptureReferenceCollection && captureCollection) {
    throw "TODO: reconstruct 0x2324270";
}
// XP2 pending 0x2324330
void GameCore::Definition::Unit::SetMajorStartingUnitCollection(GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    throw "TODO: reconstruct 0x2324330";
}
// XP2 pending 0x2bf54b0
const GameCore::Definition::Civic * GameCore::Definition::Unit::GetMandatoryObsoleteCivicReference() const {
    throw "TODO: reconstruct 0x2bf54b0";
}
// XP2 pending 0x2324360
void GameCore::Definition::Unit::SetMandatoryObsoleteCivicReference(const GameCore::Definition::Civic * mandatoryObsoleteCivicReference) {
    throw "TODO: reconstruct 0x2324360";
}
// XP2 pending 0x2bf54a0
const GameCore::Definition::Technology * GameCore::Definition::Unit::GetMandatoryObsoleteTechReference() const {
    throw "TODO: reconstruct 0x2bf54a0";
}
// XP2 pending 0x2324390
void GameCore::Definition::Unit::SetMandatoryObsoleteTechReference(const GameCore::Definition::Technology * mandatoryObsoleteTechReference) {
    throw "TODO: reconstruct 0x2324390";
}
// XP2 pending 0x2bf54d0
const GameCore::Definition::Civic * GameCore::Definition::Unit::GetObsoleteCivicReference() const {
    throw "TODO: reconstruct 0x2bf54d0";
}
// XP2 pending 0x23243c0
void GameCore::Definition::Unit::SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference) {
    throw "TODO: reconstruct 0x23243c0";
}
// XP2 pending 0x2bf54c0
const GameCore::Definition::Technology * GameCore::Definition::Unit::GetObsoleteTechReference() const {
    throw "TODO: reconstruct 0x2bf54c0";
}
// XP2 pending 0x23243f0
void GameCore::Definition::Unit::SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference) {
    throw "TODO: reconstruct 0x23243f0";
}
// XP2 pending 0x1fe26a0
const GameCore::Definition::BuildingReferenceCollection & GameCore::Definition::Unit::GetPrereqBuildingCollection() const {
    throw "TODO: reconstruct 0x1fe26a0";
}
// XP2 pending 0x2324420
void GameCore::Definition::Unit::SetPrereqBuildingCollection(GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection) {
    throw "TODO: reconstruct 0x2324420";
}
// XP2 pending 0x1fe2690
const GameCore::Definition::Civic * GameCore::Definition::Unit::GetPrereqCivicReference() const {
    throw "TODO: reconstruct 0x1fe2690";
}
// XP2 pending 0x2324450
void GameCore::Definition::Unit::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    throw "TODO: reconstruct 0x2324450";
}
// XP2 pending 0x21d63c0
const GameCore::Definition::District * GameCore::Definition::Unit::GetPrereqDistrictReference() const {
    throw "TODO: reconstruct 0x21d63c0";
}
// XP2 pending 0x2324480
void GameCore::Definition::Unit::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) {
    throw "TODO: reconstruct 0x2324480";
}
// XP2 pending 0x1fe2680
const GameCore::Definition::Technology * GameCore::Definition::Unit::GetPrereqTechReference() const {
    throw "TODO: reconstruct 0x1fe2680";
}
// XP2 pending 0x23244b0
void GameCore::Definition::Unit::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    throw "TODO: reconstruct 0x23244b0";
}
// XP2 pending 0x20a1110
const GameCore::Definition::UnitPromotionClass * GameCore::Definition::Unit::GetPromotionClassReference() const {
    throw "TODO: reconstruct 0x20a1110";
}
// XP2 pending 0x23244e0
void GameCore::Definition::Unit::SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference) {
    throw "TODO: reconstruct 0x23244e0";
}
// XP2 pending 0x1fe4c90
const GameCore::Definition::PseudoYield * GameCore::Definition::Unit::GetPseudoYieldReference() const {
    throw "TODO: reconstruct 0x1fe4c90";
}
// XP2 pending 0x2324510
void GameCore::Definition::Unit::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) {
    throw "TODO: reconstruct 0x2324510";
}
// XP2 pending 0x26aeb50
const GameCore::Definition::UnitReplaceReferenceCollection & GameCore::Definition::Unit::GetReplacedByCollection() const {
    throw "TODO: reconstruct 0x26aeb50";
}
// XP2 pending 0x2324800
void GameCore::Definition::Unit::SetReplacedByCollection(GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection) {
    throw "TODO: reconstruct 0x2324800";
}
// XP2 pending 0x294d1e0
const GameCore::Definition::UnitReplaceReferenceCollection & GameCore::Definition::Unit::GetReplacesCollection() const {
    throw "TODO: reconstruct 0x294d1e0";
}
// XP2 pending 0x23248c0
void GameCore::Definition::Unit::SetReplacesCollection(GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection) {
    throw "TODO: reconstruct 0x23248c0";
}
// XP2 pending 0x21c11a0
const GameCore::Definition::Resource * GameCore::Definition::Unit::GetStrategicResourceReference() const {
    throw "TODO: reconstruct 0x21c11a0";
}
// XP2 pending 0x23248f0
void GameCore::Definition::Unit::SetStrategicResourceReference(const GameCore::Definition::Resource * strategicResourceReference) {
    throw "TODO: reconstruct 0x23248f0";
}
// XP2 pending 0x21c1190
const GameCore::Definition::Trait * GameCore::Definition::Unit::GetTraitReference() const {
    throw "TODO: reconstruct 0x21c1190";
}
// XP2 pending 0x2324920
void GameCore::Definition::Unit::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    throw "TODO: reconstruct 0x2324920";
}
// XP2 pending 0x285fa20
const GameCore::Definition::UnitUpgradeReferenceCollection & GameCore::Definition::Unit::GetUpgradeUnitCollection() const {
    throw "TODO: reconstruct 0x285fa20";
}
// XP2 pending 0x2324950
void GameCore::Definition::Unit::SetUpgradeUnitCollection(GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection) {
    throw "TODO: reconstruct 0x2324950";
}
// XP2 pending 0x2324980
void GameCore::Definition::Unit::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    throw "TODO: reconstruct 0x2324980";
}
// XP2 pending 0x231eca0
void GameCore::Definition::Unit::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231eca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::ConvertBarbarians
// XP2 pending 0x2d9b910
c6::apostle_operations::ConvertBarbarians::~ConvertBarbarians() {
    throw "TODO: reconstruct 0x2d9b910";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::EvangelizeBelief
// XP2 pending 0x2d9d0a0
c6::apostle_operations::EvangelizeBelief::~EvangelizeBelief() {
    throw "TODO: reconstruct 0x2d9d0a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::LaunchInquisition
// XP2 pending 0x2da0400
c6::apostle_operations::LaunchInquisition::~LaunchInquisition() {
    throw "TODO: reconstruct 0x2da0400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustInquisitionStartCharges
// XP2 pending 0x2435ed0
c6::apostle_operations::AdjustInquisitionStartCharges::~AdjustInquisitionStartCharges() {
    throw "TODO: reconstruct 0x2435ed0";
}
// XP2 pending 0x2583fd0
c6::apostle_operations::AdjustInquisitionStartCharges::AdjustInquisitionStartCharges() {
    throw "TODO: reconstruct 0x2583fd0";
}
// XP2 pending 0x23a5500
const char * c6::apostle_operations::AdjustInquisitionStartCharges::GetTypeName() {
    throw "TODO: reconstruct 0x23a5500";
}
// XP2 pending 0x23a5510
void c6::apostle_operations::AdjustInquisitionStartCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a5510";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitConvertsBarbarians
// XP2 pending 0x2432d40
c6::apostle_operations::AdjustUnitConvertsBarbarians::~AdjustUnitConvertsBarbarians() {
    throw "TODO: reconstruct 0x2432d40";
}
// XP2 pending 0x2432d70
c6::apostle_operations::AdjustUnitConvertsBarbarians::~AdjustUnitConvertsBarbarians() {
    throw "TODO: reconstruct 0x2432d70";
}
// XP2 pending 0x24b4710
c6::apostle_operations::AdjustUnitConvertsBarbarians::AdjustUnitConvertsBarbarians() {
    throw "TODO: reconstruct 0x24b4710";
}
// XP2 pending 0x23568b0
const char * c6::apostle_operations::AdjustUnitConvertsBarbarians::GetTypeName() {
    throw "TODO: reconstruct 0x23568b0";
}
// XP2 pending 0x23568c0
void c6::apostle_operations::AdjustUnitConvertsBarbarians::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23568c0";
}
#endif // XP2 scaffold
