#include "Simulation/CityTransfer/Player.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Building_YieldChange.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/AI/VictorySupportFunctions.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Message/Functions.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::AI {

namespace {

const Game::DiplomaticRelations* victoryRelations(const Player::Instance& player) {
    if (!player.game) return nullptr;
    const auto& game = *player.game;
    const auto* state = game.player_lifecycle.diplomacy;
    return state ? &state->contacts.relations :
        game.components ? Game::DiplomaticRelations::Get(*game.components) : nullptr;
}

const Game::Religion* victoryReligion(const Player::Instance& player) {
    if (const auto* upkeep = player.active_upkeep(); upkeep && upkeep->faith) return &upkeep->faith->game;
    return player.roster ? &player.roster->player.world.cities.religions : nullptr;
}

const Player::Scoring* victoryScoring(const Player::Instance& player) {
    const auto* upkeep = player.active_upkeep();
    return upkeep ? upkeep->scoring : nullptr;
}

int victoryCutoff(int count, float proportion) {
    const float rounded = float(count) * proportion + 0.5f;
    // CVTTSS2SI returns the indefinite integer on overflow.
    return rounded >= 2147483648.f || rounded < -2147483648.f ? INT32_MIN : int(rounded);
}

} // namespace

// Linux XP2 RVA 0x21018a0
VictorySupportFunctions::~VictorySupportFunctions() = default;

// Linux XP2 RVA 0x21d9db0
bool VictorySupportFunctions::MeetsCondition(unsigned int conditionHash, const GameCore::Player::Instance & player, int threshold, const char * stringVal) {
    auto found = m_victoryConditionFunctions.find(conditionHash);
    return found != m_victoryConditionFunctions.end() && found->second(player, threshold, stringVal);
}

// Linux XP2 RVA 0x21d9ee0
VictorySupportFunctions::VictorySupportFunctions() = default;

