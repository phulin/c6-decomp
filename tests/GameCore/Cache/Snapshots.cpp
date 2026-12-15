#include "GameCore/Cache/Player/EventStream/PlayerEntry.hpp"
#include "GameCore/Cache/Player/InstanceValues.hpp"
#include "GameCore/Cache/PlayerResources/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerTechs/EventStream/Entry.hpp"
#include "GameCore/Messages/CityOperation.hpp"
#include "GameCore/Cache/AiGrandStrategic/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerDiplomacy/EventStream/Entry.hpp"
#include "GameCore/Cache/PlayerGovernors/EventStream/Entry.hpp"

#include <stdexcept>
#include <string>
#include <utility>

namespace {
using namespace GameCore::Cache;
using GameCore::PlayerTypes;

void check(bool value, const char* message) {
    if (!value) throw std::runtime_error(message);
}

struct Diplomacy : Player::Diplomacy {
    using Player::Diplomacy::Diplomacy;
    using Player::Diplomacy::m_kValues;
    using Player::Diplomacy::m_iSpyMissionIndex;
};

void diplomacy() {
    Diplomacy cache(nullptr);
    AI::Diplomatic relations(nullptr);
    PlayerDiplomacy::EventStream::Entry event;
    event.m_ePlayer = PlayerTypes{5};
    auto& fields = event.m_kValues;
    check(fields.m_sAlliancePointTooltips[0].empty() && fields.m_sAlliancePointTooltips[63].empty(),
          "default alliance tooltips");
    fields = {};
    auto& ai = event.m_kAIValues.m_kVariants;
    for (int i = 0; i < 64; ++i) {
        fields.m_bAtWarWith[i] = i % 2;
        fields.m_iMetTurn[i] = i * 3;
        fields.m_sAlliancePointTooltips[i] = std::string(80, 'x') + std::to_string(i);
        fields.m_iGrievances[i] = 31 - i;
        ai.m_iDiplomaticStateIndex[i] = i;
        ai.m_iDiplomaticScore[i] = -i;
        ai.m_iKnownThreat[i] = GameCore::AI::DiplomaticThreat{i % 3};
        ai.m_iKnownTrust[i] = GameCore::AI::DiplomaticTrust{i % 4};
    }
    fields.m_iSpyCapacity = 7;
    auto copy = event;
    auto moved = std::move(copy);
    check(moved.m_ePlayer == PlayerTypes{5}, "diplomacy event owner");
    cache.m_iSpyMissionIndex = 13;
    cache.Update(moved, true);
    relations.Update(moved, false);
    moved.m_kValues = {};
    moved.m_kAIValues = {};
    cache.Uninitialize();
    relations.Uninitialize();
    check(cache.GetSpyCapacity() == 7 && cache.m_iSpyMissionIndex == 13, "spy capacity and cursor");
    for (int i = 0; i < 64; ++i) {
        const PlayerTypes player{i};
        check(cache.m_kValues.m_bAtWarWith[i] == (i % 2 != 0)
              && cache.m_kValues.m_iMetTurn[i] == i * 3
              && cache.m_kValues.m_sAlliancePointTooltips[i] == fields.m_sAlliancePointTooltips[i]
              && cache.m_kValues.m_iGrievances[i] == 31 - i, "diplomacy snapshot ownership");
        check(relations.GetDiplomaticStateIndex(player) == i && relations.GetDiplomaticScore(player) == -i
              && relations.GetThreatFrom(player) == ai.m_iKnownThreat[i]
              && relations.GetTrustFrom(player) == ai.m_iKnownTrust[i], "diplomatic arrays");
    }
    cache.Update(moved, false);
    relations.Update(moved, true);
    check(cache.GetSpyCapacity() == 0 && cache.m_kValues.m_sAlliancePointTooltips[63].empty()
          && relations.GetDiplomaticScore(PlayerTypes{63}) == 0, "replace diplomacy snapshots");
}

void governors() {
    Player::Governors cache(nullptr);
    PlayerGovernors::EventStream::Entry event;
    event.m_ePlayer = PlayerTypes{4};
    auto& values = event.m_kValues;
    check(values.m_aPlayerGovernors.empty(), "default governor list");
    values.m_iGovernorPoints = 9;
    values.m_iGovernorPointsSpent = 5;
    values.m_iBaseTurnsToEstablish = 3;
    values.m_bCanAppoint = true;
    values.m_bCanPromote = true;
    Governor::Instance first;
    check(first.GetAssignedCityID().GetType() == 2 && first.GetAssignedCityID().IsInvalid()
          && std::string(first.GetName()).empty(), "default governor city and name");
    first.m_kConstants = {27, GameCore::GovernorTypes{1}, PlayerTypes{2}};
    const std::string name(120, 'g');
    first.m_kVariants = {51, GameCore::GovernorTypes{6}, name, GameCore::Player::CityID(PlayerTypes{3}, 104),
                         PlayerTypes{4}, 2, -7, false, true, true, 4, 9};
    first.m_abHasPromotion.push_back(true);
    first.m_abHasPromotion.push_back(false);
    auto second = first;
    second.m_kVariants.m_iGovernorID = 52;
    Governor::Instance target;
    target = first;
    target = std::move(second);
    check(second.m_abHasPromotion.size() == 0 && target.m_abHasPromotion.size() == 2,
          "move promotion storage over existing block");
    values.m_aPlayerGovernors.push_back(first);
    values.m_aPlayerGovernors.push_back(std::move(target));
    auto copy = event;
    auto moved = std::move(copy);
    check(moved.m_ePlayer == PlayerTypes{4}, "governor event owner");
    cache.Update(moved);
    moved.m_kValues.m_aPlayerGovernors.clear();
    eastl::vector<const Governor::Instance*> list{&first};
    check(cache.GetGovernorList(&list) && list.size() == 3 && list[0] == &first
          && list[1]->GetID() == 51 && list[2]->GetID() == 52, "append owned governors in order");
    const auto& record = *list[1];
    check(record.m_kConstants.m_id == 27 && record.m_kConstants.m_eOriginalOwner == PlayerTypes{2}
          && record.GetType() == GameCore::GovernorTypes{6} && record.GetOwner() == PlayerTypes{4}
          && record.GetName() == name && record.GetAssignedCityID().GetID() == 104
          && int(record.GetAssignedCityID().GetOwner()) == 3, "governor identity");
    check(record.GetTurnsOnSite() == 2 && record.GetIdentityPressure() == -7 && !record.IsEstablished()
          && record.IsGovernCityState() && record.CanAssignToMajorCiv() && record.GetTurnsToEstablish() == 4
          && record.GetNeutralizedTurns() == 9 && record.m_abHasPromotion[0] && !record.m_abHasPromotion[1],
          "governor assignment and promotions");
    check(cache.GetGovernorPoints() == 9 && cache.GetGovernorPointsSpent() == 5
          && cache.GetBaseTurnsUntilEstablished() == 3 && cache.CanAppoint() && cache.CanPromote(), "governor points");
    list.clear();
    cache.Uninitialize();
    check(!cache.GetGovernorList(&list) && cache.GetGovernorPoints() == 0 && cache.GetGovernorPointsSpent() == 0
          && cache.GetBaseTurnsUntilEstablished() == -1 && !cache.CanAppoint() && !cache.CanPromote(),
          "clear governors");
    list.push_back(&first);
    check(cache.GetGovernorList(&list) && list.size() == 1, "result depends on final list size");
}

void strategy() {
    AI::GrandStrategic cache(nullptr);
    AiGrandStrategic::EventStream::Entry event;
    event.m_ePlayer = PlayerTypes{1};
    auto& fields = event.m_kValues.m_kVariants;
    GameCore::AI::SettleScoreInformation score;
    check(score.Score.raw == 0 && !score.Title.size(), "default settlement score");
    score.PlotIndex = 114;
    score.Score.raw = -12345;
    score.IsGoodReason.push_back(true);
    score.Title.push_back(std::string(100, 'a'));
    score.Title.push_back(score.Title[0]);
    score.Explanation.push_back("water");
    auto movedScore = std::move(score);
    fields.BestSettlingScores.push_back(movedScore);
    fields.BestSettlingSpots.push_back(114);
    fields.BestTechsToResearch.push_back(0xf1234567u);
    fields.BestTechScores.push_back(-32);
    fields.BestCivicsToResearch.push_back(0x80000000u);
    fields.BestCivicsScores.push_back(652);
    auto copy = event;
    auto moved = std::move(copy);
    cache.Update(moved, true);
    moved.m_kValues = {};
    cache.Update(PlayerDiplomacy::EventStream::Entry{}, false);
    cache.Uninitialize();
    const auto& scores = cache.GetRecommendedSettlingScores();
    check(scores.size() == 1 && scores[0].PlotIndex == 114 && scores[0].Score.raw == -12345
          && scores[0].IsGoodReason[0] && scores[0].Title[1] == std::string(100, 'a')
          && scores[0].Explanation[0] == "water", "nested settlement record");
    check(cache.GetRecommendedSettlingSpots()[0] == 114 && cache.GetRecommendedTechs()[0] == 0xf1234567u
          && cache.GetRecommendedTechScores()[0] == -32 && cache.GetRecommendedCivics()[0] == 0x80000000u
          && cache.GetRecommendedCivicScores()[0] == 652, "passive recommendation arrays");
    cache.Update(moved, false);
    check(scores.size() == 0 && !cache.GetRecommendedCivics().size(), "replace recommendation arrays");
}

void player_snapshot() {
    Player::Instance cache(PlayerTypes{5});
    Player::Instance invalid(PlayerTypes{-2});
    check(cache.IsInitialized() && !invalid.IsInitialized() && cache.GetID() == PlayerTypes{5}
          && !cache.WasEverAlive() && !cache.IsAlive() && !cache.IsAI() && !cache.IsHuman()
          && cache.GetTeam() == GameCore::TeamTypes{-1}
          && cache.GetCivilization() == GameCore::CivilizationTypes{-1}, "player constants and defaults");
    const auto id = cache.GetComponentID();
    check(int(id.GetOwner()) == 5 && id.GetID() == 0 && id.GetType() == 18, "player component");
    check(cache.GetProperties().empty() && !cache.GetAgendas().size()
          && !cache.GetAgendaVisibilities().size(), "empty parent collections");
    check(&cache.GetCities() == &cache.EditCities()
          && &cache.GetDistricts() == &cache.EditDistricts()
          && &cache.GetTechs() == &cache.EditTechs()
          && &cache.GetUnits() == &cache.EditUnits()
          && &cache.GetCulture() == &cache.EditCulture()
          && &cache.GetDiplomacy() == &cache.EditDiplomacy()
          && &cache.GetReligion() == &cache.EditReligion()
          && &cache.GetResources() == &cache.EditResources()
          && &cache.GetTrade() == &cache.EditTrade()
          && &cache.GetTreasury() == &cache.EditTreasury()
          && &cache.GetWMDs() == &cache.EditWMDs()
          && &cache.GetImprovements() == &cache.EditImprovements()
          && &cache.GetStats() == &cache.EditStats()
          && &cache.GetGreatPeoplePoints() == &cache.EditGreatPeoplePoints()
          && &cache.GetInfluence() == &cache.EditInfluence()
          && &cache.GetDiplomaticAI() == &cache.EditDiplomaticAI()
          && &cache.GetGrandStrategicAI() == &cache.EditGrandStrategicAI()
          && &cache.GetInfluenceMap() == &cache.EditInfluenceMap()
          && &cache.GetGovernors() == &cache.EditGovernors()
          && &cache.GetCities() != &invalid.GetCities(), "owned player child references");

    Player::EventStream::PlayerEntry event;
    event.m_kVariants = {};
    event.m_ePlayer = PlayerTypes{9};
    auto& fields = event.m_kVariants;
    fields.m_iScore = -73;
    fields.m_eEra = GameCore::EraTypes{3};
    fields.m_bIsAlive = fields.m_bIsMajor = fields.m_bIsHuman = true;
    fields.m_bIsTurnActive = fields.m_bNeedsTurnActiveUpdate = true;
    fields.m_bIsSimultaneousTurns = true;
    fields.m_aeAgendas.push_back(GameCore::AgendaTypes{6});
    fields.m_aeAgendaVisibilities.push_back(GameCore::DiplomaticVisibilityTypes{2});
    const std::string name(150, 'a');
    event.m_kProperties[2].Set(name.c_str());
    event.m_kProperties[5].Set(std::int64_t{-5000000000});
    auto& nested = event.m_kProperties[7];
    nested.type = 10;
    nested.flags = 0x04000000;
    nested.entries = std::make_shared<Data::TypedVariantMap>();
    (*nested.entries)[11].Set(17);
    {
        auto copy = event;
        auto moved = std::move(copy);
        check(moved.m_ePlayer == PlayerTypes{9} && moved.m_kVariants.m_aeAgendas.size() == 1,
              "move populated player event");
        cache.Update(moved, false);
        moved.m_kVariants.m_aeAgendas.clear();
        moved.m_kProperties.clear();
    }
    nested.entries->clear();
    check(cache.GetID() == PlayerTypes{5} && !cache.WasEverAlive() && cache.IsAlive()
          && cache.IsMajor() && !cache.IsMinor() && cache.IsHuman() && !cache.IsAI() && !cache.IsFreeCities()
          && cache.IsTurnActive() && cache.NeedsTurnActiveUpdate() && cache.IsSimultaneousTurns()
          && cache.GetScore() == -73 && cache.GetEra() == GameCore::EraTypes{3}, "event variant fields");
    check(cache.GetAgendas().size() == 1 && cache.GetAgendas()[0] == GameCore::AgendaTypes{6}
          && cache.GetAgendaVisibilities().size() == 1
          && cache.GetAgendaVisibilities()[0] == GameCore::DiplomaticVisibilityTypes{2}
          && cache.GetProperties().at(2).AsString() == name
          && std::int64_t(cache.GetProperties().at(5)) == -5000000000
          && cache.GetProperties().at(7).AsMap()->at(11).AsInt() == 17, "owned event data");

    PlayerTechs::EventStream::Entry research;
    research.m_ePlayer = PlayerTypes{5};
    auto& tech = research.m_kValues;
    tech.m_kResearchQueue.push_back(GameCore::TechTypes{8});
    tech.m_kVariants.m_eCurrentResearch = GameCore::TechTypes{8};
    tech.m_kVariants.m_iTurnsLeft = 12;
    tech.m_abHasTech.push_back(true);
    tech.m_abTechRevealed.push_back(false);
    tech.m_abBoostTriggered.push_back(true);
    tech.m_abCanTriggerBoost.push_back(false);
    tech.m_axResearchProgress.push_back(FixedPointT<8>::FromRaw(255));
    tech.m_ScienceYield = ::GameAttribute(true, FixedPointT<8>::FromRaw(777), {});
    research.m_TurnsLeftForTech.push_back(14);
    cache.EditTechs().Update(research, true);
    tech.m_kResearchQueue.clear();
    research.m_TurnsLeftForTech.clear();
    const auto& snapshot = cache.GetTechs();
    const GameCore::TechTypes first{0};
    check(snapshot.HasTech(first) && !snapshot.IsTechRevealed(first)
          && snapshot.HasBoostBeenTriggered(first) && !snapshot.CanTriggerBoost(first)
          && snapshot.GetScienceYield().raw == 777 && snapshot.GetResearchProgress(first).raw == 255
          && snapshot.GetTurnsLeft(first) == 14, "research snapshot");
    for (const GameCore::TechTypes missing : {GameCore::TechTypes{-1}, GameCore::TechTypes{1}}) {
        check(!snapshot.HasTech(missing) && !snapshot.IsTechRevealed(missing)
              && !snapshot.HasBoostBeenTriggered(missing) && !snapshot.CanTriggerBoost(missing)
              && snapshot.GetResearchProgress(missing).raw == -256 && snapshot.GetTurnsLeft(missing) == -1,
              "research snapshot bounds");
    }

    PlayerResources::EventStream::Entry resources;
    const GameCore::ResourceTypes iron{2};
    resources.m_kValues.m_aCityResourceAllocation.push_back({7, iron});
    resources.m_kValues.m_aiResources.push_back(3);
    cache.EditResources().Update(resources, false);
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> cities;
    cache.GetResources().GetResourceAllocationCities(iron, cities);
    PlayerGovernors::EventStream::Entry governors{};
    governors.m_kValues.m_iGovernorPoints = 5;
    cache.EditGovernors().Update(governors);
    PlayerDiplomacy::EventStream::Entry diplomacy{};
    diplomacy.m_kValues.m_sAlliancePointTooltips[63] = name;
    diplomacy.m_kValues.m_iSpyCapacity = 8;
    cache.EditDiplomacy().Update(diplomacy, true);

    event.m_kVariants = {};
    fields.m_bIsMinor = fields.m_bIsFreeCities = true;
    event.m_kProperties.clear();
    event.m_kProperties[42].Set(8);
    cache.Update(event, true);
    check(cache.IsMinor() && cache.IsFreeCities() && !cache.IsMajor() && !cache.IsTurnActive()
          && !cache.GetAgendas().size() && !cache.GetAgendaVisibilities().size()
          && cache.GetProperties().size() == 1 && cache.GetProperties().at(42).AsInt() == 8,
          "replace event data");
    check(cities.size() == 1 && cities[0] == 7 && cache.GetGovernors().GetGovernorPoints() == 5
          && cache.GetTechs().GetResearchQueue().size() == 1
          && cache.GetTechs().GetResearchQueue()[0] == GameCore::TechTypes{8}, "independent child events");
    const auto* treasury = &cache.GetTreasury();
    cache.Uninitialize();
    cache.Uninitialize();
    cache.GetResources().GetResourceAllocationCities(iron, cities);
    check(cache.IsInitialized() && cache.IsMinor() && cache.GetProperties().size() == 1
          && &cache.GetTreasury() == treasury && cities.size() == 0
          && !cache.GetTechs().GetResearchQueue().size() && cache.GetTechs().GetTurnsLeft() == 12
          && cache.GetTechs().GetResearchingTech() == GameCore::TechTypes{8}
          && cache.GetGovernors().GetGovernorPoints() == 0 && cache.GetDiplomacy().GetSpyCapacity() == 8,
          "selective child reset preserves parent and passive values");
    cache.EditResources().Update(resources, true);
    cache.GetResources().GetResourceAllocationCities(iron, cities);
    check(cities.size() == 1 && cities[0] == 7, "reuse children before destruction");
}
} // namespace

int main() {
    player_snapshot();
    diplomacy();
    governors();
    strategy();
}
