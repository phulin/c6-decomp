#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/ProductionRules.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/Commands/HeroBaseHandler.hpp"

#include "HeroCommandState.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Processor.hpp"

namespace GameCore::Unit::Commands {

// Linux XP2 RVA 0x2d84150
HeroBaseHandler::HeroBaseHandler(HeroCommands& state, std::uint32_t type)
    : GameCore::Unit::Commands::BaseHandler(type), state(state), m_bRequiresFullMovement(false), m_bRequiresAnyMovement(true),
      m_bEndsTurn(true), m_bOneUsePerTurn(false), m_iChargesRequired(1), m_iMovesCost(0),
      m_iGrievances(0), m_eProgressionModel(-1) {}

// Linux XP2 RVA 0x2d84180
void HeroBaseHandler::Initialize() {
    if (const auto it = state.properties.find(hash); it != state.properties.end()) {
        m_eProgressionModel = it->second.model;
        m_iGrievances = it->second.grievances;
    }
}

// Linux XP2 RVA 0x2d841f0
bool HeroBaseHandler::CanStart(const Actor& actor, const Command&, bool preview, Values* results) {
    const auto& unit = actor.unit;
    const auto& moving = actor.operations.unit;
    if (!state.manager.CanStartCommand(hash, &unit, moving.activity)) return false;
    bool allowed = true;
    if (m_iChargesRequired > 0 && unit.GetActionCharges() < m_iChargesRequired)
        allowed = failure(results, "LOC_UNITCOMMAND_HERO_FAILURE_NOT_ENOUGH_CHARGES");
    if (m_bRequiresFullMovement && moving.HasMoved())
        allowed = failure(results, "LOC_UNITCOMMAND_HERO_FAILURE_REQUIRES_FULL_MOVEMENT");
    else if (m_bRequiresAnyMovement && !moving.CanMove())
        allowed = failure(results, "LOC_UNITCOMMAND_HERO_FAILURE_NO_MOVES");
    if (m_bOneUsePerTurn) {
        const auto* last = unit.GetDynamicProperties().FindVariant(hash);
        if (last && last->AsInt() >= units().game.GetCurrentGameTurn())
            allowed = failure(results, "LOC_UNITCOMMAND_FAILURE_ONCE_PER_TURN");
    }
    return allowed || preview;
}

// Linux XP2 RVA 0x2d84430
void HeroBaseHandler::Start(Actor& actor, const Command& command) {
    auto& unit = actor.unit;
    if (m_iChargesRequired > 0)
        Simulation::ReligiousActions::ChangeActionCharges(unit, -m_iChargesRequired, actor.operations.effects);
    if (m_bEndsTurn) movement(unit).FinishUnitMoves(unit.id, units().reports);
    else if (m_iMovesCost > 0)
        movement(unit).ChangeUnitMovesRemaining(unit.id, -m_iMovesCost * 256, units().reports);
    if (m_bOneUsePerTurn) unit.EditDynamicProperties()[hash].Set(units().game.GetCurrentGameTurn());
    GameCore::Unit::Commands::BaseHandler::Start(actor, command);
}

// Linux XP2 RVA 0x2d844e0
int HeroBaseHandler::GetCurrentScaledValue(int player, int value, bool speed) const {
    if (player == -1 || !value || m_eProgressionModel == -1) return value;
    auto& grants = units();
    if (const auto it = state.properties.find(hash); it != state.properties.end()) {
        Simulation::ProductionCosts costs;
        int percent = 0;
        if (m_eProgressionModel == 1) {
            const auto& owner = grants.players.at(player);
            percent = std::max(owner.techs.GetPercentCompleteAllTechs(grants.techs),
                               owner.culture.GetPercentCompleteAllCivics(grants.civics));
        } else if (m_eProgressionModel == 7) {
            const int era = grants.game.players.at(player).GetEra();
            if (era != -1) costs.era_chronology = grants.game.config.eras.at(era).chronology;
        } else return value;
        value = costs.ComputeCostEscalation(m_eProgressionModel, value, it->second.parameter, percent);
    }
    if (speed) value = grants.AdjustForGameSpeed(value);
    if (value < 6) return value;
    using Q8 = FixedPointT<8>;
    return Q8::Round(Q8::FromFloat(static_cast<float>(value) / 5.f)) * 5;
}

// Linux XP2 RVA 0x2d84630
HeroBaseHandler::~HeroBaseHandler() = default;

Simulation::Initialization::StartingGrants& HeroBaseHandler::units() const {
    return state.manager.world->cities.grants;
}

HeroUnit* HeroBaseHandler::find(GameCore::Player::ComponentID id) const {
    auto& players = units().players;
    const auto player = players.find(int(id.GetOwner()));
    if (player == players.end()) return nullptr;
    auto& roster = player->second.units;
    const auto it = roster.find(id.GetID());
    return it == roster.end() ? nullptr : &it->second;
}

Simulation::Movement::Player& HeroBaseHandler::movement(const HeroUnit& unit) const {
    return units().players.at(unit.owner).movement;
}

GameCore::City::Instance* HeroBaseHandler::city(const HeroPlot& plot) const {
    const auto& info = state.manager.world->cities.plots.at(plot.index);
    return info.purchased ? state.manager.world->Find(*info.purchased) : nullptr;
}

bool HeroBaseHandler::visible(const Actor& actor, const HeroPlot& plot) const {
    if (const auto* sight = units().game.visibility)
        return sight->GetVisibility(actor.unit.owner).IsVisible(plot.location);
    const auto& query = actor.operations.context.visible_to_owner;
    return query && query(plot);
}

bool HeroBaseHandler::failure(Values* out, std::string_view reason) {
    if (out) out->strings[0x87150719].push_back(reason);
    return false;
}

Simulation::PlotCoord HeroBaseHandler::target(const Command& command) {
    const auto* location = dynamic_cast<const GameCore::Unit::Commands::Upgrade::Location*>(command.parameters.get());
    return location ? location->target : Simulation::PlotCoord{-9999, -9999};
}

void HeroBaseHandler::restore(HeroUnit& unit) const {
    state.turns.at(unit.owner)->RestoreAttacksRemaining(unit.id);
    auto& player = movement(unit);
    if (auto group = player.units.at(unit.id).formation)
        player.RestoreFormationMovement(*group, units().reports);
}

void HeroBaseHandler::report(const Actor& actor, std::uint32_t hash, const HeroUnit& unit, Simulation::PlotCoord at) {
    actor.operations.effects.Send(unit.owner, unit.id,
        {Simulation::SkipTurn::EventType(hash), 0, at.x, at.y, unit.GetLocation()});
}

void HeroBaseHandler::finish(Actor& actor, const Command& command, std::uint32_t event) {
    report(actor, event, actor.unit, actor.unit.GetLocation());
    HeroBaseHandler::Start(actor, command);
}

void HeroBaseHandler::grant(const Actor& actor, int yield, int amount) const {
    const auto& types = state.manager.world->cities.yield_rules->defs.types;
    units().GrantYield(actor.unit.owner, yield, static_cast<int>(std::uint32_t(amount) << 8), types);
    actor.operations.Send({Simulation::SkipTurn::EventType(0x45b517d6), 0, amount, yield, actor.unit.GetLocation()});
}

const HeroPlot* HeroBaseHandler::current(const Actor& actor) const {
    const auto* map = units().game.map;
    return map && actor.unit.GetLocation().IsValid() ? actor.unit.GetPlot(*map) : nullptr;
}

} // namespace GameCore::Unit::Commands