// Linux XP2 RVA 0x21d9f10
void VictorySupportFunctions::Initialize() {
    const auto add = [this](const char* name, auto method) {
        m_victoryConditionFunctions[Utilities::MakeHash(name)] = Message::Slot(this, method);
    };
    m_victoryConditionFunctions[Utilities::MakeHash("Good Faith City")] =
        // Linux XP2 RVA 0x21dc250
        [this](const Player::Instance& player, int threshold, const char*) {
            return GoodYieldCity(player, threshold, YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_FAITH")});
        };
    add("Founded Religion", &VictorySupportFunctions::FoundedReligion);
    add("Unconverted Cities", &VictorySupportFunctions::UnconvertedCities);
    m_victoryConditionFunctions[Utilities::MakeHash("Good Culture City")] =
        // Linux XP2 RVA 0x21dc350
        [this](const Player::Instance& player, int threshold, const char*) {
            return GoodYieldCity(player, threshold, YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_CULTURE")});
        };
    m_victoryConditionFunctions[Utilities::MakeHash("Good Culture")] =
        // Linux XP2 RVA 0x21dc450
        [this](const Player::Instance& player, int threshold, const char*) {
            return GoodYieldEmpire(player, threshold, YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_CULTURE")});
        };
    m_victoryConditionFunctions[Utilities::MakeHash("Has Great Writer")] =
        // Linux XP2 RVA 0x21dc550
        [this](const Player::Instance& player, int threshold, const char*) {
            return HasGreatPerson(player, threshold, Definitions::GetGreatPersonClassDefinitions().Find(
                Utilities::MakeHash("GREAT_PERSON_CLASS_WRITER")));
        };
    m_victoryConditionFunctions[Utilities::MakeHash("Has Great Artist")] =
        // Linux XP2 RVA 0x21dc680
        [this](const Player::Instance& player, int threshold, const char*) {
            return HasGreatPerson(player, threshold, Definitions::GetGreatPersonClassDefinitions().Find(
                Utilities::MakeHash("GREAT_PERSON_CLASS_ARTIST")));
        };
    m_victoryConditionFunctions[Utilities::MakeHash("Has Great Musician")] =
        // Linux XP2 RVA 0x21dc7b0
        [this](const Player::Instance& player, int threshold, const char*) {
            return HasGreatPerson(player, threshold, Definitions::GetGreatPersonClassDefinitions().Find(
                Utilities::MakeHash("GREAT_PERSON_CLASS_MUSICIAN")));
        };
    add("Has Great Works", &VictorySupportFunctions::HasGreatWorks);
    add("Tourists Taken", &VictorySupportFunctions::TouristsTaken);
    add("Has Taken Capital", &VictorySupportFunctions::HasTakenCapital);
    add("Has Opponents", &VictorySupportFunctions::HasOpponents);
    add("Leads Military", &VictorySupportFunctions::AheadInMilitary);
    add("Leads Score", &VictorySupportFunctions::AheadInScore);
    add("Next Lower Score", &VictorySupportFunctions::LeadsNextPlaceInScore);
    m_victoryConditionFunctions[Utilities::MakeHash("Good Tech City")] =
        // Linux XP2 RVA 0x21dc8e0
        [this](const Player::Instance& player, int threshold, const char*) {
            return GoodYieldCity(player, threshold, YieldTypes{Definitions::GetYieldDefinitions().FindIndex("YIELD_SCIENCE")});
        };
    // Linux XP2 RVA 0x21dc9e0 0x21dcaf0 0x21dcc00 0x21dcd10 0x21dce20 0x21dcf30 0x21dd040 0x21dd150
    const auto era = [this](const char* name, const char* type) {
        m_victoryConditionFunctions[Utilities::MakeHash(name)] =
            [this, type](const Player::Instance& player, int threshold, const char*) {
                return IsInEra(player, threshold, Utilities::MakeHash(type));
            };
    };
    era("Is Ancient", "ERA_ANCIENT");
    era("Is Classical", "ERA_CLASSICAL");
    era("Is Medieval", "ERA_MEDIEVAL");
    era("Is Renaissance", "ERA_RENAISSANCE");
    era("Is Industrial", "ERA_INDUSTRIAL");
    era("Is Modern", "ERA_MODERN");
    era("Is Atomic", "ERA_ATOMIC");
    era("Is Information", "ERA_INFORMATION");
    add("Has Science Wonders", &VictorySupportFunctions::HasScientificWonder);
    add("Has Tech Lead", &VictorySupportFunctions::HasTechLead);
    add("Finished Space Project", &VictorySupportFunctions::FinishedSpaceProject);
    add("Lags Military", &VictorySupportFunctions::BehindInMilitary);
    // XP2 binds these three names to HasTakenCapital too (same GOT entry at 0x3b16608).
    add("Has Diplomatic Victory Points", &VictorySupportFunctions::HasTakenCapital);
    add("Leads Diplomatic Victory Points", &VictorySupportFunctions::HasTakenCapital);
    add("Percentage Diplomatic Victory Points", &VictorySupportFunctions::HasTakenCapital);
    add("Has Agenda", &VictorySupportFunctions::HasAgenda);
    add("Has Settle Spot", &VictorySupportFunctions::CanSeeSettleSpot);
    add("Fewer Cities", &VictorySupportFunctions::FewCities);
    add("Cities Under Threat", &VictorySupportFunctions::FewCityUnderThreat);
    add("Major Civ Wars", &VictorySupportFunctions::FewMajorWars);
    add("Is In Dark Age", &VictorySupportFunctions::IsInDarkAge);
    add("Call Lua Function", &VictorySupportFunctions::CallLuaFunction);
    add("Is On Island", &VictorySupportFunctions::IsOnIsland);
    add("Cannot Found Religion", &VictorySupportFunctions::CannotFoundReligion);
    add("Handicap at or below", &VictorySupportFunctions::HandicapBelow);
    add("Religion Destroyed", &VictorySupportFunctions::ReligionDestroyed);
    add("Is Not Major", &VictorySupportFunctions::IsNotMajorCiv);
}

// Linux XP2 RVA 0x21daab0
bool VictorySupportFunctions::FoundedReligion(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* faith = player.GetReligion();
    const auto* game = victoryReligion(player);
    return faith && game && faith->HasCreatedReligion(*game);
}

// Linux XP2 RVA 0x21daad0
bool VictorySupportFunctions::UnconvertedCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    if (!player.external_targets) return false;
    int count = 0;
    for (const auto& city : player.GetTargets().GetKnowledgeBase().GetKnownCities())
        if (int(city.GetReligion()) <= 0) ++count;
    return count >= threshold;
}

// Linux XP2 RVA 0x21dac90
bool VictorySupportFunctions::HasGreatWorks(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* collection = civicRules(player).works;
    int count = 0;
    if (collection)
        for (const auto& work : collection->works)
            if (work.player == player.GetID()) ++count;
    return count >= threshold;
}

// Linux XP2 RVA 0x21dad10
bool VictorySupportFunctions::TouristsTaken(const Player::Instance& player, int threshold, const char*) {
    if (!player.game) return false;
    int highest = 0;
    for (int id : player.game->GetAliveMajors()) {
        if (id == player.GetID()) continue;
        const auto* other = player.game->GetPlayer(id);
        const auto* culture = other ? other->GetCulture() : nullptr;
        if (culture) highest = std::max(highest, culture->GetStaycationers());
    }
    if (highest <= 0) return false;
    const auto* culture = player.GetCulture();
    const auto* upkeep = player.active_upkeep();
    const auto* world = upkeep ? upkeep->culture_turn.tourism : nullptr;
    if (!culture || !world) return false;
    const int product = int(unsigned(highest) * unsigned(threshold));
    return culture->GetTouristsTo(*world) >= int(float(product) * 0.01f);
}

// Linux XP2 RVA 0x21dadd0
bool VictorySupportFunctions::HasTakenCapital(const GameCore::Player::Instance & player, int threshold, const char *) {
    int taken = 0;
    if (const auto* cities = player.GetCities()) {
        for (const auto& [id, city] : cities->GetList())
            if (Simulation::CityTransfer::IsOriginalCapital(city) &&
                Simulation::CityTransfer::GetOriginalOwner(city) != player.GetID()) ++taken;
    }
    return taken >= threshold;
}

// Linux XP2 RVA 0x21dae90
bool VictorySupportFunctions::HasOpponents(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* diplomacy = player.GetDiplomacy();
    const auto* relations = victoryRelations(player);
    if (!diplomacy || !relations) return false;
    int count = 0;
    for (int id : player.game->GetAliveMajorIDs()) {
        if (diplomacy->HasDenounced(id) || diplomacy->HasBeenDenouncedBy(id, *relations) ||
            relations->IsAtWar(player.GetID(), id)) ++count;
    }
    return count >= threshold;
}

// Linux XP2 RVA 0x21daf30
bool VictorySupportFunctions::AheadInMilitary(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* stats = player.GetStats();
    if (!player.game || !stats) return false;
    int rank = int(player.game->GetAliveMajorsCount());
    const auto strength = stats->GetMilitaryStrength(-1, true);
    const int cutoff = victoryCutoff(rank, float(threshold) * 0.01f);
    for (int id : player.game->GetAliveMajors()) {
        const auto* rival = player.game->players.at(id).GetStats();
        if (!rival) return false;
        if (rival->GetMilitaryStrength(-1, true) > strength && --rank <= cutoff) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21db000
bool VictorySupportFunctions::AheadInScore(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* scoring = victoryScoring(player);
    if (!player.game || !scoring) return false;
    int rank = int(player.game->GetAliveMajorsCount());
    const int turn = player.game->GetCurrentGameTurn();
    const int score = scoring->GetScore(turn);
    const int cutoff = victoryCutoff(rank, float(threshold) * 0.01f);
    for (int id : player.game->GetAliveMajors()) {
        const auto* rival = victoryScoring(player.game->players.at(id));
        if (!rival) return false;
        if (rival->GetScore(turn) > score && --rank <= cutoff) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21db0b0
bool VictorySupportFunctions::LeadsNextPlaceInScore(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* scoring = victoryScoring(player);
    if (!player.game || !scoring) return false;
    const int turn = player.game->GetCurrentGameTurn();
    const int score = scoring->GetScore(turn);
    int next = -1;
    for (int id : player.game->GetAliveMajors()) {
        const auto* rival = victoryScoring(player.game->players.at(id));
        if (!rival) return false;
        const int other = rival->GetScore(turn);
        if (other < score && (next < 0 || other >= next)) next = other;
    }
    return int(unsigned(next) + unsigned(threshold)) < score;
}

// Linux XP2 RVA 0x21db390
bool VictorySupportFunctions::HasScientificWonder(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto science = Definitions::GetYieldDefinitions().FindIndex("YIELD_SCIENCE");
    int count = 0;
    for (const auto& building : Definitions::GetBuildingDefinitions()) {
        if (!building->IsIsWonder()) continue;
        for (const auto* change : building->GetYieldChanges()) {
            if (!change || !change->GetYieldReference() ||
                int(change->GetYieldReference()->GetCollectionIndex()) != science) continue;
            if (const auto* cities = player.GetCities()) {
                for (const auto& [id, city] : cities->GetList()) {
                    if (city.GetBuildings().HasBuilding(int(building->GetCollectionIndex()))) {
                        ++count;
                        break;
                    }
                }
            }
            break;
        }
    }
    return count >= threshold;
}

// Linux XP2 RVA 0x21db520
bool VictorySupportFunctions::HasTechLead(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* stats = player.GetStats();
    if (!player.game || !stats) return false;
    const int count = int(player.game->GetAliveMajorsCount());
    const int techs = stats->GetNumTechsResearched();
    const int cutoff = victoryCutoff(count, float(threshold) * 0.01f);
    int ahead = 0;
    for (int id : player.game->GetAliveMajors()) {
        const auto* rival = player.game->players.at(id).GetStats();
        if (!rival) return false;
        if (rival->GetNumTechsResearched() > techs && ahead++ >= cutoff) return false;
    }
    return true;
}

// Linux XP2 RVA 0x21db5f0
bool VictorySupportFunctions::FinishedSpaceProject(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* stats = player.GetStats();
    int finished = 0;
    for (const auto& project : Definitions::GetProjectDefinitions()) {
        if (project->IsSpaceRace() && stats &&
            stats->projects.GetNumProjectsAdvanced(project->GetCollectionIndex()) > 0) ++finished;
    }
    return finished >= threshold;
}

// Linux XP2 RVA 0x21db680
bool VictorySupportFunctions::BehindInMilitary(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* stats = player.GetStats();
    if (!player.game || !stats) return false;
    const int count = int(player.game->GetAliveMajorsCount());
    const auto strength = stats->GetMilitaryStrength(-1, true);
    const int cutoff = victoryCutoff(count, 1.0f - float(threshold) * 0.01f);
    int rank = 1;
    for (int id : player.game->GetAliveMajors()) {
        const auto* rival = player.game->players.at(id).GetStats();
        if (!rival) return false;
        if (rival->GetMilitaryStrength(-1, true) > strength && ++rank >= cutoff) return true;
    }
    return false;
}

// Linux XP2 RVA 0x21db770
bool VictorySupportFunctions::HasAgenda(const GameCore::Player::Instance & player, int threshold, const char * agendaName) {
    const auto* agenda = agendaName ? Definitions::GetAgendaDefinitions().Find(agendaName) : nullptr;
    const int index = agenda ? static_cast<int>(agenda->GetCollectionIndex()) : -1;
    const auto& agendas = player.GetAgendas();
    return std::find(agendas.begin(), agendas.end(), index) != agendas.end();
}

// Linux XP2 RVA 0x21db7f0
bool VictorySupportFunctions::CanSeeSettleSpot(const GameCore::Player::Instance & player, int threshold, const char *) {
    auto location = PlotCoord::Default();
    return player.grand_strategic_ai &&
        player.GetGrandStrategicAI().GetBestSettleLocation(location, PlotCoord::Default()) >= threshold;
}

// Linux XP2 RVA 0x21db850
bool VictorySupportFunctions::FewCities(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetCities() && static_cast<int>(player.GetCities()->Size()) <= threshold;
}

// Linux XP2 RVA 0x21db870
bool VictorySupportFunctions::FewCityUnderThreat(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* cities = player.GetCities();
    if (!cities) return false;
    int threatened = 0;
    for (const auto& [id, city] : cities->GetList())
        if (city.HasCityBuildAI() && city.GetCityBuildAI().IsUnderThreat() && threatened++ >= threshold)
            return false;
    return true;
}

// Linux XP2 RVA 0x21db920
bool VictorySupportFunctions::FewMajorWars(const GameCore::Player::Instance & player, int threshold, const char *) {
    const auto* diplomacy = player.GetDiplomacy();
    const auto* relations = victoryRelations(player);
    return diplomacy && relations && diplomacy->NumMajorCivWars(*relations) <= threshold;
}

// Linux XP2 RVA 0x21db940
bool VictorySupportFunctions::IsInDarkAge(const Player::Instance& player, int, const char*) {
    const auto* components = player.game ? player.game->components : nullptr;
    const auto* eras = components ? Game::Eras::Get(*components) : nullptr;
    return eras && eras->HasDarkAge(player.GetID());
}

// XP2 pending 0x21db970
bool VictorySupportFunctions::CallLuaFunction(const GameCore::Player::Instance & player, int threshold, const char * functionName) {
    /* XP2 assembly
    0x21db970: push   rbp
    0x21db971: push   r15
    0x21db973: push   r14
    0x21db975: push   r13
    0x21db977: push   r12
    0x21db979: push   rbx
    0x21db97a: sub    rsp,0x18
    0x21db97e: mov    r12,rcx
    0x21db981: mov    r15d,edx
    0x21db984: mov    rbp,rsi
    0x21db987: test   r12,r12
    0x21db98a: je     21dba18
    0x21db990: lea    rbx,[rsp+0x10]
    0x21db995: mov    rdi,rbx
    0x21db998: call   1e9b140 <GameCore::Lua::Args::Handle::Handle()@plt>
    0x21db99d: call   1f614b0 <GameCore::Context::Globals::GetScriptSystem()@plt>
    0x21db9a2: mov    r14,rax
    0x21db9a5: mov    rdi,rbx
    0x21db9a8: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x21db9ad: mov    rbx,rax
    0x21db9b0: mov    rax,QWORD PTR [rbx]
    0x21db9b3: mov    r13,QWORD PTR [rax+0x20]
    0x21db9b7: mov    rdi,rbp
    0x21db9ba: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21db9bf: mov    rdi,rbx
    0x21db9c2: mov    esi,eax
    0x21db9c4: call   r13
    0x21db9c7: lea    rdi,[rsp+0x10]
    0x21db9cc: call   1f89d80 <GameCore::Lua::Args::Handle::operator->() const@plt>
    0x21db9d1: mov    rcx,QWORD PTR [rax]
    0x21db9d4: mov    rdi,rax
    0x21db9d7: mov    esi,r15d
    0x21db9da: call   QWORD PTR [rcx+0x20]
    0x21db9dd: mov    BYTE PTR [rsp+0xf],0x0
    0x21db9e2: lea    rdi,[rsp+0x10]
    0x21db9e7: call   1f3abb0 <GameCore::Lua::Args::Handle::get() const@plt>
    0x21db9ec: lea    rcx,[rsp+0xf]
    0x21db9f1: mov    rdi,r14
    0x21db9f4: mov    rsi,r12
    0x21db9f7: mov    rdx,rax
    0x21db9fa: call   1e970e0 <GameCore::Lua::Utility::CallHook(GameCore::Interfaces::IScriptSystem1*, char const*, GameCore::Interfaces::IScriptSystemArgs1*, bool&)@plt>
    0x21db9ff: mov    ebp,eax
    0x21dba01: cmp    BYTE PTR [rsp+0xf],0x0
    0x21dba06: setne  bl
    0x21dba09: lea    rdi,[rsp+0x10]
    0x21dba0e: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x21dba13: test   bpl,bpl
    0x21dba16: jne    21dba1a
    0x21dba18: xor    ebx,ebx
    0x21dba1a: mov    eax,ebx
    0x21dba1c: add    rsp,0x18
    0x21dba20: pop    rbx
    0x21dba21: pop    r12
    0x21dba23: pop    r13
    0x21dba25: pop    r14
    0x21dba27: pop    r15
    0x21dba29: pop    rbp
    0x21dba2a: ret
    0x21dba2b: jmp    21dba2d
    0x21dba2d: mov    rbx,rax
    0x21dba30: lea    rdi,[rsp+0x10]
    0x21dba35: call   1f55710 <GameCore::Lua::Args::Handle::~Handle()@plt>
    0x21dba3a: mov    rdi,rbx
    0x21dba3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21db970);
}

// Linux XP2 RVA 0x21dba50
bool VictorySupportFunctions::IsOnIsland(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetGrandStrategicAI().IsOnIsland();
}

// Linux XP2 RVA 0x21dba70
bool VictorySupportFunctions::CannotFoundReligion(const GameCore::Player::Instance & player, int threshold, const char *) {
    if (FoundedReligion(player, threshold, nullptr)) return false;
    const auto prophet = Definitions::GetPseudoYieldDefinitions().FindIndex("PSEUDOYIELD_GPP_PROPHET");
    for (const auto& type : Definitions::GetGreatPersonClassDefinitions()) {
        const auto* yield = type->GetPseudoYieldReference();
        if (!yield || int(yield->GetCollectionIndex()) != prophet) continue;
        if (!player.game || !player.game->components) return false;
        const auto* people = Game::GreatPeople::Get(*player.game->components);
        const int index = int(type->GetCollectionIndex());
        return people && !people->IsClassAvailable(GreatPersonClassTypes{index}) &&
            !people->past.CountPeopleReceivedByPlayer(index, player.GetID());
    }
    return true;
}

// Linux XP2 RVA 0x21dbb50
bool VictorySupportFunctions::HandicapBelow(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.difficulty <= threshold;
}

// Linux XP2 RVA 0x21dbb70
bool VictorySupportFunctions::ReligionDestroyed(const GameCore::Player::Instance & player, int threshold, const char *) {
    if (!player.game || !FoundedReligion(player, threshold, nullptr)) return false;
    const auto created = player.GetReligion()->GetReligionTypeCreated(*victoryReligion(player));
    if (created == -1) return false;
    for (int id : player.game->GetAlive()) {
        const auto* cities = player.game->players.at(id).GetCities();
        if (!cities) continue;
        for (const auto& [cityId, city] : cities->GetList())
            if (city.GetReligion().GetMajorityReligion() == created) return false;
    }
    return true;
}

// Linux XP2 RVA 0x21dbc90
bool VictorySupportFunctions::IsNotMajorCiv(const GameCore::Player::Instance & player, int threshold, const char *) {
    return player.GetLevel(player.game->config) != Simulation::Initialization::major;
}

// Linux XP2 RVA 0x21dbca0
void VictorySupportFunctions::Uninitialize() {
    m_victoryConditionFunctions.clear();
}

// Linux XP2 RVA 0x21dbcb0
bool VictorySupportFunctions::GoodYieldCity(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield) {
    const auto* cities = player.GetCities();
    if (!cities || yield == YieldTypes{-1}) return false;
    for (const auto& [id, city] : cities->GetList()) {
        if (city.HasCityBuildAI() && city.GetCityBuildAI().YieldAdvantage(yield, false) >= FixedPoint{threshold})
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x21dbd90
bool VictorySupportFunctions::GoodYieldEmpire(const GameCore::Player::Instance & player, int threshold, GameCore::YieldTypes yield) {
    const auto* stats = player.GetStats();
    if (!player.game || !stats || yield == YieldTypes{-1}) return false;
    const auto own = stats->GetYield(int(yield), true);
    const auto* diplomacy = player.GetDiplomacy();
    const auto& game = *player.game;
    const auto* relations = victoryRelations(player);
    int known = 0, atOrBelow = 0;
    for (int id : game.GetAliveMajors()) {
        const auto& other = game.players.at(id);
        if (other.GetID() == player.GetID()) {
            ++known;
            ++atOrBelow;
        } else if (diplomacy && relations && diplomacy->HasMet(other.GetID(), *relations)) {
            ++known;
            const auto* rival = other.GetStats();
            if (!rival) return false;
            if (rival->GetYield(int(yield), true) <= own) ++atOrBelow;
        }
    }
    return atOrBelow >= int(unsigned(known) * unsigned(threshold)) / 100;
}

// Linux XP2 RVA 0x21dbee0
bool VictorySupportFunctions::HasGreatPerson(const GameCore::Player::Instance & player, int threshold, const GameCore::Definition::GreatPersonClass * gpType) {
    if (!gpType || !player.game || !player.game->components) return false;
    const auto index = gpType->GetCollectionIndex();
    const auto* people = Game::GreatPeople::Get(*player.game->components);
    return people && people->past.CountPeopleReceivedByPlayer(int(index), player.GetID()) >= threshold;
}

// Linux XP2 RVA 0x21dbf30
bool VictorySupportFunctions::IsInEra(const GameCore::Player::Instance & player, int, unsigned int eraHash) {
    const auto& eras = Definitions::GetEraDefinitions();
    const auto* target = eras.Find(eraHash);
    if (!target || player.GetEra() == -1) return false;
    const auto* era = eras.At(player.GetEra());
    return era && era->GetChronologyIndex() >= target->GetChronologyIndex();
}

// XP2 pending 0x21dbfb0
bool VictorySupportFunctions::HasDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbfb0: push   rbp
    0x21dbfb1: push   rbx
    0x21dbfb2: push   rax
    0x21dbfb3: mov    ebp,edx
    0x21dbfb5: mov    rdi,rsi
    0x21dbfb8: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dbfbd: mov    rdi,rax
    0x21dbfc0: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dbfc5: mov    rbx,rsp
    0x21dbfc8: mov    rdi,rbx
    0x21dbfcb: mov    rsi,rax
    0x21dbfce: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dbfd3: mov    rdi,rbx
    0x21dbfd6: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dbfdb: cmp    eax,ebp
    0x21dbfdd: setge  al
    0x21dbfe0: add    rsp,0x8
    0x21dbfe4: pop    rbx
    0x21dbfe5: pop    rbp
    0x21dbfe6: ret
    */
    xp2::unimplemented(0x21dbfb0);
}

// XP2 pending 0x21dbff0
bool VictorySupportFunctions::LeadsDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dbff0: push   rbp
    0x21dbff1: push   r15
    0x21dbff3: push   r14
    0x21dbff5: push   r13
    0x21dbff7: push   r12
    0x21dbff9: push   rbx
    0x21dbffa: sub    rsp,0x28
    0x21dbffe: mov    DWORD PTR [rsp+0x8],edx
    0x21dc002: mov    QWORD PTR [rsp+0x10],rsi
    0x21dc007: mov    rdi,rsi
    0x21dc00a: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc00f: mov    rdi,rax
    0x21dc012: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc017: lea    rbx,[rsp+0x20]
    0x21dc01c: mov    rdi,rbx
    0x21dc01f: mov    rsi,rax
    0x21dc022: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc027: mov    rdi,rbx
    0x21dc02a: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc02f: mov    DWORD PTR [rsp+0xc],eax
    0x21dc033: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21dc038: mov    rdi,rax
    0x21dc03b: call   1ee92e0 <GameCore::Player::Manager::GetAliveMajors() const@plt>
    0x21dc040: mov    rbx,rax
    0x21dc043: mov    rdi,rbx
    0x21dc046: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x21dc04b: mov    rbp,rax
    0x21dc04e: mov    rdi,rbx
    0x21dc051: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x21dc056: mov    r12,rax
    0x21dc059: mov    r13d,0x1
    0x21dc05f: cmp    rbp,r12
    0x21dc062: je     21dc0cb
    0x21dc064: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21dc070: mov    r14,QWORD PTR [rbp+0x0]
    0x21dc074: mov    rdi,r14
    0x21dc077: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dc07c: mov    r15d,eax
    0x21dc07f: mov    rdi,QWORD PTR [rsp+0x10]
    0x21dc084: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21dc089: cmp    r15d,eax
    0x21dc08c: je     21dc0c2
    0x21dc08e: mov    rdi,r14
    0x21dc091: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc096: mov    rdi,rax
    0x21dc099: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc09e: lea    rbx,[rsp+0x18]
    0x21dc0a3: mov    rdi,rbx
    0x21dc0a6: mov    rsi,rax
    0x21dc0a9: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc0ae: mov    rdi,rbx
    0x21dc0b1: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc0b6: xor    ecx,ecx
    0x21dc0b8: cmp    eax,DWORD PTR [rsp+0xc]
    0x21dc0bc: setg   cl
    0x21dc0bf: add    r13d,ecx
    0x21dc0c2: add    rbp,0x8
    0x21dc0c6: cmp    r12,rbp
    0x21dc0c9: jne    21dc070
    0x21dc0cb: cmp    r13d,DWORD PTR [rsp+0x8]
    0x21dc0d0: setl   al
    0x21dc0d3: add    rsp,0x28
    0x21dc0d7: pop    rbx
    0x21dc0d8: pop    r12
    0x21dc0da: pop    r13
    0x21dc0dc: pop    r14
    0x21dc0de: pop    r15
    0x21dc0e0: pop    rbp
    0x21dc0e1: ret
    */
    xp2::unimplemented(0x21dbff0);
}

// XP2 pending 0x21dc0f0
bool VictorySupportFunctions::PercentDiploPoints(const GameCore::Player::Instance & player, int threshold, const char *) {
    /* XP2 assembly
    0x21dc0f0: push   rbp
    0x21dc0f1: push   r14
    0x21dc0f3: push   rbx
    0x21dc0f4: sub    rsp,0x10
    0x21dc0f8: mov    r14d,edx
    0x21dc0fb: mov    rbx,rsi
    0x21dc0fe: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x21dc103: mov    rdi,rax
    0x21dc106: call   1e364d0 <GameCore::Game::Instance::GetParameters()@plt>
    0x21dc10b: mov    rdi,rax
    0x21dc10e: call   1f3d8b0 <GameCore::Game::GlobalParameters::DIPLOMATIC_VICTORY_POINTS_REQUIRED() const@plt>
    0x21dc113: mov    ebp,eax
    0x21dc115: mov    rdi,rbx
    0x21dc118: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x21dc11d: mov    rdi,rax
    0x21dc120: call   1e40e40 <GameCore::Player::Stats::GetDiplomaticVictoryPoints() const@plt>
    0x21dc125: lea    rbx,[rsp+0x8]
    0x21dc12a: mov    rdi,rbx
    0x21dc12d: mov    rsi,rax
    0x21dc130: call   1e59960 <TrackedValue::Value() const@plt>
    0x21dc135: mov    rdi,rbx
    0x21dc138: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21dc13d: imul   eax,eax,0x64
    0x21dc140: imul   ebp,r14d
    0x21dc144: cmp    eax,ebp
    0x21dc146: setge  al
    0x21dc149: add    rsp,0x10
    0x21dc14d: pop    rbx
    0x21dc14e: pop    r14
    0x21dc150: pop    rbp
    0x21dc151: ret
    */
    xp2::unimplemented(0x21dc0f0);
}

} // namespace GameCore::AI
