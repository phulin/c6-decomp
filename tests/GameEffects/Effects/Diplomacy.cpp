#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/City/Instance.hpp"
#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "Simulation/PlotYield/DistrictState.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"
#include "Simulation/Score/Player.hpp"
#include "Simulation/Stats/Units.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameEffects/Effects/AdjustDiplomaticActionPreference.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "ConstructionFixture.hpp"
#include "DefinitionContext.hpp"
#include "GameComponentFixture.hpp"
#include "MapComponentFixture.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Effects/Diplomacy.hpp"
#include "GameEffects/Effects/DiplomacyCulturalId.hpp"
#include "GameEffects/Effects/DiplomacyConvertCity.hpp"
#include "GameEffects/Effects/DiplomacyTension.hpp"
#include "GameEffects/Effects/DiplomacyAgendaAmbiorixArmy.hpp"
#include "GameEffects/Effects/DiplomacyAgendaAngevinEmpire.hpp"
#include "GameEffects/Effects/DiplomacyAgendaArchipelagicState.hpp"
#include "GameEffects/Effects/DiplomacyAgendaAyyubidDynasty.hpp"
#include "GameEffects/Effects/DiplomacyAgendaBlackQueen.hpp"
#include "GameEffects/Effects/DiplomacyAgendaBullMoose.hpp"
#include "GameEffects/Effects/DiplomacyAgendaBushido.hpp"
#include "GameEffects/Effects/DiplomacyAgendaCanadianExpeditionary.hpp"
#include "GameEffects/Effects/DiplomacyAgendaEndToSuffering.hpp"
#include "GameEffects/Effects/DiplomacyAgendaEnvironment.hpp"
#include "GameEffects/Effects/DiplomacyAgendaEthiopianHighlands.hpp"
#include "GameEffects/Effects/DiplomacyAgendaExploitative.hpp"
#include "GameEffects/Effects/DiplomacyAgendaFlatEarther.hpp"
#include "GameEffects/Effects/DiplomacyAgendaHammurabiDistricts.hpp"
#include "GameEffects/Effects/DiplomacyAgendaHornChestLoins.hpp"
#include "GameEffects/Effects/DiplomacyAgendaHorseLord.hpp"
#include "GameEffects/Effects/DiplomacyAgendaKaitiakitanga.hpp"
#include "GameEffects/Effects/DiplomacyAgendaKublaiPax.hpp"
#include "GameEffects/Effects/DiplomacyAgendaLastVikingKing.hpp"
#include "GameEffects/Effects/DiplomacyAgendaLawgiver.hpp"
#include "GameEffects/Effects/DiplomacyAgendaLordMines.hpp"
#include "GameEffects/Effects/DiplomacyAgendaMagnificences.hpp"
#include "GameEffects/Effects/DiplomacyAgendaOpportunist.hpp"
#include "GameEffects/Effects/DiplomacyAgendaOptimusPrinceps.hpp"
#include "GameEffects/Effects/DiplomacyAgendaParanoid.hpp"
#include "GameEffects/Effects/DiplomacyAgendaPatronArts.hpp"
#include "GameEffects/Effects/DiplomacyAgendaPerpetuallyOnGuard.hpp"
#include "GameEffects/Effects/DiplomacyAgendaQueenNile.hpp"
#include "GameEffects/Effects/DiplomacyAgendaRavenBanner.hpp"
#include "GameEffects/Effects/DiplomacyAgendaShortLifeGlory.hpp"
#include "GameEffects/Effects/DiplomacyAgendaSimonBolivar.hpp"
#include "GameEffects/Effects/DiplomacyAgendaTrieuDefender.hpp"
#include "GameEffects/Effects/DiplomacyAgendaTurtler.hpp"
#include "GameEffects/Effects/DiplomacyAgendaWithShieldOrOnIt.hpp"
#include "GameEffects/Effects/DiplomacyAgendaZealot.hpp"

#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"

#include "Database/Sqlite.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Game/Instance.hpp"
#include "Localization/String.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_close(sqlite3*);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
}

namespace {
using namespace Simulation::Diplomacy;
using Simulation::Modifiers::Object;
constexpr auto other_player = GameCore::PlayerTypes(1);
static_assert(std::is_abstract_v<GameEffects::Effects::DiplomacyBaseEffect>);
static_assert(std::is_base_of_v<GameEffects::IModifierEffect, GameEffects::Effects::DiplomacyBaseEffect>);
static_assert(!std::is_abstract_v<GameEffects::Effects::DiplomacySimpleEffect>);

void Check(bool result, const char* name) {
    if (!result) throw std::runtime_error(name);
}

struct Game {
    Simulation::Test::ConstructionFixture world;
    GameCore::Random& gameplay = world.gameplay;
    GameCore::Diplomacy::Manager sessions;
    GameCore::Player::Diplomacy p[4];
    GameCore::Game::DiplomaticRelations relations{4};
    Simulation::Contact::Manager contacts{world.game, relations, sessions, 4};
    Simulation::Deals::Context deals;
    WarContext war{deals};
    ProposalEffects proposals{war};
    DiplomacyState state{contacts, proposals};
    Simulation::Modifiers::Events::Objects objects{world.cities, world.yields, {}};
    Object owner, subject;
    Object invalid = std::make_shared<GameEffects::Objects::ModifierObject>(9);
    GameEffects::PlayerReference other = &world.game.players[1];
    DiplomacyEffectContext game{relations, 10};

    Simulation::Modifiers::EffectBindings Bindings(bool bindObjects) {
        Simulation::Modifiers::EffectBindings bindings;
        bindings.diplomacy = &game;
        if (bindObjects) {
            struct SampleCollection final : GameEffects::Collections::SimpleCollection {
                bool GetItems(Simulation::Modifiers::Objects& items) override {
                    items.push_back(GetOwner());
                    return true;
                }
                bool GetMetaDataValue(const std::string& name, GameEffects::ModifierObjectReference target,
                                      int id, GameCore::FixedPoint& value) const override {
                    if (name != "DiplomaticValue" || target != GetOwner()) return false;
                    value = GameCore::FixedPoint::FromRaw(129);
                    return true;
                }
                void PushTextArguments(GameEffects::LocalizedString& text) const override {
                    text << 17;
                }
            };
            bindings.objects = &objects;
            auto samples = std::make_shared<Simulation::Modifiers::CollectionFactory>();
            samples->type = 45;
            samples->create = [this](const Object&) {
                auto items = std::make_shared<SampleCollection>();
                items->Initialize(subject);
                return items;
            };
            bindings.modifiers.collections.push_back(samples);
            bindings.modifiers.rows.push_back({45, GameCore::Utilities::MakeHash("EFFECT_DO_NOTHING"), 0xffffffefu});
        }
        auto collection = std::make_shared<Simulation::Modifiers::CollectionFactory>();
        collection->type = 44;
        collection->create = [this](const Object&) {
            auto items = std::make_shared<GameEffects::Collections::Owner>();
            items->Initialize(subject);
            return items;
        };
        bindings.modifiers.collections.push_back(collection);
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash("EFFECT_DIPLOMACY_SIMPLE_EFFECT"), 91});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaBushido::GetTypeName()), 92});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::GetTypeName()), 110});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaCanadianExpeditionary::GetTypeName()), 111});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaHorseLord::GetTypeName()), 112});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaLastVikingKing::GetTypeName()), 113});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaOpportunist::GetTypeName()), 114});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaPerpetuallyOnGuard::GetTypeName()), 115});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaRavenBanner::GetTypeName()), 116});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaShortLifeGlory::GetTypeName()), 117});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaTrieuDefender::GetTypeName()), 118});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaTurtler::GetTypeName()), 119});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaArchipelagicState::GetTypeName()), 120});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaBullMoose::GetTypeName()), 121});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaEnvironment::GetTypeName()), 122});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaEthiopianHighlands::GetTypeName()), 123});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaFlatEarther::GetTypeName()), 124});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaHammurabiDistricts::GetTypeName()), 125});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaKaitiakitanga::GetTypeName()), 126});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaLordMines::GetTypeName()), 127});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaMagnificences::GetTypeName()), 128});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaOptimusPrinceps::GetTypeName()), 129});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaPatronArts::GetTypeName()), 130});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaQueenNile::GetTypeName()), 131});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaZealot::GetTypeName()), 149});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaSimonBolivar::GetTypeName()), 148});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaParanoid::GetTypeName()), 147});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaLawgiver::GetTypeName()), 146});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaKublaiPax::GetTypeName()), 145});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaHornChestLoins::GetTypeName()), 144});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaEndToSuffering::GetTypeName()), 143});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaBlackQueen::GetTypeName()), 142});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::GetTypeName()), 141});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaAngevinEmpire::GetTypeName()), 140});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaExploitative::GetTypeName()), 93});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash(GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::GetTypeName()), 94});
        bindings.modifiers.rows.push_back({44, GameCore::Utilities::MakeHash("EFFECT_ADJUST_DIPLOMATIC_ACTION_PREFERENCE"), 150});
        return bindings;
    }
    GameEffects::Instance effects;
    auto Definition(GameEffects::ArgumentList args) {
        auto def = std::make_shared<GameEffects::SimpleModifierDefinition>();
        def->id = "MAKE_PROMISE";
        def->type = 91;
        def->arguments = std::move(args);
        return def;
    }
    GameEffects::EffectParameters Parameters(GameEffects::ArgumentList args = {}) {
        return {effects, std::make_shared<Simulation::Modifiers::DefinitionRef>(Definition(std::move(args))), owner};
    }
    GameCore::Player::DiplomacyBlackboard& board = p[0].EditBlackboard();

    explicit Game(bool bindObjects = false) : effects(objects.pool, Bindings(bindObjects)) {
        world.game.player_lifecycle.diplomacy = &state;
        for (Int i = 0; i < 4; ++i) {
            world.game.players[i].id = i;
            world.game.players[i].game = &world.game;
            world.game.player_to_index[i] = world.game.player_to_id[i] = i;
            world.processor.players[i].valid = world.processor.players[i].alive = true;
            p[i].alive_majors = {0, 1, 2, 3};
            sessions.players[i].ai = !i;
            p[i].player = i;
            p[i].manager = &sessions;
            relations.players[i] = &p[i];
            p[i].EditBlackboard().Initialize(p[i], gameplay, false, true);
        }
        owner = objects.MakeObject(&world.game.players[0]);
        subject = objects.MakeObject(other);
        relations.SetHasMet(0, 1, 1);
    }
    Id Stamp(Id modifier) const {
        return p[0].GetBlackboard().GetUnsigned(modifier, 0x069a7776, 1);
    }
};

template<class Product>
void AgendaLifetime() {
    using namespace GameEffects::Effects;
    auto product = std::make_shared<Product>();
    std::weak_ptr<Product> observation = product;
    DiplomacyBaseEffect* effect = product.get();
    std::shared_ptr<GameEffects::IModifierEffect> retained = product;
    Check(!effect->owner && !effect->game_effects && !effect->override_value &&
          effect->update_while_dead && effect->reason_visibility == 1 &&
          product->GetMessageThrottleTurns() == 20 && !product->hidden_agenda &&
          product->diplomacy_key.empty() && product->statement_key.empty() && product->description.empty(),
          Product::GetTypeName());
    product->diplomacy_key.assign(90, 'd');
    product->statement_key.assign(80, 's');
    product->description.assign(70, 'a');
    product->SetMaxValue(-7);
    product.reset();
    Check(!observation.expired() && !retained->SupportsRemove() &&
          observation.lock()->description == std::string(70, 'a') && effect->GetMaxValue() == -7,
          Product::GetTypeName());
    retained.reset();
    Check(observation.expired(), Product::GetTypeName());
}

struct AgendaPlayer {
    GameCore::Player::Influence influence;
    GameCore::Player::Resources resources{Simulation::Economic{100}, {}};
    GameCore::Player::Congress congress;
    GameCore::Player::Stats stats;
    Simulation::PlayerUpkeep upkeep;

    AgendaPlayer(Simulation::Test::ConstructionFixture& world, int id)
        : stats{world.grants.State(id).treasury, congress},
          upkeep{world.techs, world.grants.State(id).techs, world.grants.State(id).treasury,
                 world.culture, world.grants.State(id).culture, influence, resources} {
        upkeep.stats = &stats;
        upkeep.faith.emplace(world.grants.State(id).religion, world.religions,
                             Simulation::Religion::FaithInputs{world.faith}, world);
        world.game.players[id].upkeep = &upkeep;
        world.config.slots[id].level = Simulation::Initialization::major;
    }
};