#include "GameCore/Unit/Commands/HeroKillWeakerUnit.hpp"
#include "GameCore/Unit/Commands/HeroTransformUnit.hpp"
#include "GameCore/Unit/Commands/HeroGrantRandomTechBoost.hpp"
#include "GameCore/Unit/Commands/HeroGrantEnvoy.hpp"
#include "GameCore/Unit/Commands/HeroForceLevyMilitary.hpp"
#include "GameCore/Unit/Commands/HeroCompleteDistrict.hpp"
#include "GameCore/Unit/Commands/HeroDestroyDevelopment.hpp"
#include "GameCore/Unit/Commands/HeroRestoreUnitMoves.hpp"
#include "GameCore/Unit/Commands/HeroNavalGoldRaid.hpp"
#include "GameCore/Unit/Commands/HeroResourceInspire.hpp"
#include "GameCore/Unit/Commands/HeroAreaDamageHeal.hpp"
#include "GameCore/Unit/Commands/HeroCreateRandomResource.hpp"

namespace Simulation::UnitCommands {
bool RegisterHeroCommand(GameCore::XP2::Unit::Commands::Manager& registry, HeroCommands& state, Hash hash) {
    switch (hash) {
    case 0x19d6e65c: GameCore::Unit::Commands::HeroKillWeakerUnit::Register(registry, state); return true;
    case 0xa46efbb1: GameCore::Unit::Commands::HeroTransformUnit::Register(registry, state); return true;
    case 0xa3acd12f: GameCore::Unit::Commands::HeroGrantRandomTechBoost::Register(registry, state); return true;
    case 0xbd267d77: GameCore::Unit::Commands::HeroGrantEnvoy::Register(registry, state); return true;
    case 0xe6a84cbe: GameCore::Unit::Commands::HeroForceLevyMilitary::Register(registry, state); return true;
    case 0xcc3352ac: GameCore::Unit::Commands::HeroCompleteDistrict::Register(registry, state); return true;
    case 0x55fbb654: GameCore::Unit::Commands::HeroDestroyDevelopment::Register(registry, state); return true;
    case 0x5fb835b2: GameCore::Unit::Commands::HeroRestoreUnitMoves::Register(registry, state); return true;
    case 0x9b988476: GameCore::Unit::Commands::HeroNavalGoldRaid::Register(registry, state); return true;
    case 0x5ea3895f: GameCore::Unit::Commands::HeroResourceInspire::Register(registry, state); return true;
    case 0x2b5d4664: GameCore::Unit::Commands::HeroAreaDamageHeal::Register(registry, state); return true;
    case 0xdfda903b: GameCore::Unit::Commands::HeroCreateRandomResource::Register(registry, state); return true;
    default: return false;
    }
}
} // namespace Simulation::UnitCommands
