#include "GameCore/Context/Globals.hpp"
#include "Simulation/Components/Context.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Utilities.hpp"
#include "GameEffects/AutoRegister.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/Factories/EffectFactory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Effects/Eras.hpp"
#include "GameEffects/Effects/ErasFixture.hpp"
#include "ConstructionFixture.hpp"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace {
using namespace Simulation;
using namespace Simulation::Eras;
using Ids = std::vector<Int>;

void check(bool ok, const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}

using Fixture = Simulation::Test::ErasFixture;

void TestScoreModifiers() {
    Fixture f;
    auto& w = f.world;
    auto& score = f.scores.current[1];
    auto players = std::make_unique<Test::ConstructionFixture>();
    auto& player = players->game.players[1];
    player.id = 1;
    players->game.player_to_index[1] = players->game.player_to_id[1] = 1;
    players->processor.players[1].valid = true;
    Modifiers::Events::Objects objects{players->cities, players->yields, {}};
    GameEffects::Instance effects{objects.pool};
    auto subject = std::make_shared<GameEffects::Objects::Player>(objects, &player, 0, 0);
    auto owner = std::make_shared<GameEffects::Objects::ModifierObject>(81);
    auto definition = std::make_shared<GameEffects::SimpleModifierDefinition>();
    auto ref = std::make_shared<Modifiers::DefinitionRef>(definition);
    GameEffects::EffectParameters params{effects, ref, owner};

    Components::Context context;
    Components::Game registry(context, {});
    registry.AddComponent(std::make_unique<Components::Component>(), "Other");
    registry.AddComponent(std::make_unique<Components::ErasComponent>(w), "GameEras");
    registry.eras_index = 1;
    GameCore::Game::Instance game;
    game.components = &registry;
    auto& active = GameCore::Context::Globals::ms_pkCurrentGame;
    auto* previous = std::exchange(active, &game);
    check(&GameCore::Game::Eras::Edit() == &w, "active game's indexed eras component");
    auto& factories = GameEffects::Registry<GameEffects::IModifierEffectFactory>::GetTypes();
    const auto count = factories.size();
    const auto verify = [&]<class Effect>(Effect fresh, Int write, Int read, auto change, auto get) {
        static_assert(sizeof(Effect) == 16 && std::is_base_of_v<GameEffects::Effects::PlayerEffect, Effect>);
        score.Reset();
        Ids deltas;
        f.scores.report = [&](Int id, Int delta) {
            check(id == 1, "only the valid player reports");
            deltas.push_back(delta);
        };
        check(fresh.Apply(&player) && deltas == Ids{0}, "value initialization clears Amount");
        using Factory = GameEffects::Factories::EffectFactory<Effect>;
        GameEffects::AutoRegister<GameEffects::IModifierEffectFactory, Factory>{};
        auto& factory = *factories.back();
        check(factory.GetTypeId() == GameCore::Utilities::MakeHash(Effect::GetTypeName()) &&
              factory.GetSupportsRemove(), "registered effect type");
        definition->arguments = {{"Amount", "-1.00390625"}};
        auto effect = factory.Create(params);
        check(effect && effect->SupportsRemove() && owner.use_count() == 2 && ref.use_count() == 2,
              "initialized product releases argument context");
        active = nullptr;
        check(!effect->Apply(subject, 1) && !effect->Remove(subject, 1) &&
              !fresh.Apply(nullptr) && !fresh.Remove(nullptr), "no game before player dereference");
        active = &game;
        check(!effect->Apply(owner, 1) && !effect->Remove(owner, 1), "non-player subject rejected");
        player.id = 64;
        check(fresh.Apply(&player) && !(w.*get)(64), "upper player bound");
        player.id = -1;
        check(fresh.Remove(&player) && !(w.*get)(-1) && deltas == Ids{0}, "negative player bound");
        player.id = 1;
        check(effect->Apply(subject, 1) && score.*Test::EraModifiers[write] == -2 && (w.*get)(1) == score.*Test::EraModifiers[read],
              "signed Q8 and native modifier slots");
        check(effect->Remove(subject, 1) && score.*Test::EraModifiers[write] == 0, "effect removal");
        definition->arguments.clear();
        check(effect->Initialize(params) && effect->Apply(subject, 2) && score.*Test::EraModifiers[write] == 0 &&
              deltas == Ids{0, -2, 2, 0}, "missing Amount resets a reused product");
        score.*Test::EraModifiers[read] = 17;
        check((w.*get)(1) == 17, "live getter");
        score.*Test::EraModifiers[write] = std::numeric_limits<Int>::max();
        (w.*change)(1, 1);
        (w.*change)(1, 0);
        check(score.*Test::EraModifiers[write] == std::numeric_limits<Int>::min() &&
              deltas == Ids{0, -2, 2, 0, 1, 0} && f.scores.GetPlayerCurrentScore(1) == 0,
              "wrapping modifier and zero report independent of points");
        f.scores.report = {};
    };
    verify(GameEffects::Effects::AdjustPlayerEraScorePerTechBoost{}, 0, 0,
           &GameCore::Game::Eras::ChangePlayerEraScorePerTechBoost,
           &GameCore::Game::Eras::GetPlayerEraScorePerTechBoost);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCivicBoost{}, 1, 1,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCivicBoost,
           &GameCore::Game::Eras::GetPlayerEraScorePerCivicBoost);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCurrentTech{}, 2, 2,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCurrentTech,
           &GameCore::Game::Eras::GetPlayerEraScorePerCurrentTech);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCurrentCivic{}, 3, 3,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCurrentCivic,
           &GameCore::Game::Eras::GetPlayerEraScorePerCurrentCivic);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCityReligionConversion{}, 4, 4,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCityReligionConversion,
           &GameCore::Game::Eras::GetPlayerEraScorePerCityReligionConversion);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerDistrictConstructed{}, 5, 5,
           &GameCore::Game::Eras::ChangePlayerEraScorePerDistrictConstructed,
           &GameCore::Game::Eras::GetPlayerEraScorePerDistrictConstructed);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCorpsKilled{}, 7, 7,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCorpsKilled,
           &GameCore::Game::Eras::GetPlayerEraScorePerCorpsKilled);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerArmyKilled{}, 8, 8,
           &GameCore::Game::Eras::ChangePlayerEraScorePerArmyKilled,
           &GameCore::Game::Eras::GetPlayerEraScorePerArmyKilled);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerTradeRouteCompleted{}, 9, 9,
           &GameCore::Game::Eras::ChangePlayerEraScorePerTradeRouteCompleted,
           &GameCore::Game::Eras::GetPlayerEraScorePerTradeRouteCompleted);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerContinentDiscovered{}, 10, 10,
           &GameCore::Game::Eras::ChangePlayerEraScorePerContinentDiscovered,
           &GameCore::Game::Eras::GetPlayerEraScorePerContinentDiscovered);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerNaturalWonderDiscovered{}, 11, 11,
           &GameCore::Game::Eras::ChangePlayerEraScorePerNaturalWonderDiscovered,
           &GameCore::Game::Eras::GetPlayerEraScorePerNaturalWonderDiscovered);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitSeaKilled{}, 12, 12,
           &GameCore::Game::Eras::ChangePlayerEraScorePerNonBarbarianUnitSeaKilled,
           &GameCore::Game::Eras::GetPlayerEraScorePerNonBarbarianUnitSeaKilled);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerScienceBuildingConstructed{}, 13, 14,
           &GameCore::Game::Eras::ChangePlayerEraScorePerScienceBuildingConstructed,
           &GameCore::Game::Eras::GetPlayerEraScorePerScienceBuildingConstructed);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerCultureBuildingConstructed{}, 14, 13,
           &GameCore::Game::Eras::ChangePlayerEraScorePerCultureBuildingConstructed,
           &GameCore::Game::Eras::GetPlayerEraScorePerCultureBuildingConstructed);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerAerodromeBuildingConstructed{}, 15, 15,
           &GameCore::Game::Eras::ChangePlayerEraScorePerAerodromeBuildingConstructed,
           &GameCore::Game::Eras::GetPlayerEraScorePerAerodromeBuildingConstructed);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerIndustrialBuildingConstructed{}, 16, 16,
           &GameCore::Game::Eras::ChangePlayerEraScorePerIndustrialBuildingConstructed,
           &GameCore::Game::Eras::GetPlayerEraScorePerIndustrialBuildingConstructed);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission{}, 17, 17,
           &GameCore::Game::Eras::ChangePlayerEraScorePerSpySuccessfulMission,
           &GameCore::Game::Eras::GetPlayerEraScorePerSpySuccessfulMission);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerArtifactExtracted{}, 18, 18,
           &GameCore::Game::Eras::ChangePlayerEraScorePerArtifactExtracted,
           &GameCore::Game::Eras::GetPlayerEraScorePerArtifactExtracted);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerGreatPersonEarned{}, 19, 19,
           &GameCore::Game::Eras::ChangePlayerEraScorePerGreatPersonEarned,
           &GameCore::Game::Eras::GetPlayerEraScorePerGreatPersonEarned);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerNonBarbarianUnitKilledByGDR{}, 20, 20,
           &GameCore::Game::Eras::ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR,
           &GameCore::Game::Eras::GetPlayerEraScorePerNonBarbarianUnitKilledByGDR);
    verify(GameEffects::Effects::AdjustPlayerEraScorePerUnitPromotionEarned{}, 21, 21,
           &GameCore::Game::Eras::ChangePlayerEraScorePerUnitPromotionEarned,
           &GameCore::Game::Eras::GetPlayerEraScorePerUnitPromotionEarned);
    check(factories.size() == count + 21, "all era score factories registered");
    score.Reset();
    definition->arguments = {{"Amount", "1.99609375"}};
    using Spy = GameEffects::Effects::AdjustPlayerEraScorePerSpySuccessfulMission;
    const auto spy_factory = std::ranges::find_if(factories, [](const auto& factory) {
        return factory->GetTypeId() == GameCore::Utilities::MakeHash(Spy::GetTypeName());
    });
    check(spy_factory != factories.end(), "registered spy dedication");
    auto spy = (*spy_factory)->Create(params);
    City city{1, 0};
    check(spy && spy->Apply(subject, 3) && score.*Test::EraModifiers[17] == 1, "positive spy dedication");
    w.OnSpySuccessfulMission(1, &city, false);
    check(spy->Remove(subject, 3) && score.*Test::EraModifiers[17] == 0 && f.scores.GetPlayerCurrentScore(1) == 1,
          "removing the modifier preserves earned score");
    factories.resize(count);
    active = previous;
}


} // namespace

int main() {
    try {
        TestScoreModifiers();
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