void MilitaryAgendas(Game& f, AgendaPlayer& owner, AgendaPlayer& subject,
                     Simulation::CityTransfer::World& transfers, GameCore::City::Instance& city) {
    using namespace GameEffects::Effects;
    auto& w = f.world;
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    Simulation::Test::DefinitionContext catalog(w.game);
    catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>();
    auto& classes = const_cast<GameCore::Definition::UnitPromotionClassCollection&>(
        GameCore::Definitions::GetUnitPromotionClassDefinitions());
    for (const char* name : {"PROMOTION_CLASS_HEAVY_CAVALRY", "PROMOTION_CLASS_LIGHT_CAVALRY"}) {
        auto row = std::make_unique<GameCore::Definition::UnitPromotionClass>();
        row->SetPromotionClassType(name);
        row->SetCollectionIndex(classes.GetCount());
        classes.push_back(std::move(row));
    }
    Simulation::CityTransfer::Player source{transfers, 0}, target{transfers, 1};
    Simulation::CityTransfer::Roster first{source}, second{target};
    first.manager.upkeep = &owner.upkeep;
    second.manager.upkeep = &subject.upkeep;
    const auto score = [&](DiplomacyBaseEffect& effect, int id, int expected) {
        effect.BeforeUpdate(id);
        Check(effect.Apply(f.subject, id) && effect.GetCurrentValue(other_player) == expected,
              effect.GetEffectNameTextKey(other_player));
    };
    const auto label = [](DiplomacyBaseEffect& effect, std::string_view suffix) {
        Check(std::string_view(effect.GetEffectNameTextKey(other_player)).ends_with(suffix), "agenda score key");
    };
    const auto keep = [&](DiplomacyBaseEffect& effect, int id) {
        Check(effect.Remove(f.subject, id) && f.board.trackers[1][id].IsActive(), "retain agenda score");
    };
    DiplomacyAgendaTurtler turtle;
    Check(turtle.Initialize(f.Parameters()), "Turtler");
    city.identity.original_owner = 2;
    score(turtle, 61, 4);
    city.original_capital = true;
    score(turtle, 61, -6);
    keep(turtle, 61);

    DiplomacyAgendaPerpetuallyOnGuard guard;
    Check(guard.Initialize(f.Parameters({{"PenaltyPerOccupiedCity", "-2.5"}})), "On Guard");
    city.identity.occupied = true;
    city.identity.owner_before_occupation = 2;
    score(guard, 62, -2);
    keep(guard, 62);
    f.p[2].denounced_turn[0] = 2;
    score(guard, 62, 0);
    f.p[2].denounced_turn[0] = -1;
    f.p[0].denounced_turn[2] = 4;
    score(guard, 62, 0);
    f.p[0].denounced_turn[2] = -1;
    const auto war = [&](int a, int b, bool active) {
        f.relations.war_types[f.relations.index(a, b)] = active ? 1 : -1;
    };
    war(0, 2, true);
    score(guard, 62, 0);
    war(0, 2, false);

    DiplomacyAgendaOpportunist opportunist;
    Check(opportunist.Initialize(f.Parameters()), "Opportunist");
    score(opportunist, 63, -6);
    label(opportunist, "_NOT_AT_WAR");
    f.p[1].surprise_wars = 2;
    constexpr int initiated = 2, received = 3, surprise = 4;
    f.p[1].source_turn[surprise] = 3;
    score(opportunist, 63, 15);
    label(opportunist, "_USED_SURPRISE_WAR");
    f.game.turn = 60;
    score(opportunist, 63, 2);
    keep(opportunist, 63);

    DiplomacyAgendaShortLifeGlory glory;
    Check(glory.Initialize(f.Parameters({{"EachWarDeclaredBonus", "9"}})), "Short Life");
    f.p[1].source_turn[received] = 21;
    f.p[1].source_turn[initiated] = 10;
    score(glory, 64, -4);
    label(glory, "_NOT_AT_WAR");
    war(1, 0, true);
    f.p[1].wars_declared = 2;
    score(glory, 64, 7);
    label(glory, "_GLORY_AT_WAR");
    f.p[1].wars_declared = 8;
    score(glory, 64, 10);
    keep(glory, 64);
    war(1, 0, false);

    DiplomacyAgendaTrieuDefender trieu;
    Check(trieu.Initialize(f.Parameters()), "Trieu");
    score(trieu, 65, 1);
    label(trieu, "_POSITIVE");
    Check(trieu.GetMaxValue() == 8 && trieu.increment_turns == 10 && trieu.increment_value == 1, "peace growth");
    war(0, 1, true);
    score(trieu, 65, 1);
    for (int i = 0; i < 5; ++i) f.board.Update();
    Check(trieu.GetCurrentValue(other_player) == 0, "first war interval reaches neutral");
    for (int i = 0; i < 5; ++i) f.board.Update();
    Check(trieu.GetCurrentValue(other_player) == -1, "second war interval turns negative");
    label(trieu, "_NEGATIVE");
    Check(trieu.GetMaxValue() == -12 && trieu.increment_turns == 5 && trieu.increment_value == -1 &&
          trieu.Remove(f.other, 65) && !f.board.trackers[1][65].IsActive(), "war growth and deactivation");
    war(0, 1, false);

    DiplomacyAgendaCanadianExpeditionary canada;
    DiplomacyAgendaRavenBanner raven;
    Check(canada.Initialize(f.Parameters()) && raven.Initialize(f.Parameters()), "ranking arguments");
    owner.stats.history.emergencies = 2;
    owner.stats.history.levy_gold = 200;
    score(canada, 66, -8);
    score(raven, 67, -8);
    subject.stats.history.emergencies = 1;
    subject.stats.history.levy_gold = 100;
    score(canada, 66, 8);
    score(raven, 67, -8);
    subject.stats.history.levy_gold = 200;
    score(raven, 67, 8);
    w.game.lists.majors = {1};
    score(canada, 66, 0);
    score(raven, 67, 0);
    w.game.lists.majors = {1, 0};

    DiplomacyAgendaLastVikingKing viking;
    subject.congress.id = 1;
    w.plot.owner = 1;
    Check(viking.Initialize(f.Parameters({{"TopMilitaryPercentage", "50"}})), "naval arguments");
    score(viking, 68, 0);
    auto& ocean = w.cities.plots.at(w.neighbor(0)->index);
    ocean.water = true;
    ocean.landmass = 2;
    w.cities.landmass_sizes[2] = 10;
    Check(!viking.Apply(f.other, 68), "coastal subject requires owner navy");
    owner.stats.history.strength[0] = 100;
    score(viking, 68, -13);
    subject.stats.history.strength[0] = 120;
    score(viking, 68, 8);
    subject.stats.history.strength[0] = 121;
    score(viking, 68, 13);

    Simulation::Combat::MeleeUnit heavy{}, light{}, reserve{};
    heavy.combat = light.combat = reserve.combat = 10;
    Simulation::Stats::UnitDefinition defs[]{{2, 0}, {2, 1}};
    Simulation::Stats::Unit units[]{{heavy, 0, 2}, {light, 1, 2}, {reserve, 1, 2}};
    owner.stats.definitions = subject.stats.definitions = defs;
    DiplomacyAgendaHorseLord horse;
    Check(horse.Initialize(f.Parameters()) && !horse.Apply(f.other, 69), "missing first class");
    // Expansion1_Agendas_Major.xml reverses the built-in signs.
    GameEffects::ArgumentList cavalry{{"PromotionClass1", "PROMOTION_CLASS_HEAVY_CAVALRY"},
        {"PromotionClass2", "PROMOTION_CLASS_LIGHT_CAVALRY"}, {"TopRankingDiploMod", "-6"},
        {"BottomRankingDiploMod", "7"}, {"TopPercentage", "70"}, {"BottomPercentage", "30"}};
    Check(horse.Initialize(f.Parameters(cavalry)) && !horse.Apply(f.other, 69), "no owner cavalry");
    owner.stats.units = std::span(units).first(1);
    score(horse, 69, 7);
    subject.stats.units = std::span(units).subspan(1);
    score(horse, 69, -6);
    keep(horse, 69);
    DiplomacyAgendaAmbiorixArmy army;
    Check(army.Initialize(f.Parameters({{"MinUnitsNeeded", "2"}, {"DeltaUnits", "0"}})), "army arguments");
    score(army, 70, 4);
    label(army, "_ARMY_POSITIVE");
    reserve.delayed_death = true;
    score(army, 70, 0);
    label(army, "_ARMY");
    reserve.delayed_death = false;
    std::swap(owner.stats.units, subject.stats.units);
    score(army, 70, -4);
    keep(army, 70);
    label(army, "_ARMY_NEGATIVE");
    w.config.slots[1].level = Simulation::Initialization::barbarian;
    score(army, 70, -4);
    score(horse, 69, 0);
    score(turtle, 61, 0);
    score(opportunist, 63, 0);
    w.config.slots[1].level = Simulation::Initialization::major;

    auto& system = f.effects.GetModifierSystem();
    const int scores[]{0, 8, -6, 5, 2, -2, 8, -4, 1, -6};
    for (int i = 0; i < 10; ++i) {
        auto def = f.Definition(i == 2 ? cavalry : GameEffects::ArgumentList{});
        def->type = 110 + i;
        const auto id = system.GetNextModifierId();
        const auto attached = system.AttachModifier(f.owner, def, true);
        if (!attached.modifier || f.board.GetDiplomaticModifierFrom(1, -1, id) != scores[i] * 256)
            throw std::runtime_error("military agenda registration " + std::to_string(def->type));
        attached.modifier->Deactivate();
        Check(system.ClearModifier(id), "release military agenda");
    }
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void AgendaValues() {
    using namespace GameEffects::Effects;
    Game f;
    auto& w = f.world;
    struct Health : Simulation::Combat::HealthEffects {
        using Unit = Simulation::Combat::MeleeUnit;
        void DamageChanged(const Unit&, int, int, int) override {}
        void Kill(Unit&, bool, int) override {}
        bool HealOperationAtFront(const Unit&) override { return false; }
        void ClearOperations(Unit&) override {}
        void UnitHealed(const Unit&, int, int) override {}
    } health;
    Simulation::ImprovementEntry::Rules entry{w.builder, f.relations, health};
    w.game.grants = &w.grants;
    w.grants.entry = &entry;
    w.defs.yields = {{Simulation::PlotYield::food}, {Simulation::PlotYield::production},
                     {Simulation::PlotYield::gold}, {Simulation::PlotYield::science},
                     {Simulation::PlotYield::culture}, {Simulation::PlotYield::faith}};
    AgendaPlayer owner(w, 0), subject(w, 1);
    w.game.lists.majors = {1, 0};
    DiplomacyAgendaBushido bushido;
    DiplomacyBaseEffect& base = bushido;
    bushido.BeforeUpdate(51);
    owner.upkeep.culture_turn.yield.tokens_q8 = 256;
    subject.upkeep.faith->inputs.tokens = 255;
    subject.upkeep.culture_turn.yield.tokens_q8 = 255;
    Check(bushido.Initialize(f.Parameters()) && base.Apply(f.subject, 51) &&
          bushido.GetCurrentValue(other_player) == 8 && f.board.trackers[1][51].IsActive(),
          "Bushido ties and minimum strength");
    Check(bushido.Remove(f.other, 51) && f.board.trackers[1][51].IsActive(),
          "Bushido retains the modifier");
    owner.upkeep.culture_turn.yield.tokens_q8 = 512;
    Check(bushido.Apply(f.other, 51) && bushido.GetCurrentValue(other_player) == -6,
          "Bushido converts yields separately");
    owner.stats.history.military = 1;
    Check(bushido.Apply(f.other, 51) && !bushido.GetCurrentValue(other_player),
          "Bushido military cutoff");
    w.config.slots[1].level = Simulation::Initialization::barbarian;
    owner.stats.history.military = 0;
    Check(bushido.Apply(f.other, 51) && !bushido.GetCurrentValue(other_player),
          "Bushido excludes non-major subjects");

    Simulation::CityTransfer::World transfers{w.cities};
    w.cities.transfers = &transfers;
    auto& city = w.cities.players[1].cities.try_emplace(12, Simulation::WorkerCityID{1, 12},
        w.grants.State(1).religion).first->second;
    w.cities.plots.at(w.p->index).purchased = city.key;
    w.plot.improvement = 0;
    DiplomacyAgendaExploitative exploitation;
    exploitation.BeforeUpdate(52);
    auto& observations = owner.stats.history.observations;
    observations.removed[1] = 11;
    Check(exploitation.Initialize(f.Parameters()) && exploitation.Apply(f.other, 52) &&
          exploitation.GetCurrentValue(other_player) == 10 && f.board.trackers[1][52].IsActive(),
          "improved plot plus removals exactly at upper threshold before clamping");
    observations.parks[1] = 1;
    Check(exploitation.Apply(f.other, 52) && !exploitation.GetCurrentValue(other_player),
          "park lowers score into neutral band");
    w.plot.improvement = -1;
    observations.parks[1] = 26;
    Check(exploitation.Apply(f.other, 52) && exploitation.GetCurrentValue(other_player) == -10 &&
          exploitation.Remove(f.other, 52) && !f.board.trackers[1][52].IsActive() &&
          !exploitation.GetCurrentValue(other_player), "negative threshold and explicit removal");
    auto& system = f.effects.GetModifierSystem();
    system.SetNextModifierId(100);
    w.config.slots[1].level = Simulation::Initialization::major;
    for (int type : {92, 93, 94}) {
        auto definition = f.Definition({{"ReductionTurns", "2"}, {"HighThreshold", "0"}, {"LowThreshold", "0"}});
        definition->type = type;
        const auto id = system.GetNextModifierId();
        const auto attached = system.AttachModifier(f.owner, definition, true);
        const int expected = type == 92 ? -6 : type == 93 ? -10 : -4;
        Check(attached.modifier && f.board.GetDiplomaticModifierFrom(1, -1, id) == expected * 256 &&
              f.board.trackers[1][id].IsActive() == (type != 94), "registered agenda dispatch");
        attached.modifier->Deactivate();
        Check(f.board.trackers[1][id].IsActive() == (type == 92), "registered agenda removal");
        Check(system.ClearModifier(id), "release agenda modifier");
    }
    MilitaryAgendas(f, owner, subject, transfers, city);
    Check(!f.gameplay.calls, "agenda values consume no gameplay RNG");
}

void PoliticalAgendas(Game& f, AgendaPlayer& owner, AgendaPlayer& subject, GameCore::City::Instance& city,
                      const auto& score, const auto& registered) {
    using namespace GameEffects::Effects;
    namespace def = GameCore::Definition;
    namespace rows = GameCore::Definitions;
    auto& w = f.world;
    auto& home = w.city;
    auto& second = w.cities.players[0].cities.try_emplace(44, Simulation::WorkerCityID{0, 44},
        w.grants.State(0).religion).first->second;
    second.identity.location = {4, 5};
    home.city.population = second.city.population = 5;
    city.city.population = 3;
    Simulation::Score::Player ours, theirs;
    Simulation::Score::CityView homes[]{{home.city, home.buildings}, {second.city, second.buildings}};
    Simulation::Score::CityView away[]{{city.city, city.buildings}};
    ours.cities = homes;
    theirs.cities = away;
    owner.stats.score = &ours;
    subject.stats.score = &theirs;
    GameCore::Game::GlobalParameters parameters;
    auto* previous = std::exchange(GameCore::Context::Globals::ms_pkParameters, &parameters);
    DiplomacyAgendaAngevinEmpire angevin;
    Check(angevin.Initialize(f.Parameters()), "Angevin");
    score(angevin, 140, -8, "_ANGEVIN_EMPIRE");
    city.city.population = 6;
    score(angevin, 140, 8, "_ANGEVIN_EMPIRE");
    registered(angevin, 140, 8);
    GameCore::Context::Globals::ms_pkParameters = previous;

    DiplomacyAgendaEndToSuffering suffering;
    Check(suffering.Initialize(f.Parameters()), "Suffering");
    score(suffering, 143, 0, "_END_TO_SUFFERING");
    auto holy = std::make_unique<def::District>();
    holy->SetDistrictType("DISTRICT_HOLY_SITE");
    auto& districts = const_cast<def::DistrictCollection&>(rows::GetDistrictDefinitions());
    const int index = districts.GetCount();
    holy->SetCollectionIndex(index);
    districts.push_back(std::move(holy));
    city.city.population = 5;
    score(suffering, 143, -8, "_END_TO_SUFFERING");
    city.city.population = 6;
    score(suffering, 143, 0, "_END_TO_SUFFERING");
    Simulation::Score::District sites[]{{index, true, true}};
    theirs.districts = sites;
    score(suffering, 143, 8, "_END_TO_SUFFERING");
    registered(suffering, 143, 8);

    DiplomacyAgendaZealot zealot;
    DiplomacyAgendaAyyubidDynasty dynasty;
    Check(zealot.Initialize(f.Parameters()) && dynasty.Initialize(f.Parameters()), "religion agendas");
    score(zealot, 149, 0, "_ZEALOT");
    auto& faiths = w.religions.religions.Edit();
    faiths.push_back(GameCore::Game::ReligionData::Founded(1, 0, false, 1));
    faiths.back().enabled_buildings.push_back(GameCore::BuildingTypes{0});
    GameCore::City::Religion* cities[]{&home.faith, &city.faith};
    w.religions.ever_alive_cities = cities;
    home.faith.SetMajorityReligion(1);
    score(zealot, 149, -6, "_ZEALOT");
    city.faith.SetMajorityReligion(1);
    score(zealot, 149, 6, "_ZEALOT");
    registered(zealot, 149, 6);
    score(dynasty, 141, 0, "_AYYUBID_DYNASTY");
    city.buildings.entries.resize(1);
    city.buildings.entries[0].location = 5;
    score(dynasty, 141, 8, "_AYYUBID_DYNASTY");
    faiths.push_back(GameCore::Game::ReligionData::Founded(2, 1, false, 1));
    score(dynasty, 141, -4, "_AYYUBID_DYNASTY");
    f.relations.war_types[f.relations.index(1, 0)] = 1;
    score(dynasty, 141, -12, "_AYYUBID_DYNASTY");
    registered(dynasty, 141, -12);

    DiplomacyAgendaLawgiver law;
    auto& moods = const_cast<def::HappinessCollection&>(rows::GetHappinessDefinitions());
    for (int i = 0; i < 7; ++i) {
        auto row = std::make_unique<def::Happiness>();
        row->SetCollectionIndex(i);
        if (i == int(Simulation::Happiness::Happy)) row->SetNonFoodYieldModifier(10.5f);
        moods.push_back(std::move(row));
    }
    for (auto* c : {&home, &second, &city}) {
        c->yields.emplace(Simulation::CityYields{c->city, c->citizens, c->queue, w.yields, c->plot_state});
        c->identity.original_owner = c->GetOwner();
        c->identity.loyalty_q8 = 100 * 256;
    }
    Check(law.Initialize(f.Parameters()), "Lawgiver");
    city.identity.loyalty_q8 = 40 * 256;
    score(law, 146, -8, "_LAWGIVER");
    city.identity.original_owner = 0;
    city.yields->happiness = Simulation::Happiness::Happy;
    score(law, 146, 8, "_LAWGIVER");
    registered(law, 146, 8);

    DiplomacyAgendaParanoid paranoid;
    Check(paranoid.Initialize(f.Parameters()), "Paranoid");
    owner.stats.history.military = 100;
    subject.stats.history.gold_strength = 0;
    subject.stats.history.military = 151;
    score(paranoid, 147, -6, "_PARANOID");
    subject.stats.history.military = 150;
    score(paranoid, 147, 8, "_PARANOID");
    subject.stats.history.military = 60;
    score(paranoid, 147, -6, "_PARANOID");
    registered(paranoid, 147, -6);

    DiplomacyAgendaKublaiPax pax;
    GameEffects::ArgumentList paxArgs{{"MaxPenalty", "-7"}};
    Check(pax.Initialize(f.Parameters(paxArgs)), "Kublai");
    owner.upkeep.gold.beliefs_q8 = 8 * 256;
    subject.upkeep.gold.beliefs_q8 = 6 * 256;
    score(pax, 145, -7, "_KUBLAI_PAX_NEGATIVE");
    subject.upkeep.gold.beliefs_q8 = 5 * 256;
    score(pax, 145, -12, "_KUBLAI_PAX_NEGATIVE");
    subject.stats.history.military = 100;
    subject.upkeep.gold.beliefs_q8 = 11 * 256;
    score(pax, 145, 15, "_KUBLAI_PAX_POSITIVE");
    registered(pax, 145, 15, paxArgs, true);

    DiplomacyAgendaHornChestLoins horn;
    owner.stats.player = subject.stats.player = nullptr;
    Check(horn.Initialize(f.Parameters()) && !horn.Apply(f.other, 144), "no owner formations");
    Simulation::Combat::MeleeUnit corps{}, army{};
    corps.combat = army.combat = 10;
    corps.formation = Simulation::Combat::MilitaryFormation::corps;
    army.formation = Simulation::Combat::MilitaryFormation::army;
    Simulation::Stats::Unit units[]{{corps, 0, 2}, {army, 0, 2}};
    owner.stats.units = std::span(units).first(1);
    score(horn, 144, -7, "_HORN_CHEST_LOINS");
    subject.stats.units = std::span(units).last(1);
    score(horn, 144, 6, "_HORN_CHEST_LOINS");
    registered(horn, 144, 6);

    auto spy = std::make_unique<def::Unit>();
    spy->SetUnitType("UNIT_SPY");
    spy->SetCollectionIndex(0);
    const_cast<def::UnitCollection&>(rows::GetUnitDefinitions()).push_back(std::move(spy));
    DiplomacyAgendaBlackQueen queen;
    GameEffects::ArgumentList spyArgs{{"TopEspionagePercentage", "50"}};
    Check(queen.Initialize(f.Parameters(spyArgs)), "Black Queen");
    f.p[0].EditVisibilityLevels()[1] = GameCore::DiplomaticVisibilityTypes(2);
    score(queen, 142, -8, "_BLACK_QUEEN");
    Simulation::PlayerPromotions promotions{f.gameplay, 1, {}, {}};
    bool ready = false, notify = false;
    std::map<GameCore::Unit::Instance*, GameCore::Unit::Experience> experience;
    w.grants.experience = [&](auto& unit) -> auto& { return experience.at(&unit); };
    const auto unit = [&](int player, int id, int type) -> auto& {
        auto& u = w.grants.State(player).units.emplace(id, GameCore::Unit::Instance{player, type, unsigned(id)}).first->second;
        u.roster = &w.grants;
        return experience.emplace(&u, GameCore::Unit::Experience{u, u.health, promotions, ready, notify}).first->second;
    };
    auto& other = unit(1, 0x10001, 0);
    score(queen, 142, 8, "_BLACK_QUEEN");
    registered(queen, 142, 8, spyArgs);
    DiplomacyAgendaSimonBolivar bolivar;
    GameEffects::ArgumentList steps{{"MinPromotedUnits", "1"}, {"PercentageDifferencePerStep", "50"}};
    Check(bolivar.Initialize(f.Parameters(steps)), "Bolivar");
    auto& first = unit(0, 0x10001, 1);
    score(bolivar, 148, 0, "_SIMON_BOLIVAR");
    first.level = 2;
    score(bolivar, 148, -3, "_SIMON_BOLIVAR");
    other.level = unit(1, 0x10002, 1).level = 2;
    score(bolivar, 148, 3, "_SIMON_BOLIVAR");
    registered(bolivar, 148, 3, steps);
    w.grants.experience = {};
    w.religions.ever_alive_cities = {};
    owner.stats.score = subject.stats.score = nullptr;
    owner.stats.units = subject.stats.units = {};
}

void LandAgendas() {
    using namespace GameEffects::Effects;
    namespace def = GameCore::Definition;
    namespace rows = GameCore::Definitions;
    namespace deal = GameCore::Diplomacy::Deal;
    auto fixture = std::make_unique<Game>();
    auto& f = *fixture;
    auto& w = f.world;
    w.game.grants = &w.grants;
    w.game.lists.majors = {0, 1};
    auto* previous = GameCore::Context::Globals::ms_pkCurrentContext;
    Simulation::Test::DefinitionContext catalog(w.game);
    catalog.context.m_pkDefinitions = std::make_unique<def::Repository>();
    GameCore::Map::Instance map(w.map, w.world);
    w.game.map_instance = &map;
    w.cities.BindPlotYields(w.yields);
    AgendaPlayer owner(w, 0), subject(w, 1);
    owner.stats.player = &w.grants.State(0);
    subject.stats.player = &w.grants.State(1);
    owner.congress.id = 0;
    subject.congress.id = 1;
    Simulation::CityTransfer::World transfers{w.cities};
    w.cities.transfers = &transfers;
    auto& city = w.cities.players[1].cities.try_emplace(12, Simulation::WorkerCityID{1, 12},
        w.grants.State(1).religion).first->second;
    city.identity.location = w.p->location;
    Simulation::CityTransfer::Player source{transfers, 0}, target{transfers, 1};
    Simulation::CityTransfer::Roster first{source}, second{target};
    first.manager.upkeep = &owner.upkeep;
    second.manager.upkeep = &subject.upkeep;
    auto& system = f.effects.GetModifierSystem();
    system.SetNextModifierId(200);
    const auto score = [&](DiplomacyBaseEffect& effect, int type, int expected, std::string_view suffix) {
        effect.BeforeUpdate(type);
        Check(effect.Apply(f.subject, type), "agenda apply");
        const int actual = effect.GetCurrentValue(other_player);
        if (actual != expected || !std::string_view(effect.GetEffectNameTextKey(other_player)).ends_with(suffix))
            throw std::runtime_error("agenda " + std::to_string(type) + " score " + std::to_string(actual));
    };
    const auto registered = [&](DiplomacyBaseEffect& effect, int type, int expected,
                                GameEffects::ArgumentList args = {}, bool removes = false) {
        Check(effect.Remove(f.subject, type) && f.board.trackers[1][type].IsActive() != removes,
              "direct agenda removal");
        auto definition = f.Definition(std::move(args));
        definition->type = type;
        const auto id = system.GetNextModifierId();
        const auto attached = system.AttachModifier(f.owner, definition, true);
        if (!attached.modifier || f.board.GetDiplomaticModifierFrom(1, -1, id) != expected * 256)
            throw std::runtime_error("registered land agenda " + std::to_string(type));
        attached.modifier->Deactivate();
        Check(f.board.trackers[1][id].IsActive() != removes && system.ClearModifier(id), "release land agenda");
    };

    DiplomacyAgendaArchipelagicState islands;
    Check(islands.Initialize(f.Parameters()), "islands");
    auto* mass = map.EditLandmasses().Add();
    mass->Initialize(mass->GetID(), false);
    w.cities.plots.at(w.p->index).landmass = mass->GetID();
    w.cities.plots.at(w.map.GetPlotIndex(w.city.identity.location)).landmass = mass->GetID();
    mass->ChangePlotCount(38);
    score(islands, 120, 8, "_ARCHIPELAGIC_STATE");
    mass->ChangePlotCount(-31);
    score(islands, 120, -8, "_ARCHIPELAGIC_STATE");
    registered(islands, 120, -8);

    DiplomacyAgendaBullMoose moose;
    Check(moose.Initialize(f.Parameters()), "moose");
    w.plot.owner = 1;
    w.plot.SetAppeal(1);
    score(moose, 121, -8, "_NEGATIVE_APPEAL");
    w.plot.SetAppeal(4);
    score(moose, 121, 0, "_NEGATIVE_APPEAL");
    w.other(0).owner = 1;
    w.other(0).SetAppeal(4);
    score(moose, 121, 8, "_POSITIVE_APPEAL");
    registered(moose, 121, 8);

    auto& observed = owner.stats.history.observations;
    DiplomacyAgendaEnvironment environment;
    Check(environment.Initialize(f.Parameters()), "environment");
    f.p[0].met_era[1] = 1;
    w.game.players[0].era = 2;
    observed.removed[1] = 7;
    score(environment, 122, 0, "_ENVIRONMENT");
    observed.removed[1] = 8;
    score(environment, 122, -4, "_ENVIRONMENT");
    observed.forests[1] = 9;
    score(environment, 122, 0, "_ENVIRONMENT");
    observed.parks[1] = 1;
    score(environment, 122, 6, "_ENVIRONMENT");
    registered(environment, 122, 6, {}, true);

    DiplomacyAgendaEthiopianHighlands hills;
    GameEffects::ArgumentList hillArgs{{"MinWarLengthTuns", "5"}, {"NearHillsPenalty", "5"}};
    auto targets = std::make_unique<GameCore::AI::Targets>();
    w.game.players[0].external_targets = targets.get();
    Check(hills.Initialize(f.Parameters(hillArgs)), "highlands");
    score(hills, 123, 0, "_HIGHLANDS");
    targets->EditKnowledgeBase().m_knownCities.emplace_back().m_id = GameCore::Player::CityID(other_player, 12);
    w.defs.terrains[1].hills = true;
    w.other(0).terrain = w.other(1).terrain = 1;
    score(hills, 123, 5, "_HIGHLANDS_POSITIVE");
    w.other(2).terrain = 1;
    score(hills, 123, -5, "_HIGHLANDS_NEGATIVE");
    registered(hills, 123, -5, hillArgs, true);

    Simulation::ZoningDefinition types[1]{};
    types[0].requires_population = true;
    Simulation::DistrictConstruction::World sites{w.world, types};
    GameCore::Player::Districts player;
    player.definitions = types;
    GameCore::City::Districts districts{player, w.yields, {}};
    Simulation::DistrictConstruction::Construction site{sites, city};
    site.Bind(districts);
    DiplomacyAgendaFlatEarther flat;
    Check(flat.Initialize(f.Parameters()), "flat earth");
    score(flat, 124, 0, "_FLAT_EARTHER");
    auto spaceport = std::make_unique<def::District>();
    spaceport->SetDistrictType("DISTRICT_SPACEPORT");
    spaceport->SetCollectionIndex(0);
    const_cast<def::DistrictCollection&>(rows::GetDistrictDefinitions()).push_back(std::move(spaceport));
    auto project = std::make_unique<def::Project>();
    project->SetIsSpaceRace(true);
    project->SetCollectionIndex(0);
    const_cast<def::ProjectCollection&>(rows::GetProjectDefinitions()).push_back(std::move(project));
    subject.stats.projects.counts = {0};
    score(flat, 124, 8, "_FLAT_EARTHER");
    f.other->SetHasCircumnavigatedWorld(true);
    subject.stats.projects.IncrementNumProjectsAdvanced(0);
    Simulation::PlotYield::DistrictState state{0, true};
    Simulation::DistrictWork port{state, 6};
    districts.districts = {&port};
    score(flat, 124, -4, "_FLAT_EARTHER");
    state.pillaged = true;
    score(flat, 124, -3, "_FLAT_EARTHER");
    registered(flat, 124, -3);

    DiplomacyAgendaHammurabiDistricts spread;
    Check(spread.Initialize(f.Parameters()), "district spread");
    score(spread, 125, -3, "_DISTRICT_NEGATIVE");
    state.complete = false;
    score(spread, 125, 5, "_DISTRICT_POSITIVE");
    districts.ChangeExtraDistricts(4);
    score(spread, 125, -2, "_DISTRICT_NEGATIVE");
    registered(spread, 125, -2);

    DiplomacyAgendaKaitiakitanga parks;
    Check(parks.Initialize(f.Parameters()), "kaitiakitanga");
    observed = {};
    score(parks, 126, 0, "_KAITIAKITANGA");
    observed.removed[1] = 1;
    score(parks, 126, -8, "_KAITIAKITANGA");
    observed.parks[1] = 1;
    score(parks, 126, 8, "_KAITIAKITANGA");
    Simulation::ResourceClimate resources;
    resources.definitions[1] = {4, 500};
    Simulation::Components::Context components;
    GameCore::XP2::Game::Instance active{components, [](auto, auto) -> Simulation::Components::Factory {
        return [] { return std::make_unique<Simulation::Components::Component>(); };
    }};
    active.resolve_game = Simulation::Test::GameFactory;
    active.RegisterComponents();
    GameCore::Game::Climate::Manager::RegisterComponent(active, "GameClimate", [&] {
        return GameCore::Game::Climate::Manager::CreateComponent(resources).release();
    });
    active.resolve_map = Simulation::Test::MapFactory;
    active.CreateComponents();
    w.game.components = &active;
    observed.parks[1] = 0;
    resources.ConsumeResource(0, 1, 3, 0, true);
    score(parks, 126, 8, "_KAITIAKITANGA");
    resources.ConsumeResource(1, 1, 3, 0, true);
    score(parks, 126, -8, "_KAITIAKITANGA");
    registered(parks, 126, -8);
    w.game.components = nullptr;

    DiplomacyAgendaLordMines mines;
    Check(mines.Initialize(f.Parameters()), "mines");
    score(mines, 127, 6, "_LORD_OF_MINES");
    Simulation::TreasuryInputs gold;
    gold.tokens_q8 = 1;
    (void)w.grants.State(0).treasury.DoTaxForGold(gold);
    score(mines, 127, -6, "_LORD_OF_MINES");
    registered(mines, 127, -6);

    DiplomacyAgendaMagnificences luxury;
    f.sessions.deal_manager = &catalog.deals;
    Check(luxury.Initialize(f.Parameters()), "magnificences");
    score(luxury, 128, -9, "_NEGATIVE_TRADE");
    auto silk = std::make_unique<def::Resource>();
    silk->SetResourceClassType("RESOURCECLASS_LUXURY");
    const_cast<def::ResourceCollection&>(rows::GetResourceDefinitions()).push_back(std::move(silk));
    catalog.deal_context.definitions = &w.defs;
    auto trade = catalog.deals.CreateDeal(0, 1);
    auto item = deal::Item::Resources::Create(catalog.deal_context);
    item->SetPlayers(1, 0);
    item->SetResource(0);
    trade->AddItem(std::move(item));
    catalog.deals.AddDeal(std::move(trade));
    score(luxury, 128, 3, "_POSITIVE_TRADE");
    registered(luxury, 128, 3);

    DiplomacyAgendaOptimusPrinceps territory;
    Check(territory.Initialize(f.Parameters()), "territory");
    score(territory, 129, 5, "_OPTIMUS_PRINCEPS");
    w.other(0).owner = w.plot.owner = 0;
    score(territory, 129, -13, "_OPTIMUS_PRINCEPS");
    registered(territory, 129, -13);

    Simulation::Relics::Rules rules;
    rules.definitions = {{1}};
    Simulation::Relics::Culture art{w.gameplay, rules};
    art.works.emplace_back(0, 0, "", 1);
    Simulation::Tourism::Rules tourism{w.cities};
    tourism.great_works = &art;
    Simulation::Relics::Buildings gallery{city.identity, city.buildings, {{7, {{4, 0}}}}};
    const std::array works{Simulation::Tourism::City{city, tourism, &gallery}};
    Simulation::Tourism::Player collector{1, works}, empty{0};
    subject.congress.visitor_stats = &collector;
    owner.congress.visitor_stats = &empty;
    DiplomacyAgendaPatronArts arts;
    Check(arts.Initialize(f.Parameters()), "arts");
    score(arts, 130, -8, "_PATRON_OF_ARTS");
    std::swap(owner.congress.visitor_stats, subject.congress.visitor_stats);
    score(arts, 130, 8, "_PATRON_OF_ARTS");
    registered(arts, 130, 8);

    DiplomacyAgendaQueenNile queen;
    Check(queen.Initialize(f.Parameters()), "queen");
    owner.stats.history.military = 100;
    subject.stats.history.military = 121;
    score(queen, 131, 5, "_QUEEN_NILE");
    subject.stats.history.gold_strength = 1;
    score(queen, 131, 0, "_QUEEN_NILE");
    subject.stats.history.gold_strength = 42;
    score(queen, 131, -13, "_QUEEN_NILE");
    registered(queen, 131, -13);
    PoliticalAgendas(f, owner, subject, city, score, registered);
    w.config.slots[1].level = Simulation::Initialization::barbarian;
    score(queen, 131, 0, "_QUEEN_NILE");
    Check(!f.gameplay.calls, "land agendas consume no gameplay RNG");
    GameCore::Context::Globals::ms_pkCurrentContext = previous;
}

void ShieldAgenda() {
    using namespace GameEffects::Effects;
    Game f;
    f.game.turn = 20;
    f.world.game.lists.ever_majors = {1, 2, 0};
    const auto war = [&](int id, int start, bool active) {
        f.relations.war_types[f.relations.index(1, id)] = active ? 1 : -1;
        f.relations.EditWarChangedTurn(1, id) = start;
    };
    war(2, 10, true);
    war(0, 1, true);
    constexpr unsigned wentToWar = 0x84c5abf2, paidForPeace = 0xc704ab6b;
    DiplomacyAgendaWithShieldOrOnIt shield;
    DiplomacyBaseEffect& base = shield;
    shield.BeforeUpdate(53);
    Check(shield.Initialize(f.Parameters({{"ReductionTurns", "2"}})) && shield.Apply(f.other, 53) &&
          !shield.GetCurrentValue(other_player) && !f.p[0].GetIncursionsSince(1, wentToWar, -1),
          "first current war too short");
    ++f.game.turn;
    Check(shield.Apply(f.other, 53) && shield.GetCurrentValue(other_player) == 6 &&
          !f.board.trackers[1][53].IsActive() && shield.Apply(f.other, 53) &&
          f.p[0].GetIncursionsSince(1, wentToWar, -1) == 1,
          "qualifying war stamped once and immediately deactivated with residual value");
    Check(std::string_view(base.GetEffectNameTextKey(other_player)).ends_with("_POSITIVE"),
          "shield positive score label");
    war(2, 20, false);
    war(0, 1, false);
    Check(shield.Apply(f.other, 53) && !shield.GetCurrentValue(other_player),
          "one turn of peace rounds bonus and penalty outward to threshold");
    f.game.turn = 35;
    f.p[0].AddIncursionData(1, paidForPeace, 20);
    Check(shield.Apply(f.other, 53) && shield.GetCurrentValue(other_player) == -8 &&
          !f.p[0].GetIncursionsSince(1, wentToWar, -1), "expired bonus and half payment penalty");
    f.p[0].AddIncursionData(1, paidForPeace, 35);
    Check(shield.Apply(f.other, 53) && shield.GetCurrentValue(other_player) == -10 &&
          std::string_view(base.GetEffectNameTextKey(other_player)).ends_with("_NEGATIVE"),
          "payments stack up to cap");
    shield.SetModifierValue(3);
    Check(shield.DiplomacySimpleEffect::Apply(f.other, 53) && f.board.trackers[1][53].IsActive() &&
          shield.Remove(f.other, 53) && !f.board.trackers[1][53].IsActive() && !f.gameplay.calls,
          "shield explicit removal");
}

void Agendas() {
    using namespace GameEffects::Effects;
    AgendaLifetime<DiplomacyAgendaAmbiorixArmy>();
    AgendaLifetime<DiplomacyAgendaAngevinEmpire>();
    AgendaLifetime<DiplomacyAgendaArchipelagicState>();
    AgendaLifetime<DiplomacyAgendaAyyubidDynasty>();
    AgendaLifetime<DiplomacyAgendaBlackQueen>();
    AgendaLifetime<DiplomacyAgendaBullMoose>();
    AgendaLifetime<DiplomacyAgendaBushido>();
    AgendaLifetime<DiplomacyAgendaCanadianExpeditionary>();
    AgendaLifetime<DiplomacyAgendaEndToSuffering>();
    AgendaLifetime<DiplomacyAgendaEnvironment>();
    AgendaLifetime<DiplomacyAgendaEthiopianHighlands>();
    AgendaLifetime<DiplomacyAgendaExploitative>();
    AgendaLifetime<DiplomacyAgendaFlatEarther>();
    AgendaLifetime<DiplomacyAgendaHammurabiDistricts>();
    AgendaLifetime<DiplomacyAgendaHornChestLoins>();
    AgendaLifetime<DiplomacyAgendaHorseLord>();
    AgendaLifetime<DiplomacyAgendaKaitiakitanga>();
    AgendaLifetime<DiplomacyAgendaKublaiPax>();
    AgendaLifetime<DiplomacyAgendaLastVikingKing>();
    AgendaLifetime<DiplomacyAgendaLawgiver>();
    AgendaLifetime<DiplomacyAgendaLordMines>();
    AgendaLifetime<DiplomacyAgendaMagnificences>();
    AgendaLifetime<DiplomacyAgendaOpportunist>();
    AgendaLifetime<DiplomacyAgendaOptimusPrinceps>();
    AgendaLifetime<DiplomacyAgendaParanoid>();
    AgendaLifetime<DiplomacyAgendaPatronArts>();
    AgendaLifetime<DiplomacyAgendaPerpetuallyOnGuard>();
    AgendaLifetime<DiplomacyAgendaQueenNile>();
    AgendaLifetime<DiplomacyAgendaRavenBanner>();
    AgendaLifetime<DiplomacyAgendaShortLifeGlory>();
    AgendaLifetime<DiplomacyAgendaSimonBolivar>();
    AgendaLifetime<DiplomacyAgendaTrieuDefender>();
    AgendaLifetime<DiplomacyAgendaTurtler>();
    AgendaLifetime<DiplomacyAgendaWithShieldOrOnIt>();
    AgendaLifetime<DiplomacyAgendaZealot>();
}

void Labels() {
    using namespace GameEffects::Effects;
    auto label = [](const DiplomacyBaseEffect& effect, std::string_view expected) {
        const auto* name = effect.GetEffectNameTextKey(other_player);
        Check(name && name == expected, expected.data());
    };
    label(DiplomacyArchaeology{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ARCHAEOLOGY");
    label(DiplomacyBrokenPledge{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BROKEN_PLEDGE");
    label(DiplomacyBrokenPromise{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BROKEN_PROMISE");
    label(DiplomacyConvertCity{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_CONVERT_CITY");
    label(DiplomacyCulturalId{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_CULTURAL_ID");
    label(DiplomacyEspionage{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ESPIONAGE");
    label(DiplomacyForceIncursion{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_INCURSION");
    label(DiplomacyKeptPledge{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KEPT_PLEDGE");
    label(DiplomacyKeptPromise{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KEPT_PROMISE");
    label(DiplomacyNewWarmonger{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_GRIEVANCES");
    label(DiplomacyNoPledge{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_NO_PLEDGE");
    label(DiplomacyNoPromise{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_NO_PROMISE");
    label(DiplomacyOneSidedTrades{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ONE_SIDED_TRADES");
    label(DiplomacyRandomEffect{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_RANDOM");
    label(DiplomacySettledCities{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_SETTLED_CITIES");
    label(DiplomacyTension{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TENSION");
    label(DiplomacyThirdPartyWarmonger{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_THIRD_PARTY_WARMONGER");
    label(DiplomacyTradeRelations{}, "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TRADE_RELATIONS");
}

void Base() {
    Game f;
    GameEffects::Effects::DiplomacySimpleEffect simple;
    GameEffects::Effects::DiplomacyBaseEffect& effect = simple;
    GameEffects::ArgumentList args;
    Check(!effect.owner && !effect.game_effects && effect.update_while_dead && effect.reason_visibility == 1 &&
          !effect.override_set && !effect.override_value && !effect.GetMaxValue(), "constructor defaults");
    auto bad = f.Parameters();
    bad.Owner.reset();
    Check(!effect.Initialize(bad), "missing owner");
    bad.Owner = f.invalid;
    Check(!effect.Initialize(bad) &&
          &effect.GetGameEffects() == &f.effects && !effect.owner, "owner interface required");
    args.emplace_back("InitialValue", "-0.00390625");
    args.emplace_back("MaxValue", "-4");
    args.emplace_back("IncrementTurns", "3.99609375");
    args.emplace_back("ReductionValue", "-1");
    args.emplace_back("ScoreVisibility", "2");
    args.emplace_back("UpdateWhileDead", "false");
    Check(effect.Initialize(f.Parameters(args)) &&
          effect.GetOwner() == &f.world.game.players[0] && effect.initial_value == -1 && effect.GetMaxValue() == -4 &&
          effect.increment_value == -1 && effect.increment_turns == 3 && effect.reduction_value == 1 &&
          effect.score_visibility == 2 && effect.DiplomacyBaseEffect::DiplomacyBaseEffect_Initialize(f.Parameters(args)),
          "signed Q8 conversion and direction");
    effect.BeforeUpdate(7);
    Check(!effect.Apply(f.invalid, 7) && !effect.Remove(f.invalid, 7), "nonplayer subject");
    f.world.processor.players[1].alive = false;
    Check(effect.Apply(f.subject, 7) && !effect.GetCurrentValue(other_player) && f.board.trackers[1].empty(),
          "dead skip succeeds");
    f.world.processor.players[1].alive = true;
    Check(effect.Apply(f.subject, 7) && effect.GetCurrentValue(other_player) == -1, "alive subject dispatch");
    f.world.processor.players[1].alive = false;
    Check(effect.Remove(f.subject, 7) && effect.GetCurrentValue(other_player) == -1, "dead removal skipped");
    effect.update_while_dead = true;
    Check(effect.Remove(f.subject, 7) && !effect.GetCurrentValue(other_player) &&
          effect.Apply(f.subject, 7) && effect.GetCurrentValue(other_player) == -1, "dead updates enabled");
    effect.AfterUpdate(19);
    Check(effect.modifier == 7 && effect.Remove(f.other, 7), "after update leaves captured id");
    effect.SetInitialValue(3);
    effect.SetMaxValue(6);
    effect.SetIncrementValue(2);
    effect.SetIncrementTurns(1);
    Check(effect.Apply(f.other, 7) && effect.GetCurrentValue(other_player) == 3 && effect.GetMaxValue() == 6,
          "typed application");
    f.board.Update();
    Check(effect.GetCurrentValue(other_player) == 5, "step and interval setters");
    effect.AccumulateExtraValue(-9, other_player);
    Check(effect.override_value == -4 && effect.increment_value == -2 && effect.reduction_value == 1,
          "accumulation flips step");
    effect.SetModifierValue(-2);
    Check(effect.Apply(f.other, 7) && effect.GetCurrentValue(other_player) == -2 && !effect.override_set && !effect.override_value,
          "override replaces both start and cap then clears");
    effect.SetModifierValue(-2);
    Check(effect.Apply(f.other, 7) && !effect.override_set && !effect.override_value, "equal value consumes override");
    effect.AccumulateExtraValue(6, other_player);
    Check(effect.override_value == 4 && effect.increment_value == 2 && effect.reduction_value == -1,
          "positive value reverses both directions");
    effect.Remove(f.other, 7);
    effect.reduction_turns = 2;
    effect.accumulates = true;
    effect.Apply(f.other, 7);
    Check(!f.board.trackers[1][7].IsActive() && effect.GetCurrentValue(other_player) == 4, "remove after override");
    effect.Apply(f.other, 7);
    Check(effect.GetCurrentValue(other_player) == 11, "initial plus twice the prior value");
    effect.BeforeUpdate(9);
    effect.SetModifierValue(2);
    effect.Apply(f.other, 12);
    Check(!effect.GetCurrentValue(other_player) && f.board.GetDiplomaticModifierFrom(1, -1, 12) == 512,
          "read id from hook and write id from apply");
    Check(!f.gameplay.calls, "no effect RNG");
}

void FactoryLifetime() {
    Game f;
    using Product = GameEffects::Effects::DiplomacySimpleEffect;
    GameEffects::Factories::EffectFactory<Product> factory;
    auto params = f.Parameters({{"InitialValue", "3.75"}, {"SimpleModifierDescription", "native"}});
    const auto owners = params.Owner.use_count();
    Check(!factory.Create({f.effects, params.Definition, f.invalid}), "invalid factory context");
    auto product = factory.Create(params);
    Check(product && params.Owner.use_count() == owners && params.Definition.use_count() == 1,
          "factory product borrows player and instance, releases processor references");
    std::weak_ptr<GameEffects::IModifierEffect> observed = product;
    params.Definition.reset();
    params.Owner.reset();
    product->BeforeUpdate(56);
    GameCore::FixedPoint amount;
    Check(product->Apply(f.subject, 56) && product->GetMetaDataValue("DiplomaticValue", f.subject, 56, amount) &&
          amount.AsInt() == 3 && f.board.trackers[1][56].GetName() == "native" &&
          product->Remove(f.subject, 56), "dispatch after parameter release");
    product.reset();
    Check(observed.expired(), "last interface owner releases the product");
}

void Metadata() {
    Game f;
    GameEffects::Effects::DiplomacySimpleEffect simple;
    GameEffects::Effects::DiplomacyBaseEffect& effect = simple;
    effect.Initialize(f.Parameters());
    f.board.Activate(1, 15, -257, -512, -1, 1, 1, 1, "negative", 1);
    GameCore::FixedPoint n = GameCore::FixedPoint::FromRaw(19);
    std::string text = "old";
    Check(!effect.GetMetaDataValue("DiplomaticValue", {}, 15, n) &&
          !effect.GetMetaDataValue("DiplomaticValue", f.invalid, 15, n) &&
          !effect.GetMetaDataValue("diplomaticvalue", f.subject, 15, n) && n.GetRaw() == 19 &&
          !effect.GetMetaDataValue("DiplomaticValue", f.subject, 15, text) && text == "old",
          "metadata rejects missing interface, wrong key and text");
    Check(effect.GetMetaDataValue("DiplomaticValue", f.subject, 15, n) && !n.GetRaw(), "score visibility");
    effect.score_visibility = 1;
    Check(effect.GetMetaDataValue("DiplomaticValue", f.subject, 15, n) && n.GetRaw() == -512,
          "round through signed whole points");
}

void Simple() {
    Game f;
    GameEffects::Effects::DiplomacySimpleEffect effect;
    GameEffects::ArgumentList args;
    Check(!effect.SupportsRemove() && effect.GetMessageThrottleTurns() == 20 &&
          effect.DiplomacySimpleEffect_Initialize(f.Parameters(args)), "simple defaults");
    args.emplace_back("StatementKey", "enabled");
    args.emplace_back("HiddenAgenda", "true");
    args.emplace_back("SimpleModifierDescription", "Diplomatic modifier description");
    args.emplace_back("MessageThrottle", "3.5");
    args.emplace_back("MessageThreshold", "2");
    args.emplace_back("InitialValue", "2");
    Check(effect.Initialize(f.Parameters(args)) &&
          effect.DiplomacyBaseEffect_Initialize(f.Parameters(args)) &&
          effect.reason == 0x7a5c1020 && effect.threshold == 2 && effect.GetMessageThrottleTurns() == 3 &&
          effect.GetMaxValue() == 2, "simple arguments and default cap");
    args.clear();
    effect.AttachModifier(3);
    effect.DetachModifier(4);
    Check(!effect.modifier, "attach and detach inert");
    effect.BeforeUpdate(7);
    Check(effect.Apply(f.other, 7) && !effect.CanSendStatement(other_player, 7) && f.board.numbers.empty(),
          "equality below threshold");
    effect.SetModifierValue(3);
    Check(effect.Apply(f.other, 7) && f.Stamp(7) == 10 && f.sessions.open.size() == 1, "kudo and stamp");
    const auto& kudo = *f.sessions.open.front().pending.front();
    Check(kudo.type == 0x601660d6 && kudo.reason == 0x7a5c1020 && kudo.ai_state == 3 &&
          f.board.trackers[1][7].GetName() == "Diplomatic modifier description", "hidden message uses modifier id hash");
    f.game.turn = 13;
    Check(!effect.CanSendStatement(other_player, 7), "inclusive throttle");
    f.game.turn = 14;
    Check(effect.CanSendStatement(other_player, 7), "after throttle");
    effect.SetModifierValue(3);
    effect.Apply(f.other, 7);
    Check(f.Stamp(7) == 10, "unchanged value leaves stamp");
    effect.threshold = -1;
    Check(!effect.CanSendStatement(other_player, 7), "positive value and negative threshold");
    effect.SetModifierValue(-2);
    effect.Apply(f.other, 7);
    Check(std::ranges::equal(f.p[0].messages, std::vector<GameCore::Player::MessageData>{{false, 1, 0x7a5c1020, true}}) &&
          f.Stamp(7) == 14, "warning rejected into retry queue before stamp");
    f.game.turn = 18;
    effect.SetModifierValue(-4);
    f.game.generating = true;
    effect.Apply(f.other, 7);
    f.game.generating = false;
    f.game.unserializing = true;
    effect.SetModifierValue(-5);
    effect.Apply(f.other, 7);
    Check(f.Stamp(7) == 14 && effect.GetCurrentValue(other_player) == -5 && f.p[0].messages.size() == 1,
          "generation and loading only suppress delivery");
    f.game.unserializing = false;
    effect.SetModifierValue(-3);
    effect.Apply(f.other, 7);
    Check(f.Stamp(7) == 18 && f.p[0].messages.size() == 1, "improvement below zero stamps silently");
    f.game.turn = 25;
    f.sessions.players[0].alive = false;
    Check(!effect.CanSendStatement(other_player, 7), "dead owner");
    f.sessions.players[0].alive = true;
    f.sessions.players[0].ai = false;
    Check(!effect.CanSendStatement(other_player, 7), "human owner");
    f.sessions.players[0].ai = true;
    f.relations.pairs.at(f.relations.index(0, 1)).met = f.p[0].met[1] = false;
    Check(!effect.CanSendStatement(other_player, 7) && effect.Remove(f.other, 7) && !effect.GetCurrentValue(other_player), "unmet and removal");
}

void ActionPreferences() {
    using GameCore::AI::Diplomatic;
    using GameCore::AI::DiplomaticActions;
    using GameCore::AI::DiplomaticPreference;
    using GameCore::Context::Globals;
    Game f;
    auto* previous = Globals::GetContext();
    Simulation::Test::DefinitionContext catalog(f.world.game);
    auto& repo = *(catalog.context.m_pkDefinitions = std::make_unique<GameCore::Definition::Repository>());
    auto& actions = const_cast<GameCore::Definition::DiplomaticActionCollection&>(repo.GetDiplomaticActionDefinitions());
    for (const auto* name : {"OPEN", "TRADE", "INVALID"}) {
        auto row = std::make_unique<GameCore::Definition::DiplomaticAction>();
        row->SetCollectionIndex(actions.size() == 2 ? UINT32_MAX : actions.size());
        row->SetDiplomaticActionType(name);
        actions.push_back(std::move(row));
    }
    auto& owner = f.world.game.players[0];
    f.world.config.slots[0].level = Simulation::Initialization::barbarian;
    Diplomatic ai;
    owner.m_pkDiplomaticAi = &ai;
    ai.Initialize(&owner);
    auto& system = f.effects.GetModifierSystem();
    auto def = f.Definition({{"Action", "TRADE, INVALID, MISSING, OPEN, TRADE"}, {"Favored", "true"}});
    def->type = 150;
    Check(!system.AttachModifier(f.invalid, def, true).modifier, "preference requires player owner");
    auto modifier = system.AttachModifier(f.owner, def, true).modifier;
    const auto preference = [&](int index) {
        return ai.GetPartnerActionPreference(other_player, DiplomaticActions{index});
    };
    Check(modifier && preference(0) == DiplomaticPreference::FAVORED && preference(1) == DiplomaticPreference::FAVORED &&
          ai.GetPartnerActionPreference(GameCore::PlayerTypes{0}, DiplomaticActions{0}) == DiplomaticPreference::NEUTRAL,
          "registered effect changes only the target partner");
    ai.SetPartnerActionPreference(other_player, DiplomaticActions{1}, DiplomaticPreference::NEUTRAL);
    Check(preference(1) == DiplomaticPreference::FAVORED, "duplicate action applies twice");
    modifier->Deactivate();
    Check(preference(0) == DiplomaticPreference::NEUTRAL && preference(1) == DiplomaticPreference::NEUTRAL,
          "deactivation neutralizes preferences");
    GameEffects::Effects::AdjustDiplomaticActionPreference effect;
    Check(effect.Initialize(f.Parameters({{"Action", "TRADE"}})) && effect.Apply(f.other) &&
          preference(1) == DiplomaticPreference::DISFAVORED && effect.Remove(f.other) &&
          preference(1) == DiplomaticPreference::NEUTRAL, "default disfavor and removal");
    Check(effect.Initialize(f.Parameters()) && effect.Apply(f.other) && preference(1) == DiplomaticPreference::NEUTRAL,
          "empty action list clears previous actions");
    ai.Uninitialize();
    Globals::ms_pkCurrentContext = previous;
}

void DiplomaticSamples() {
    using GameCore::Context::Globals;
    Game f(true);
    sqlite3* raw{};
    Check(!sqlite3_open(":memory:", &raw), "open modifier catalog");
    std::unique_ptr<sqlite3, decltype(&sqlite3_close)> db(raw, sqlite3_close);
    Check(!sqlite3_exec(raw, R"(
        CREATE TABLE Types(Type, Hash);
        CREATE TABLE TypeTags(Type, Tag);
        CREATE TABLE ModifierStrings(ModifierId, Context, Text);
        INSERT INTO Types VALUES ('SIMPLE', 91), ('COLLECTION', -17);
        INSERT INTO TypeTags VALUES ('SIMPLE','DIPLOMACY_MODIFIER'), ('SIMPLE','DIPLOMACY_MODIFIER'),
                                    ('COLLECTION','DIPLOMACY_MODIFIER');
        INSERT INTO ModifierStrings VALUES ('POSITIVE','Description','WRONG'), ('POSITIVE','Sample','LOC_SAMPLE'),
                                         ('FRACTION','Sample','LOC_FRACTION');
    )", nullptr, nullptr, nullptr), "load modifier catalog");
    auto context = std::make_unique<Simulation::Test::DefinitionContext>(f.world.game);
    context->context.m_pGameplayDatabase = std::make_unique<Database::SQLiteConnection>(raw);
    GameCore::Game::Instance active;
    active.effects = &f.effects;
    Globals::ms_pkCurrentGame = &active;
    auto& config = f.world.config;
    config.slots[0].level = Simulation::Religion::minor_level;
    for (int i : {0, 1}) {
        config.slots[i].status = 1;
        config.slots[i].display_name = i ? "Subject" : "Owner";
    }
    auto& owner = f.world.game.players[0];
    owner.ever_alive = true;
    GameCore::AI::Diplomatic ai;
    ai.Initialize(&owner);
    auto& system = f.effects.GetModifierSystem();
    auto attach = [&](const char* id, const char* amount) {
        auto def = f.Definition({{"InitialValue", amount}, {"SimpleModifierDescription", "LOC_REASON"}});
        def->id = id;
        auto modifier = system.AttachModifier(f.owner, def, true).modifier;
        Check(bool(modifier), "attach sample modifier");
        return modifier;
    };
    auto first = attach("POSITIVE", "3.75");
    attach("ZERO", "0");
    attach("NEGATIVE", "-2");
    auto fraction = f.Definition({});
    fraction->id = "FRACTION";
    fraction->type = 0xffffffefu;
    Check(bool(system.AttachModifier(f.owner, fraction, true).modifier), "attach collection score");
    const auto key = [](const Localization::String& str) {
        return str.base.buffer ? std::string_view(str.base.buffer.get(), str.base.length) : std::string_view{};
    };
    for (int visibility : {0, 1}) {
        f.p[1].EditVisibilityLevels()[0] = GameCore::DiplomaticVisibilityTypes(visibility);
        const auto rows = ai.GetDiplomaticModifiers(other_player);
        Check(rows.size() == 3 && rows[0].first.AsInt() == 3 && rows[1].first.AsInt() == -2 &&
              key(rows[0].second) == "LOC_SAMPLE" && key(rows[1].second) == "LOC_TOOLTIP_DIPLOMACY_UNKNOWN_REASON" &&
              rows[1].second.arguments.empty(), "ordered nonzero samples and unknown fallback");
        Check(rows[2].first.GetRaw() == 129 && key(rows[2].second) == "LOC_FRACTION" &&
              rows[2].second.arguments.size() == 3 && rows[2].second.arguments.back().integer == 17,
              "signed tag hash and collection fallback retain fractional Q8 score and text argument");
        const auto& args = rows[0].second.arguments;
        Check(args.size() == 7 && args[0].name == "InitialValue" && args[0].single == 3.75f &&
              args[1].name == "SimpleModifierDescription" && key(*args[1].text) == "LOC_REASON" &&
              args[2].name == "OwnerName" && key(*args[2].text) == "Owner" &&
              args[3].name == "SubjectName" && key(*args[3].text) == "Subject" &&
              args[4].name == "diplomaticReason" &&
              key(*args[4].text) == (visibility ? "LOC_REASON" : "LOC_TOOLTIP_DIPLOMACY_UNKNOWN_REASON") &&
              args[5].name == "diplomaticValue" && args[5].integer == 3 && args[6].name == "messageKey",
              "known arguments precede player names and visibility-dependent effect arguments");
    }
    Check(ai.GetDiplomaticModifiers(GameCore::PlayerTypes{2}).empty(), "other subject has no score");
    config.slots[0].level = Simulation::Initialization::barbarian;
    Check(ai.GetDiplomaticModifiers(other_player).empty(), "barbarian skips samples");
    config.slots[0].level = Simulation::Religion::minor_level;
    Check(!sqlite3_exec(raw, "DELETE FROM TypeTags", nullptr, nullptr, nullptr) &&
          ai.GetDiplomaticModifiers(other_player).empty(), "reset filter observes removed tags");
    const auto noSubject = f.effects.GetTextProvider().GetText(first, "LOC_SAMPLE", {});
    Check(noSubject.arguments.size() == 6 && noSubject.arguments[4].integer == 0,
          "subjectless sample uses unnamed effect reason and zero");
    ai.Uninitialize();
    Globals::ms_pkCurrentGame = nullptr;
    Globals::ms_pkCurrentContext = nullptr;
}

void WarningAndBinding() {
    Game f;
    GameEffects::ArgumentList args;
    args.emplace_back("DiplomacyKey", "WARNING_STOP_SPYING_ON_ME");
    args.emplace_back("InitialValue", "-1");
    f.p[0].promise_costs = {{0xc298a89c, 5}};
    auto& system = f.effects.GetModifierSystem();
    system.SetNextModifierId(89);
    auto def = f.Definition(args);
    Check(!system.AttachModifier(f.invalid, def, true).modifier && system.GetNextModifierId() == 89,
          "factory rejects an owner without a player before allocating an id");
    auto result = system.AttachModifier(f.owner, def, true);
    Check(result.code == 0 && result.modifier && result.modifier == system.GetModifier(89) &&
          f.Stamp(89) == 10 && f.sessions.open.empty() && f.board.GetDiplomaticModifierFrom(1, -1, 89) == -256,
          "insufficient favor stamps even without a request");
    GameEffects::ModifierReference live = system.GetModifier(89);
    auto& provider = f.effects.GetMetaDataProvider();
    GameCore::FixedPoint score;
    std::string text = "unchanged";
    Check(provider.GetValue(live, "DiplomaticValue", f.subject, score) && score.GetRaw() == -256 &&
          !provider.GetValue(live, "DiplomaticValue", score) && score.GetRaw() == -256 &&
          !provider.GetValue(live, "DiplomaticValue", f.subject, text) && text == "unchanged",
          "active instance ID reaches the live diplomacy effect through metadata provider");
    result.modifier->Deactivate();
    Check(!f.board.GetDiplomaticModifierFrom(1, -1, 89), "manager dispatches removal");
    f.p[0].favor = 5;
    f.game.turn = 31;
    result.modifier->Activate();
    Check(f.Stamp(89) == 31 && f.sessions.open.size() == 1 &&
          f.sessions.open.front().pending.front()->type == 0x20592d83 &&
          f.sessions.open.front().pending.front()->ai_state == -1, "direct warning by diplomacy key");
    f.game.turn = 60;
    GameEffects::Effects::DiplomacySimpleEffect effect;
    Check(effect.Initialize(f.Parameters(args)), "independent warning effect");
    effect.BeforeUpdate(89);
    effect.SetModifierValue(-2);
    effect.Apply(f.other, 89);
    Check(f.Stamp(89) == 60 && f.p[0].messages.empty(), "direct rejection skips retry");
    Check(effect.Initialize(f.Parameters()), "clear message flags from parameters");
    f.game.turn = 100;
    effect.SetModifierValue(-3);
    effect.Apply(f.other, 89);
    Check(f.Stamp(89) == 60, "no statement flags");
    Check(system.ClearModifier(89) && !system.GetModifier(89), "manager releases modifier");

}

template<class Effect>
void Event(Int expected, Int custom, GameCore::Player::DiplomacyBlackboard::Slots<Int>
               GameCore::Player::DiplomacyBlackboard::*counts,
           bool broken) {
    Game f;
    auto& count = (f.board.*counts)[1];
    Effect effect;
    GameEffects::ArgumentList args;
    args.emplace_back("ModifierPerTransgression", "-1.00390625");
    args.emplace_back("ModifierPerKeptPromise", "3");
    args.emplace_back("ModifierPerKeptPledge", "5.99609375");
    Check(!effect.SupportsRemove() && effect.DiplomacySimpleEffect_Initialize(f.Parameters(args)) &&
          effect.amount == custom, "specific argument and floor");
    args = {};
    args.emplace_back("ReductionTurns", "2");
    args.emplace_back("StatementKey", "statement");
    Check(effect.Initialize(f.Parameters(args)) && effect.amount == expected,
          "default event value");
    effect.BeforeUpdate(41);
    count = -1;
    Check(effect.Apply(f.other, 41) && count == -1 && f.board.trackers[1].empty(),
          "negative counts left intact");
    count = 0;
    Check(effect.Apply(f.other, 41) && f.board.trackers[1].empty(), "zero event skipped");
    count = 2;
    (f.board.*counts)[0] = 1;
    bool delivered = false;
    f.p[0].sent = [&](Message message) {
        Check(!count && f.board.trackers[1][41].IsActive() && !f.Stamp(41) &&
              message.kudo == (expected > 0), "consume, activate, notify, stamp, deactivate");
        delivered = true;
    };
    Check(effect.Apply(f.subject, 41) && delivered && !count && (f.board.*counts)[0] == 1 &&
          effect.GetCurrentValue(other_player) == 2 * expected && !f.board.trackers[1][41].IsActive(),
          "per subject event transfer then removal");
    count = 1;
    Check(effect.Apply(f.other, 41) && effect.GetCurrentValue(other_player) == 3 * expected && !count, "accumulate residual");
    f.p[0].DoTurn(11);
    f.p[0].DoTurn(12);
    Check(effect.GetCurrentValue(other_player) == 3 * expected + (expected < 0 ? 1 : -1), "decay on upkeep");
    f.board.Activate(1, 41, 256, 256, 0, 0, 1, 256, "manual", 0);
    Check(effect.Remove(f.other, 41) && f.board.trackers[1][41].IsActive() == !broken,
          "only broken events forward explicit remove");
}

void Events() {
    Event<GameEffects::Effects::DiplomacyBrokenPromise>(-6, -2, &GameCore::Player::DiplomacyBlackboard::broken_promise_count, true);
    Event<GameEffects::Effects::DiplomacyKeptPromise>(4, 3, &GameCore::Player::DiplomacyBlackboard::kept_promises, false);
    Event<GameEffects::Effects::DiplomacyNoPromise>(-3, -2, &GameCore::Player::DiplomacyBlackboard::no_promises, false);
    Event<GameEffects::Effects::DiplomacyBrokenPledge>(-6, -2, &GameCore::Player::DiplomacyBlackboard::broken_pledge_count, true);
    Event<GameEffects::Effects::DiplomacyKeptPledge>(4, 5, &GameCore::Player::DiplomacyBlackboard::kept_pledges, false);
    Event<GameEffects::Effects::DiplomacyNoPledge>(-3, -2, &GameCore::Player::DiplomacyBlackboard::no_pledges, false);

    Game f;
    Simulation::Deals::Context deals;
    WarContext war{deals};
    f.p[0].OnPromiseBroken(1, 0xc298a89c, 10, war);
    GameEffects::Effects::DiplomacyBrokenPromise broken;
    broken.Initialize(f.Parameters());
    broken.BeforeUpdate(21);
    broken.Apply(f.other, 21);
    Check(!f.board.GetBrokenPromisesOn(1) && f.board.GetBrokenPromiseTurn(1) == 10 &&
          !broken.GetCurrentValue(other_player) && !f.gameplay.calls, "instant reduction keeps retribution stamp");

    f.p[0].OnPromiseKept(1, 0x9c55a0d8, war);
    GameEffects::Effects::DiplomacyKeptPledge kept;
    GameEffects::ArgumentList args;
    args.emplace_back("ModifierPerKeptPledge", "-8388608");
    args.emplace_back("ReductionTurns", "1");
    kept.Initialize(f.Parameters(args));
    kept.BeforeUpdate(11);
    f.board.ChangeKeptPledgesOn(1, 511);
    kept.Apply(f.other, 11);
    Check(!f.board.GetKeptPledgesOn(1) && !f.board.trackers[1][11].IsActive() &&
          !kept.GetCurrentValue(other_player), "wrapped product still consumes event and removes");
}

template<class Effect>
void StatementGate(Id type, bool skip_start) {
    Game f;
    Effect effect;
    GameEffects::ArgumentList args;
    args.emplace_back("MessageThreshold", "100");
    args.emplace_back("StatementKey", "issue");
    args.emplace_back("ReductionTurns", "2");
    Check(effect.Initialize(f.Parameters(args)) && !effect.SupportsRemove(),
          "incursion initialization");
    effect.BeforeUpdate(7);
    f.p[0].AddIncursionData(1, type, 0);
    f.p[0].AddIncursionData(0, type, 2);
    f.p[0].AddIncursionData(1, type + 1, 2);
    Check(!effect.HasNewIncursions(1, 0) && !effect.CanSendStatement(other_player, 7), "type, player and turn filter");
    f.p[0].AddIncursionData(1, type, 5);
    Check(effect.HasNewIncursions(1, 4) && !effect.HasNewIncursions(1, 5), "exclusive incident turn");
    f.sessions.players[0].ai = false;
    Check(!effect.CanSendStatement(other_player, 7), "human sender");
    f.sessions.players[0].ai = true;
    f.relations.pairs.at(f.relations.index(0, 1)).met = f.p[0].met[1] = false;
    Check(!effect.CanSendStatement(other_player, 7), "unmet sender");
    f.relations.pairs.at(f.relations.index(0, 1)).met = f.p[0].met[1] = true;
    f.game.start_turn = f.game.turn;
    Check(effect.CanSendStatement(other_player, 7) == !skip_start, "only settlement blocks start turn");
    f.sessions.players[0].alive = false;
    f.game.turn = 11;
    Check(effect.CanSendStatement(other_player, 7), "no live sender or score gate");
    f.sessions.players[0].alive = true;
    Check(effect.Apply(f.subject, 7) && f.Stamp(7) == 11 && f.sessions.open.size() == 1,
          "virtual gate used by simple effect");
    f.game.turn = 32;
    Check(!effect.CanSendStatement(other_player, 7), "old incursions blocked after cooldown");
    f.p[0].AddIncursionData(1, type, 12);
    f.game.turn = 31;
    Check(!effect.CanSendStatement(other_player, 7), "inclusive incursion throttle");
    f.game.turn = 32;
    Check(effect.CanSendStatement(other_player, 7), "fresh incursion after throttle");
    f.board.Activate(1, 7, 256, 256, 0, 0, 1, 256, "manual", 0);
    Check(effect.Remove(f.other, 7) && f.board.trackers[1][7].IsActive(), "explicit removal ignored");
}

void Incursions() {
    StatementGate<GameEffects::Effects::DiplomacyArchaeology>(0x1347b09f, false);
    StatementGate<GameEffects::Effects::DiplomacyEspionage>(0xc298a89c, false);
    StatementGate<GameEffects::Effects::DiplomacySettledCities>(0xfadf5055, true);
    Game f;
    GameEffects::Effects::DiplomacyArchaeology digs;
    GameEffects::Effects::DiplomacyEspionage spies;
    GameEffects::Effects::DiplomacySettledCities cities;
    GameEffects::ArgumentList args;
    Check(digs.DiplomacySimpleEffect_Initialize(f.Parameters(args)) && digs.amount == -5 &&
          spies.DiplomacySimpleEffect_Initialize(f.Parameters(args)) && spies.amount == -5 &&
          cities.DiplomacySimpleEffect_Initialize(f.Parameters(args)) && cities.penalty == 3 && cities.range == 8 &&
          !cities.include_capital, "incursion defaults");
    args.emplace_back("ModifierPerTransgression", "-1.00390625");
    args.emplace_back("InitialValue", "1");
    args.emplace_back("ReductionTurns", "2");
    args.emplace_back("IncludeCapital", "true");
    args.emplace_back("Penalty", "4.00390625");
    args.emplace_back("Range", "-2.00390625");
    digs.Initialize(f.Parameters(args));
    spies.Initialize(f.Parameters(args));
    cities.Initialize(f.Parameters(args));
    digs.BeforeUpdate(1);
    spies.BeforeUpdate(2);
    cities.BeforeUpdate(3);
    Check(cities.range == 3 && cities.include_capital && cities.penalty == 4 &&
          digs.amount == -2 && spies.amount == -2, "incursion argument conversion");
    Check(digs.Apply(f.other, 1) && digs.GetCurrentValue(other_player) == 1 &&
          spies.Apply(f.other, 2) && !f.board.trackers[1].contains(2) &&
          cities.Apply(f.other, 3) && !f.board.trackers[1].contains(3), "empty histories");
    for (Id type : {0x1347b09fu, 0xc298a89cu, 0xfadf5055u})
        for (Int turn : {1, 2}) f.p[0].AddIncursionData(1, type, turn);
    Check(digs.Apply(f.other, 1) && digs.GetCurrentValue(other_player) == -4 && f.board.trackers[1][1].IsActive() &&
          spies.Apply(f.other, 2) && spies.GetCurrentValue(other_player) == -2 && !f.board.trackers[1][2].IsActive() &&
          cities.Apply(f.other, 3) && cities.GetCurrentValue(other_player) == -8, "two incidents treated differently");
    Check(spies.Apply(f.other, 2) && spies.GetCurrentValue(other_player) == -4 &&
          f.p[0].GetIncursionsSince(1, 0xc298a89c, 0) == 2, "espionage repeats without consuming history");
    f.p[0].ClearIncursionData(1);
    Check(cities.Apply(f.other, 3) && !cities.GetCurrentValue(other_player), "settled cities forces zero");
}

void Force() {
    Game f;
    GameEffects::Effects::DiplomacyForceIncursion effect;
    Int stage = 0, low = 8 * 256, current = 0;
    f.game.first_threshold_q8 = [&](Int owner) {
        Check(owner == 0 && stage == 0, "first diplomatic threshold");
        stage = 1;
        return low;
    };
    f.game.second_threshold_q8 = [&](Int owner) {
        Check(owner == 0 && stage == 1, "second diplomatic threshold");
        stage = 2;
        return 13 * 256;
    };
    f.game.regional_strength = [&](Int owner, Int other) {
        Check(owner == 0 && other == 1 && stage == 2, "strength orientation and query order");
        stage = 0;
        return current;
    };
    Check(!effect.SupportsRemove() && effect.Initialize(f.Parameters()), "force defaults");
    effect.BeforeUpdate(4);
    for (const auto& [strength, score] : std::map<Int, Int>{{3, 0}, {4, -1}, {7, -1}, {8, -2}, {12, -2},
                                                           {13, -3}, {25, -3}, {26, -4}}) {
        current = strength;
        Check(effect.Apply(f.other, 4) && effect.GetCurrentValue(other_player) == score, "force bands at thresholds");
    }
    low = 8 * 256 + 3;
    current = 4;
    Check(effect.Apply(f.other, 4) && !effect.GetCurrentValue(other_player), "fractional half threshold");
    Check(effect.Remove(f.other, 4) && !f.board.trackers[1][4].IsActive(), "force removal");
}

void Governments() {
    Game f;
    Simulation::Policies::Rules rules;
    rules.governments.resize(2);
    rules.governments[0].other_government_intolerance = -5;
    rules.governments[1].other_government_intolerance = -3;
    Check(rules.governments[1].GetOtherGovernmentIntolerance() == -3, "government intolerance");
    Simulation::Policies::PlayerPolicies a(rules), b(rules);
    GameCore::Game::Culture game;
    GameCore::Player::Culture first(game), second(game);
    f.game.government_rules = &rules;
    f.game.governments.emplace(0, DiplomacyGovernment{a, first});
    f.game.governments.emplace(1, DiplomacyGovernment{b, second});
    GameEffects::Effects::DiplomacyGovernments effect;
    Check(effect.Initialize(f.Parameters()), "government initialization");
    effect.BeforeUpdate(4);
    a.current = 0;
    Check(effect.Apply(f.other, 4) && !effect.GetCurrentValue(other_player), "missing government");
    b.current = 0;
    first.other_government_intolerance_multiplier_q8 = 128;
    second.ChangeOtherGovernmentIntoleranceMultiplier(1);
    first.ChangeOtherGovernmentIntoleranceModifier(3);
    second.ChangeOtherGovernmentIntoleranceModifier(-1);
    Check(effect.Apply(f.other, 4) && effect.GetCurrentValue(other_player) == 6, "matching reverses sum and halves toward zero");
    b.current = 1;
    Check(effect.Apply(f.other, 4) && effect.GetCurrentValue(other_player) == -7, "different governments and both modifiers");
    rules.governments[1].slots.push_back({1, 1});
    Check(effect.Apply(f.other, 4) && effect.GetCurrentValue(other_player) == -9, "unequal slots suppress both modifiers");
    Check(effect.Remove(f.other, 4) && !effect.GetCurrentValue(other_player), "government removal");
}

void OneSided() {
    Game f;
    GameEffects::Effects::DiplomacyOneSidedTrades effect;
    GameEffects::ArgumentList args;
    args.emplace_back("MaxValue", "5");
    args.emplace_back("ReductionTurns", "2");
    Check(!effect.SupportsRemove() && effect.DiplomacySimpleEffect_Initialize(f.Parameters(args)) &&
          effect.trade_per_point == 10, "one sided defaults");
    effect.Initialize(f.Parameters(args));
    effect.BeforeUpdate(4);
    auto& other = f.p[1].EditBlackboard();
    f.board.ChangeOneSidedTradeValueTo(1, 20, 10);
    other.ChangeOneSidedTradeValueTo(0, -10, 10);
    Check(effect.Apply(f.other, 4) && f.board.trackers[1].empty(), "only positive subject to owner value");
    other.ChangeOneSidedTradeValueTo(0, 49, 10);
    Check(effect.Apply(f.other, 4) && effect.GetCurrentValue(other_player) == 3 && !f.board.trackers[1][4].IsActive() &&
          other.GetOneSidedTradeValueTo(0) == 39, "truncated quotient and balance retained");
    Check(effect.Apply(f.other, 4) && effect.GetCurrentValue(other_player) == 2, "remaining room replaces old value");
    args.emplace_back("TradeValuePerModifierPoint", "0.00390625");
    effect.DiplomacySimpleEffect_Initialize(f.Parameters(args));
    f.board.Activate(1, 4, 256, 256, 0, 0, 1, 256, "manual", 0);
    Check(effect.Apply(f.other, 4) && effect.Remove(f.other, 4) && f.board.trackers[1][4].IsActive(), "zero divisor skipped");
    args.pop_back();
    args.emplace_back("TradeValuePerModifierPoint", "-0.00390625");
    effect.DiplomacySimpleEffect_Initialize(f.Parameters(args));
    Check(effect.Apply(f.other, 4) && !effect.GetCurrentValue(other_player) && !f.board.trackers[1][4].IsActive(),
          "unsigned division by negative argument");
}

void ThirdParty() {
    Game f;
    using Effect = GameEffects::Effects::DiplomacyThirdPartyEffects;
    Effect effect;
    Check(!effect.SupportsRemove() && effect.DiplomacySimpleEffect_Initialize(f.Parameters()) &&
          effect.type == Effect::Type::none && effect.max_magnitude == 10 && effect.amount == 5 &&
          effect.turns == 30, "third party defaults");
    Check(!effect.GetEffectNameTextKey(other_player), "unknown incident has no tracker label");
    effect.type = Effect::Type::friendship_friend;
    Check(std::string_view(effect.GetEffectNameTextKey(other_player)) ==
          "LOC_TOOLTIP_SAMPLE_DIPLOMACY_DECLARED_FRIENDHIP_With_FRIEND", "literal incident label spelling");
    Check(effect.ConvertTPETNameToEnum("DenouncedFriend") == Effect::Type::none &&
          effect.ConvertTPETNameToEnum("denouncedEnemy") == Effect::Type::none, "exact XP2 spellings");
    const char* names[] = {
        "DeclaredSurpriseWarOnFriend", "DenoucedFriend", "DeclaredFriendshipWithFriend", "AlliedWithFriend",
        "DeclaredSurpriseWarOnEnemy", "DenouncedEnemy", "DeclaredFriendshipWithEnemy", "AlliedWithEnemy"
    };
    for (Int i = 0; i < 8; ++i)
        Check(Int(effect.ConvertTPETNameToEnum(names[i])) == i + 1, "third party enum");
    GameEffects::ArgumentList args;
    args.emplace_back("TurnsForIncidentToFadeOut", "10.00390625");
    args.emplace_back("AmountPerIncident", "-4.00390625");
    args.emplace_back("MaxEffectMagnitude", "3.5");
    args.emplace_back("EffectType", names[0]);
    Check(effect.Initialize(f.Parameters(args)) && effect.amount == -5 &&
          effect.max_magnitude == 3 && effect.turns == 10, "third party arguments");
    effect.BeforeUpdate(6);
    auto& g = f.relations;
    const auto war = [&](Int a, Int b, Int aggressor, Int type, Int turn) {
        const auto index = g.index(a, b);
        g.war_types[index] = type;
        g.pairs[index].aggressor = aggressor;
        g.pairs[index].war_turn = turn;
    };
    constexpr Int surprise = 0x4396d725;
    g.SetHasDeclaredFriendship(0, 2, true, 1);
    g.SetIsAllied(0, 3, 1, 2);
    war(1, 2, 2, surprise, 7);
    war(1, 3, 1, 17, 9);
    Check(!effect.CalculateDeclaredSurpriseWarOnFriend(0, 1), "only subject initiated surprise war");
    war(1, 2, 1, surprise, 7);
    war(1, 3, 1, surprise, 1);
    f.p[1].denounced_turn[2] = 13;
    f.p[1].denounced_turn[3] = 0;
    g.SetHasDeclaredFriendship(1, 2, true, 6);
    g.SetHasDeclaredFriendship(1, 3, true, 2);
    g.SetIsAllied(1, 2, 1, 5);
    g.SetIsAllied(1, 3, 2, 10);
    Check(effect.CalculateDeclaredSurpriseWarOnFriend(0, 1) == -5 &&
          effect.CalculateDenoucedFriend(0, 1) == -5 &&
          effect.CalculateDeclaredFriendshipWithFriend(0, 1) == -4 &&
          effect.CalculateAlliedWithFriend(0, 1) == -8, "per incident fade, negative floor, future and expired");
    Check(!effect.CalculateDeclaredSurpriseWarOnEnemy(0, 1) && !effect.CalculateDenouncedEnemy(0, 1) &&
          !effect.CalculateDeclaredFriendshipWithEnemy(0, 1) && !effect.CalculateAlliedWithEnemy(0, 1),
          "friends excluded by enemy filter");
    for (Int i = 0; i < 4; ++i) {
        effect.type = effect.ConvertTPETNameToEnum(names[i]);
        Check(effect.Apply(f.other, 6) && effect.GetCurrentValue(other_player) == -3, "negative cap and dispatch");
    }
    Check(effect.Remove(f.other, 6) && f.board.trackers[1][6].IsActive(), "ignored incident removal");
    g.SetHasDeclaredFriendship(0, 2, false, 9);
    g.SetIsAllied(0, 3, -1, 9);
    f.p[0].denounced_turn[2] = 5;
    war(0, 3, 3, 12, 2);
    effect.amount = 5;
    Check(!effect.CalculateDeclaredSurpriseWarOnFriend(0, 1) &&
          effect.CalculateDeclaredSurpriseWarOnEnemy(0, 1) == 5 &&
          effect.CalculateDenouncedEnemy(0, 1) == 5 &&
          effect.CalculateDeclaredFriendshipWithEnemy(0, 1) == 4 &&
          effect.CalculateAlliedWithEnemy(0, 1) == 8, "war or denouncement and positive ceiling");
    for (Int i = 4; i < 8; ++i) {
        effect.type = effect.ConvertTPETNameToEnum(names[i]);
        Check(effect.Apply(f.other, 6) && effect.GetCurrentValue(other_player) == 3, "positive cap and dispatch");
    }
    effect.type = Effect::Type::none;
    Check(effect.Apply(f.other, 6) && !effect.GetCurrentValue(other_player), "unrecognized effect zero");
    f.p[0].alive_majors = {0, 1, 2};
    Check(effect.CalculateAlliedWithEnemy(0, 1) == 3, "only living majors");
    effect.turns = 0;
    bool rejected = false;
    try { (void)effect.CalculateAlliedWithEnemy(0, 1); }
    catch (const std::domain_error&) { rejected = true; }
    Check(rejected, "invalid duration stops at fixed division");
}

void FirstImpressions() {
    Game f;
    GameEffects::Effects::DiplomacyRandomEffect effect;
    Check(!effect.SupportsRemove() && effect.DiplomacySimpleEffect_Initialize(f.Parameters()) &&
          effect.range == 3 && !effect.difficulty_offset, "random defaults");
    GameEffects::ArgumentList args;
    args.emplace_back("RandomRange", "2.5");
    args.emplace_back("DifficultyOffset", "-1.00390625");
    args.emplace_back("InitialValue", "1");
    args.emplace_back("ReductionTurns", "2");
    Check(effect.Initialize(f.Parameters(args)), "random initialization");
    f.board.first_impressions[1] = 20;
    effect.BeforeUpdate(9);
    Check(effect.Apply(f.other, 9) && f.board.GetBool(9, 0xe59a8aec, 1) && effect.GetCurrentValue(other_player) == -4 &&
          !f.board.trackers[1][9].IsActive(), "Q8 percentage before multiplication, human difficulty offset");
    f.board.first_impressions[1] = 99;
    Check(effect.Apply(f.other, 9) && effect.GetCurrentValue(other_player) == 1 && !f.board.trackers[1][9].IsActive(),
          "repeated application passes through to initial value and deactivation");
    f.sessions.players[1].ai = true;
    effect.BeforeUpdate(10);
    Check(effect.Apply(f.other, 10) && effect.GetCurrentValue(other_player) == 2 && f.board.GetBool(10, 0xe59a8aec, 1),
          "fresh modifier, nonhuman, top interval");
    f.board.Activate(1, 10, 256, 256, 0, 0, 1, 256, "manual", 0);
    Check(effect.Remove(f.other, 10) && f.board.trackers[1][10].IsActive() && !f.gameplay.calls,
          "random removal inert, effect never rerolls");
    f.board.Initialize(f.p[0], f.gameplay, false, false);
    const auto calls = f.gameplay.calls;
    effect.BeforeUpdate(11);
    Check(calls == 64 && effect.Apply(f.other, 11) && f.gameplay.calls == calls, "initialized board supplies roll");
}

void TradeRelations() {
    Game f;
    Simulation::Map::LiveCityMap map{44, 26, true, false};
    GameCore::Trade::Manager game(map);
    f.relations.trade = &game;
    const Simulation::Trade::CityID a{0, 1}, b{1, 2}, c{1, 3}, d{2, 4};
    for (auto city : {a, b, c, d}) game.cities.push_back({city});
    auto& units = game.players[1].units;
    auto& trader = units.emplace_back();
    trader.key = {1, 1};
    trader.SetActiveRoute(b, a, {});
    GameEffects::Effects::DiplomacyTradeRelations effect;
    Check(!effect.SupportsRemove() && effect.DiplomacySimpleEffect_Initialize(f.Parameters()) &&
          effect.bonus == 2 && !effect.penalty && !effect.per_route && !effect.only_inbound, "trade defaults");
    GameEffects::ArgumentList args;
    args.emplace_back("TradeBonus", "3.01953125");
    args.emplace_back("NoTradePenalty", "5.00390625");
    Check(effect.Initialize(f.Parameters(args)), "trade initialization");
    effect.BeforeUpdate(11);
    Check(trader.GetLastDestinationTradeCity() == a && !effect.HasTraderWaitingToRenew(1, 0) &&
          effect.Apply(f.other, 11) && effect.GetCurrentValue(other_player) == -5, "nonmatching unit type, no trade");
    trader.type_hash = 0xe2be9ece;
    Check(effect.HasTraderWaitingToRenew(1, 0) && !effect.HasTraderWaitingToRenew(1, 2) &&
          effect.Apply(f.other, 11) && !effect.GetCurrentValue(other_player), "idle trader with matching last destination");
    const auto add = [&](auto from, auto to, Id unit) {
        GameCore::Trade::Route route;
        route.Initialize(1, 1, {from.owner, unit}, from, to, 1);
        game.graph.AddPath(from, to, {1, 2});
        game.graph.AddRoute(from, to, route);
    };
    add(b, a, 1);
    add(c, a, 2);
    add(a, b, 3);
    Check(!effect.HasTraderWaitingToRenew(1, 0) && effect.Apply(f.other, 11) && effect.GetCurrentValue(other_player) == 3,
          "active trader and single bonus across directions");
    effect.per_route = true;
    Check(effect.Apply(f.other, 11) && effect.GetCurrentValue(other_player) == 9, "both directions per route");
    effect.only_inbound = true;
    Check(effect.Apply(f.other, 11) && effect.GetCurrentValue(other_player) == 6, "inbound only");
    GameCore::Trade::CityRouteInfo removed;
    game.graph.RemoveRouteByCityPair(b, a, removed);
    game.graph.RemoveRouteByCityPair(c, a, removed);
    trader.SetActiveRoute(b, d, {});
    Check(effect.Apply(f.other, 11) && !effect.GetCurrentValue(other_player), "inbound penalty requires subject trading");
    add(b, d, 1);
    Check(effect.Apply(f.other, 11) && effect.GetCurrentValue(other_player) == -5, "subject trades elsewhere");
    effect.only_inbound = false;
    Check(effect.Apply(f.other, 11) && effect.GetCurrentValue(other_player) == 3, "outbound only");
    Check(effect.Remove(f.other, 11) && !effect.GetCurrentValue(other_player), "trade removal");
}

void Grievances() {
    Game f;
    GameEffects::Effects::DiplomacyNewWarmonger direct;
    GameEffects::Effects::DiplomacyThirdPartyWarmonger others;
    Check(!direct.SupportsRemove() && !others.SupportsRemove() &&
          direct.DiplomacySimpleEffect_Initialize(f.Parameters()) && direct.lower_limit == -60 && direct.percent == 10 &&
          others.DiplomacySimpleEffect_Initialize(f.Parameters()) && others.lower_limit == -40 && others.percent == 30,
          "grievance defaults");
    GameEffects::ArgumentList args;
    args.emplace_back("LowerLimit", "-5.00390625");
    args.emplace_back("PercentOfGrievances", "25.01953125");
    args.emplace_back("PercentOfGrievancesDelta", "20.01171875");
    direct.Initialize(f.Parameters(args));
    others.Initialize(f.Parameters(args));
    direct.BeforeUpdate(2);
    others.BeforeUpdate(3);
    auto& g = f.relations;
    g.ChangeGrievanceScore(0, 1, 11, 10);
    Check(direct.Apply(f.other, 2) && direct.GetCurrentValue(other_player) == -2 &&
          others.Apply(f.other, 3) && !others.GetCurrentValue(other_player), "direct truncation and pair exclusion");
    g.ChangeGrievanceScore(0, 1, 100, 10);
    Check(direct.Apply(f.other, 2) && direct.GetCurrentValue(other_player) == -6, "direct lower cap");
    g.ChangeGrievanceScore(0, 1, -120, 10);
    Check(direct.Apply(f.other, 2) && !direct.GetCurrentValue(other_player), "negative direct ignored");
    g.ChangeGrievanceScore(2, 0, 10, 10);
    g.ChangeGrievanceScore(3, 0, -15, 10);
    g.ChangeGrievanceScore(2, 1, 40, 10);
    g.ChangeGrievanceScore(3, 1, -27, 10);
    Check(others.GetTotalGrievancesAgainst(0, 1) == 0 && others.GetTotalGrievancesAgainst(1, 0) == 13 &&
          others.Apply(f.other, 3) && others.GetCurrentValue(other_player) == -2, "signed totals floored after summing");
    f.p[0].alive_majors = {0, 1, 2};
    g.ChangeGrievanceScore(2, 1, 7, 10);
    Check(others.Apply(f.other, 3) && others.GetCurrentValue(other_player) == -6, "third party cap from living majors");
    g.ChangeGrievanceScore(2, 0, 100, 10);
    Check(others.Apply(f.other, 3) && !others.GetCurrentValue(other_player), "nonnegative delta ignored");
    Check(direct.Remove(f.other, 2) && others.Remove(f.other, 3) && !f.board.trackers[1][2].IsActive() &&
          !f.board.trackers[1][3].IsActive(), "direct and third party removal");
}
} // namespace

int main() {
    try {
        Agendas();
        AgendaValues();
        LandAgendas();
        ShieldAgenda();
        Labels();
        Base();
        FactoryLifetime();
        Metadata();
        Simple();
        ActionPreferences();
        DiplomaticSamples();
        WarningAndBinding();
        Events();
        Incursions();
        Force();
        Governments();
        OneSided();
        ThirdParty();
        FirstImpressions();
        TradeRelations();
        Grievances();
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}

// XP2 test 0x2365e40 DiplomacyArchaeology::PushTextArguments


// XP2 test 0x23ac900 DiplomacyBrokenPledge::PushTextArguments

// XP2 test 0x2366990 DiplomacyBrokenPromise::PushTextArguments

// XP2 test 0x2366e60 DiplomacyEspionage::PushTextArguments

// XP2 test 0x2367050 DiplomacyForceIncursion::PushTextArguments

// XP2 test 0x2367300 DiplomacyGovernments::PushTextArguments

// XP2 test 0x23acae0 DiplomacyKeptPledge::PushTextArguments

// XP2 test 0x23674e0 DiplomacyKeptPromise::PushTextArguments

// XP2 test 0x23dc300 DiplomacyNewWarmonger::PushTextArguments

// XP2 test 0x23accc0 DiplomacyNoPledge::PushTextArguments

// XP2 test 0x23676c0 DiplomacyNoPromise::PushTextArguments

// XP2 test 0x23678d0 DiplomacyOneSidedTrades::PushTextArguments

// XP2 test 0x23acf50 DiplomacyRandomEffect::PushTextArguments

// XP2 test 0x2367c20 DiplomacySettledCities::PushTextArguments


// XP2 test 0x2369410 DiplomacyThirdPartyEffects::PushTextArguments

// XP2 test 0x23dc6c0 DiplomacyThirdPartyWarmonger::PushTextArguments
