#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/Diplomacy/ProposalEffects.hpp"
#include "Simulation/Diplomacy/WarContext.hpp"

#include "BehaviorTreeGame.hpp"
#include "DefinitionContext.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"

#include <memory>
#include <stdexcept>

void TestDiplomaticActionContract() {
    using namespace GameCore;
    using namespace GameCore::AI;
    using Progress = Control::Contract::ContractProgress;
    namespace def = GameCore::Definition;

    const auto check = [](bool ok, const char* message) {
        if (!ok) throw std::runtime_error(message);
    };

    Simulation::Test::DefinitionContext context;
    auto& repo = *(context.context.m_pkDefinitions = std::make_unique<def::Repository>());
    auto& actions = const_cast<def::DiplomaticActionCollection&>(repo.GetDiplomaticActionDefinitions());
    for (const char* name : {"DIPLOACTION_DENOUNCE", "DIPLOACTION_DECLARE_SURPRISE_WAR",
                             "DIPLOACTION_DECLARE_FORMAL_WAR", "DIPLOACTION_OPEN_BORDERS"}) {
        auto row = std::make_unique<def::DiplomaticAction>();
        row->SetDatabaseRowId(1 + static_cast<int>(actions.size()));
        row->SetCollectionIndex(static_cast<unsigned>(actions.size()));
        row->SetDiplomaticActionType(name);
        actions.push_back(std::move(row));
    }

    GlobalAi global;
    Simulation::Test::BehaviorTreeGame active(&global);
    global.Initialize();
    const auto denounce = global.indices.diplomacy.DIPLOACTION_DENOUNCE;
    const auto surpriseWar = global.indices.diplomacy.DIPLOACTION_DECLARE_SURPRISE_WAR;
    const auto formalWar = global.indices.diplomacy.DIPLOACTION_DECLARE_FORMAL_WAR;
    const auto openBorders = global.indices.diplomacy.DIPLOACTION_OPEN_BORDERS;
    check(denounce == DiplomaticActions{0} && surpriseWar == DiplomaticActions{1} &&
          formalWar == DiplomaticActions{2} && openBorders == DiplomaticActions{3},
          "diplomatic contract test indices");

    auto& game = context.game;
    auto setupPlayer = [&](int id) -> Player::Instance& {
        context.config.slots[id].level = Simulation::Initialization::major;
        context.config.slots[id].SetAsAI();
        game.turn_state(id).valid = true;
        game.turn_state(id).alive = true;
        game.turn_state(id).major = true;
        game.player_to_index[id] = id;
        auto& p = game.players[id];
        p.id = id;
        p.game = &game;
        p.ever_alive = true;
        return p;
    };
    auto& owner = setupPlayer(0);
    auto& enemy = setupPlayer(1);
    game.lists.majors = game.lists.alive = game.lists.ever_alive = {0, 1};

    Control::Manager control;
    control.players = game.player_view.storage;
    control.initialized = true;
    owner.ai_control = &control;

    Diplomatic ownerDiplo;
    Diplomatic enemyDiplo;
    owner.m_pkDiplomaticAi = &ownerDiplo;
    enemy.m_pkDiplomaticAi = &enemyDiplo;
    ownerDiplo.Initialize(&owner);
    enemyDiplo.Initialize(&enemy);

    // Wire Diplomacy, DiplomaticRelations, and WarContext for Update tests.
    Game::DiplomaticRelations relations(2);
    Simulation::Deals::Context dealCtx{};
    Simulation::Deals::Treaties treaties{relations};
    dealCtx.treaties = &treaties;
    dealCtx.turn = 20;
    Player::Treasury treasuries[2]{Player::Treasury{0}, Player::Treasury{1}};
    Simulation::TreasuryInputs goldInputs[2]{};
    Player::Resources resources[2]{Player::Resources{&owner}, Player::Resources{&enemy}};
    for (int id : {0, 1}) {
        auto [it, _] = dealCtx.players.emplace(
            id, Simulation::Deals::Player{treasuries[id], goldInputs[id], resources[id]});
        it->second.valid = true;
        it->second.alive = true;
        it->second.major = true;
        it->second.team = id;
    }
    Diplomacy::Manager sessions;
    Simulation::Diplomacy::WarContext warCtx{dealCtx};
    warCtx.earliest_major_turn = 0;
    warCtx.Bind(sessions);

    auto setAtWar = [&](bool war) {
        relations.war_types.at(relations.index(0, 1)) = war ? static_cast<int>(Simulation::Diplomacy::War::surprise) : -1;
    };

    Player::Diplomacy ownerDiplomacy;
    ownerDiplomacy.player = 0;
    ownerDiplomacy.manager = &sessions;
    ownerDiplomacy.met[1] = true;
    relations.players[0] = &ownerDiplomacy;
    Player::Diplomacy enemyDiplomacy;
    enemyDiplomacy.player = 1;
    enemyDiplomacy.manager = &sessions;
    enemyDiplomacy.met[0] = true;
    relations.players[1] = &enemyDiplomacy;
    relations.SetHasMet(0, 1, 1);

    Simulation::Contact::Manager contacts{game, relations, sessions, 0};
    Simulation::Diplomacy::ProposalEffects proposals{warCtx};
    Simulation::Diplomacy::DiplomacyState diploState{contacts, proposals};
    game.player_lifecycle.diplomacy = &diploState;

    // 1. Validate & Initialize
    {
        auto raw = std::make_unique<Control::DiplomaticActionContract>();
        auto handle = raw->Initialize(PlayerTypes{0}, PlayerTypes{-1}, denounce, 7u, 11);
        auto* c = raw.release();
        check(handle.get() == c && c->GetPlayer() == PlayerTypes{0} && c->GetOwner() == 7u &&
              c->GetPriority() == 11, "Initialize populates base contract fields and returns handle");
        check(!c->Validate(ownerDiplo), "Validate rejects sentinel enemy -1");
        check(!c->Update(ownerDiplo), "Update returns false for sentinel enemy -1");

        c->Initialize(PlayerTypes{0}, PlayerTypes{0}, denounce, 7u, 11);
        check(!c->Validate(ownerDiplo), "Validate rejects self-targeting enemy");

        c->Initialize(PlayerTypes{0}, PlayerTypes{1}, denounce, 7u, 11);
        check(c->Validate(ownerDiplo), "Validate accepts distinct valid enemy");
    }

    // 2. Execute updates desirability (including surprise war fanout) and ignores action -1.
    {
        ownerDiplo.EditDiploActionEvaluators()[1].Initialize(PlayerTypes{0}, PlayerTypes{1});
        auto raw = std::make_unique<Control::DiplomaticActionContract>();
        auto handle = raw->Initialize(PlayerTypes{0}, PlayerTypes{1}, surpriseWar, 1u, 5);
        auto* c = raw.release();
        c->SetPresentValue(FixedPoint{25});
        check(c->Execute(ownerDiplo), "Execute returns true");
        check(ownerDiplo.GetDiploActionEvaluators()[1].Desirability(surpriseWar, nullptr, nullptr, DealDirection{0}) ==
                  FixedPoint{25} &&
              ownerDiplo.GetDiploActionEvaluators()[1].Desirability(formalWar, nullptr, nullptr, DealDirection{0}) ==
                  FixedPoint{25} &&
              ownerDiplo.GetDiploActionEvaluators()[1].Desirability(denounce, nullptr, nullptr, DealDirection{0}) ==
                  FixedPoint{0},
              "Execute forwards present value to diplomatic action desirability including war fanout");

        c->Initialize(PlayerTypes{0}, PlayerTypes{1}, DiplomaticActions{-1}, 1u, 5);
        c->SetPresentValue(FixedPoint{99});
        check(c->Execute(ownerDiplo), "Execute with sentinel action -1 is a no-op returning true");
        check(ownerDiplo.GetDiploActionEvaluators()[1].Desirability(denounce, nullptr, nullptr, DealDirection{0}) ==
                  FixedPoint{0},
              "sentinel action -1 leaves desirability untouched");
    }

    // 3. Update for DENOUNCE
    auto makeContract = [&](DiplomaticActions act) {
        auto raw = std::make_unique<Control::DiplomaticActionContract>();
        auto h = raw->Initialize(PlayerTypes{0}, PlayerTypes{1}, act, 2u, 3);
        raw.release();
        return h;
    };

    // Active when not denounced, not at war, and not wanting to befriend.
    {
        auto h = makeContract(denounce);
        check(h->Update(ownerDiplo) && h->GetProgress() != Progress::CP_COMPLETED &&
              h->GetProgress() != Progress::CP_FAILED, "denounce stays active before denouncement or war");
    }
    // Completes when denounced.
    {
        ownerDiplomacy.denounced_turn[1] = 15;
        auto h = makeContract(denounce);
        check(h->Update(ownerDiplo) && h->GetProgress() == Progress::CP_COMPLETED,
              "denounce contract completes once enemy is denounced");
        ownerDiplomacy.denounced_turn[1] = -1;
    }
    // Completes when already at war.
    {
        setAtWar(true);
        auto h = makeContract(denounce);
        check(h->Update(ownerDiplo) && h->GetProgress() == Progress::CP_COMPLETED,
              "denounce contract completes once at war");
        setAtWar(false);
    }

    // 4. Update for DECLARE_SURPRISE_WAR
    // Active when not at war, CanDeclareWarOn is true, and not wanting to befriend.
    {
        auto h = makeContract(surpriseWar);
        check(h->Update(ownerDiplo) && h->GetProgress() != Progress::CP_COMPLETED &&
              h->GetProgress() != Progress::CP_FAILED, "surprise war stays active when war is declarable");
    }
    // Completes when at war.
    {
        setAtWar(true);
        auto h = makeContract(surpriseWar);
        check(h->Update(ownerDiplo) && h->GetProgress() == Progress::CP_COMPLETED,
              "surprise war contract completes once at war");
        setAtWar(false);
    }
    // Fails when CanDeclareWarOn returns false (e.g. earliest major turn not reached).
    {
        warCtx.earliest_major_turn = 100;
        auto h = makeContract(surpriseWar);
        check(h->Update(ownerDiplo) && h->GetProgress() == Progress::CP_FAILED,
              "surprise war contract fails when war cannot be declared");
        warCtx.earliest_major_turn = 0;
    }

    // 5. WantsToBefriend fails both DENOUNCE and DECLARE_SURPRISE_WAR, but leaves other actions active.
    {
        enemyDiplo.AdjustDiplomaticScore(FixedPoint{25}, PlayerTypes{0}, DiplomaticVisibilityTypes{0});
        ownerDiplo.AnalyzeDiplomaticPartners();
        check(ownerDiplo.WantsToBefriend(PlayerTypes{1}), "owner wants to befriend enemy");

        auto hDenounce = makeContract(denounce);
        check(hDenounce->Update(ownerDiplo) && hDenounce->GetProgress() == Progress::CP_FAILED,
              "denounce contract fails when AI wants to befriend target");

        auto hWar = makeContract(surpriseWar);
        check(hWar->Update(ownerDiplo) && hWar->GetProgress() == Progress::CP_FAILED,
              "surprise war contract fails when AI wants to befriend target");

        auto hOther = makeContract(openBorders);
        check(hOther->Update(ownerDiplo) && hOther->GetProgress() != Progress::CP_COMPLETED &&
              hOther->GetProgress() != Progress::CP_FAILED,
              "non-hostile action contract stays active regardless of friendship preference");
    }

    game.player_lifecycle.diplomacy = nullptr;

    ownerDiplo.Uninitialize();
    enemyDiplo.Uninitialize();
    global.Uninitialize();
}
