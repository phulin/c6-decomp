#include "Database/sqlite.hpp"
#include "definition_context.hpp"
#include "GameCore/Definition/agenda.hpp"
#include "GameCore/Definitions/functions.hpp"

#include <stdexcept>
#include <string_view>

extern "C" {
int sqlite3_open(const char*, sqlite3**);
int sqlite3_exec(sqlite3*, const char*, int (*)(void*, int, char**, char**), void*, char**);
int sqlite3_close(sqlite3*);
}

namespace GameCore::Definition {

static void check(bool ok, const char* what) {
    if (!ok) throw std::runtime_error(what);
}

struct RepositoryTest {
    static void getters() {
        using Context::Globals;
        static_assert(sizeof(Repository) == 0x2e80);
        check(!Globals::GetContext() && !Globals::EditContext(), "unbound context");
        c6::test::DefinitionContext fixture;
        auto& context = fixture.context;
        check(Globals::GetContext() == &context && Globals::EditContext() == &context &&
              !context.GetDefinitions() && !Globals::GetDefinitions(), "context before startup");
        context.m_pkDefinitions = std::make_unique<Repository>();
        const Repository& repo = *context.m_pkDefinitions;
        check(context.GetDefinitions() == &repo && Globals::GetDefinitions() == &repo, "owned repository");
        const auto base = reinterpret_cast<std::uintptr_t>(&repo);
#define CHECK_COLLECTION(Row, Offset) \
        check(reinterpret_cast<std::uintptr_t>(&repo.Get##Row##Definitions()) == base + Offset && \
              &repo.Get##Row##Definitions() == &Definitions::Get##Row##Definitions() && \
              repo.Get##Row##Definitions().GetCount() == 0, #Row)
        CHECK_COLLECTION(Adjacency_YieldChange, 0x0);
        CHECK_COLLECTION(Adjacent_AppealYieldChange, 0x18);
        CHECK_COLLECTION(Agenda, 0x30);
        CHECK_COLLECTION(AgendaPreferredLeader, 0x60);
        CHECK_COLLECTION(AgendaTag, 0x78);
        CHECK_COLLECTION(AgendaTrait, 0xa8);
        CHECK_COLLECTION(AiBuildSpecialization, 0xc0);
        CHECK_COLLECTION(AiEvent, 0xd8);
        CHECK_COLLECTION(AiList, 0x108);
        CHECK_COLLECTION(AiOperationType, 0x120);
        CHECK_COLLECTION(AiScoutUse, 0x150);
        CHECK_COLLECTION(Alliance, 0x180);
        CHECK_COLLECTION(AllianceEffect, 0x1b0);
        CHECK_COLLECTION(AllowedMove, 0x1c8);
        CHECK_COLLECTION(AppealHousingChange, 0x1f8);
        CHECK_COLLECTION(BarbarianAttackForce, 0x210);
        CHECK_COLLECTION(BarbarianTribe, 0x240);
        CHECK_COLLECTION(BarbarianTribe_ExtraUnit, 0x270);
        CHECK_COLLECTION(BarbarianTribe_MapCondition, 0x288);
        CHECK_COLLECTION(BarbarianTribe_MapConditionSet, 0x2a0);
        CHECK_COLLECTION(BarbarianTribe_UnitCondition, 0x2d0);
        CHECK_COLLECTION(BarbarianTribeForce, 0x2e8);
        CHECK_COLLECTION(BarbarianTribeName, 0x300);
        CHECK_COLLECTION(BehaviorTree, 0x330);
        CHECK_COLLECTION(Belief, 0x348);
        CHECK_COLLECTION(BeliefClass, 0x378);
        CHECK_COLLECTION(BonusMinorStartingUnit, 0x3a8);
        CHECK_COLLECTION(Boost, 0x3c0);
        CHECK_COLLECTION(BoostHandler, 0x3d8);
        CHECK_COLLECTION(BoostName, 0x3f0);
        CHECK_COLLECTION(Building, 0x420);
        CHECK_COLLECTION(Building_BuildChargeProduction, 0x450);
        CHECK_COLLECTION(Building_CitizenYieldChange, 0x468);
        CHECK_COLLECTION(Building_GreatPersonPoint, 0x480);
        CHECK_COLLECTION(Building_GreatWork, 0x498);
        CHECK_COLLECTION(Building_ResourceCost, 0x4b0);
        CHECK_COLLECTION(Building_TourismBomb_XP2, 0x4c8);
        CHECK_COLLECTION(Building_XP2, 0x4f8);
        CHECK_COLLECTION(Building_YieldChange, 0x528);
        CHECK_COLLECTION(Building_YieldChangeBonusWithPower, 0x540);
        CHECK_COLLECTION(Building_YieldDistrictCopy, 0x558);
        CHECK_COLLECTION(Building_YieldPerEra, 0x570);
        CHECK_COLLECTION(BuildingCondition, 0x588);
        CHECK_COLLECTION(BuildingPrereq, 0x5b8);
        CHECK_COLLECTION(BuildingReplace, 0x5d0);
        CHECK_COLLECTION(Calendar, 0x5e8);
        CHECK_COLLECTION(CityEvent, 0x618);
        CHECK_COLLECTION(CityName, 0x648);
        CHECK_COLLECTION(Civic, 0x660);
        CHECK_COLLECTION(Civic_XP2, 0x690);
        CHECK_COLLECTION(CivicPrereq, 0x6c0);
        CHECK_COLLECTION(CivicRandomCost, 0x6d8);
        CHECK_COLLECTION(Civilization, 0x6f0);
        CHECK_COLLECTION(CivilizationCitizenName, 0x720);
        CHECK_COLLECTION(CivilizationLeader, 0x738);
        CHECK_COLLECTION(CivilizationLevel, 0x750);
        CHECK_COLLECTION(CivilizationTrait, 0x780);
        CHECK_COLLECTION(CoastalLowland, 0x798);
        CHECK_COLLECTION(CommemorationModifiers, 0x7c8);
        CHECK_COLLECTION(CommemorationType, 0x7e0);
        CHECK_COLLECTION(ComplimentModifiers, 0x810);
        CHECK_COLLECTION(CongressAiChange, 0x828);
        CHECK_COLLECTION(Continent, 0x840);
        CHECK_COLLECTION(CorporationName, 0x870);
        CHECK_COLLECTION(DealItem, 0x888);
        CHECK_COLLECTION(Defeat, 0x8b8);
        CHECK_COLLECTION(DeforestationEffect, 0x8e8);
        CHECK_COLLECTION(DeforestationLevel, 0x918);
        CHECK_COLLECTION(Difficulty, 0x948);
        CHECK_COLLECTION(DiplomaticAction, 0x978);
        CHECK_COLLECTION(DiplomaticAction_XP1, 0x9a8);
        CHECK_COLLECTION(DiplomaticAction_XP2, 0x9d8);
        CHECK_COLLECTION(DiplomaticStartState, 0xa08);
        CHECK_COLLECTION(DiplomaticState, 0xa20);
        CHECK_COLLECTION(DiplomaticStateAction, 0xa50);
        CHECK_COLLECTION(DiplomaticStateTransition, 0xa68);
        CHECK_COLLECTION(DiplomaticTrigger, 0xa80);
        CHECK_COLLECTION(DiplomaticTriggeredTransition, 0xab0);
        CHECK_COLLECTION(DiplomaticTriggers_RequiredState, 0xac8);
        CHECK_COLLECTION(DiplomaticVisibilitySource, 0xae0);
        CHECK_COLLECTION(DiplomaticVisibilitySource_XP1, 0xb10);
        CHECK_COLLECTION(Discussion, 0xb40);
        CHECK_COLLECTION(District, 0xb70);
        CHECK_COLLECTION(District_Adjacency, 0xba0);
        CHECK_COLLECTION(District_BuildChargeProduction, 0xbb8);
        CHECK_COLLECTION(District_CitizenGreatPersonPoint, 0xbd0);
        CHECK_COLLECTION(District_CitizenYieldChange, 0xbe8);
        CHECK_COLLECTION(District_GreatPersonPoint, 0xc00);
        CHECK_COLLECTION(District_TradeRouteYield, 0xc18);
        CHECK_COLLECTION(District_XP2, 0xc30);
        CHECK_COLLECTION(DistrictReplace, 0xc60);
        CHECK_COLLECTION(EmergencyAlliance, 0xc90);
        CHECK_COLLECTION(EmergencyAlliance_XP2, 0xcc0);
        CHECK_COLLECTION(EmergencyBuff, 0xcf0);
        CHECK_COLLECTION(EmergencyGoalText, 0xd08);
        CHECK_COLLECTION(EmergencyReward, 0xd38);
        CHECK_COLLECTION(EmergencyScoreSource, 0xd50);
        CHECK_COLLECTION(EmergencyText, 0xd80);
        CHECK_COLLECTION(Era, 0xdb0);
        CHECK_COLLECTION(Era_XP1, 0xde0);
        CHECK_COLLECTION(Era_XP2, 0xe10);
        CHECK_COLLECTION(ExcludedAdjacency, 0xe40);
        CHECK_COLLECTION(ExcludedDistrict, 0xe58);
        CHECK_COLLECTION(ExcludedGreatPersonClass, 0xe70);
        CHECK_COLLECTION(ExclusiveAgenda, 0xe88);
        CHECK_COLLECTION(FavoredReligion, 0xea0);
        CHECK_COLLECTION(Feature, 0xeb8);
        CHECK_COLLECTION(Feature_AdjacentYield, 0xee8);
        CHECK_COLLECTION(Feature_Floodplain, 0xf00);
        CHECK_COLLECTION(Feature_Remove, 0xf30);
        CHECK_COLLECTION(Feature_UnitMovement, 0xf48);
        CHECK_COLLECTION(Feature_XP2, 0xf78);
        CHECK_COLLECTION(Feature_YieldChange, 0xfa8);
        CHECK_COLLECTION(Flavor, 0xfc0);
        CHECK_COLLECTION(GameSpeed, 0xff0);
        CHECK_COLLECTION(GameSpeed_Duration, 0x1020);
        CHECK_COLLECTION(GameSpeed_Scaling, 0x1038);
        CHECK_COLLECTION(GameSpeed_Turn, 0x1068);
        CHECK_COLLECTION(GoodyHut, 0x1080);
        CHECK_COLLECTION(GoodyHutSubType, 0x10b0);
        CHECK_COLLECTION(GoodyHutSubType_XP2, 0x10e0);
        CHECK_COLLECTION(Gossip, 0x1110);
        CHECK_COLLECTION(Government, 0x1140);
        CHECK_COLLECTION(Government_SlotCount, 0x1170);
        CHECK_COLLECTION(Government_XP2, 0x1188);
        CHECK_COLLECTION(GovernmentBonusName, 0x11b8);
        CHECK_COLLECTION(GovernmentSlot, 0x11e8);
        CHECK_COLLECTION(GovernmentTier, 0x1218);
        CHECK_COLLECTION(Governor, 0x1248);
        CHECK_COLLECTION(Governor_XP2, 0x1278);
        CHECK_COLLECTION(GovernorCannotAssign, 0x12a8);
        CHECK_COLLECTION(GovernorModifiers, 0x12d8);
        CHECK_COLLECTION(GovernorPromotion, 0x12f0);
        CHECK_COLLECTION(GovernorPromotionCondition, 0x1320);
        CHECK_COLLECTION(GovernorPromotionModifier, 0x1350);
        CHECK_COLLECTION(GovernorPromotionPrereq, 0x1368);
        CHECK_COLLECTION(GovernorPromotionSet, 0x1380);
        CHECK_COLLECTION(GovernorReplace, 0x1398);
        CHECK_COLLECTION(GreatPersonClass, 0x13b0);
        CHECK_COLLECTION(GreatPersonIndividual, 0x13e0);
        CHECK_COLLECTION(GreatWork, 0x1410);
        CHECK_COLLECTION(GreatWork_ImprovementType, 0x1440);
        CHECK_COLLECTION(GreatWork_MODE, 0x1470);
        CHECK_COLLECTION(GreatWork_ValidSubType, 0x14a0);
        CHECK_COLLECTION(GreatWork_YieldChange, 0x14b8);
        CHECK_COLLECTION(GreatWorkModifier, 0x14d0);
        CHECK_COLLECTION(GreatWorkObjectType, 0x14e8);
        CHECK_COLLECTION(GreatWorkSlotType, 0x1518);
        CHECK_COLLECTION(Happiness, 0x1548);
        CHECK_COLLECTION(Happiness_XP1, 0x1578);
        CHECK_COLLECTION(HeroClass, 0x15a8);
        CHECK_COLLECTION(HeroClassProgression, 0x15d8);
        CHECK_COLLECTION(HeroClassUnitCommand, 0x15f0);
        CHECK_COLLECTION(Improvement, 0x1608);
        CHECK_COLLECTION(Improvement_Adjacency, 0x1638);
        CHECK_COLLECTION(Improvement_BonusYieldChange, 0x1650);
        CHECK_COLLECTION(Improvement_InvalidAdjacentFeature, 0x1668);
        CHECK_COLLECTION(Improvement_MODE, 0x1680);
        CHECK_COLLECTION(Improvement_Tourism, 0x16b0);
        CHECK_COLLECTION(Improvement_ValidAdjacentResource, 0x16e0);
        CHECK_COLLECTION(Improvement_ValidAdjacentTerrain, 0x16f8);
        CHECK_COLLECTION(Improvement_ValidBuildUnit, 0x1710);
        CHECK_COLLECTION(Improvement_ValidFeature, 0x1728);
        CHECK_COLLECTION(Improvement_ValidResource, 0x1740);
        CHECK_COLLECTION(Improvement_ValidTerrain, 0x1758);
        CHECK_COLLECTION(Improvement_XP2, 0x1770);
        CHECK_COLLECTION(Improvement_YieldChange, 0x17a0);
        CHECK_COLLECTION(Improvement_YieldsOutsideTerritory, 0x17b8);
        CHECK_COLLECTION(Kind, 0x17e8);
        CHECK_COLLECTION(Leader, 0x1800);
        CHECK_COLLECTION(Leader_XP2, 0x1830);
        CHECK_COLLECTION(LeaderTrait, 0x1860);
        CHECK_COLLECTION(LoyaltyLevel, 0x1878);
        CHECK_COLLECTION(MajorStartingUnit, 0x18a8);
        CHECK_COLLECTION(Map, 0x18c0);
        CHECK_COLLECTION(Map_GreatPersonClass, 0x18f0);
        CHECK_COLLECTION(Map_XP2, 0x1908);
        CHECK_COLLECTION(MapTemperature, 0x1938);
        CHECK_COLLECTION(MinorCivBonus, 0x1968);
        CHECK_COLLECTION(Moment, 0x1998);
        CHECK_COLLECTION(MomentDataType, 0x19c8);
        CHECK_COLLECTION(MomentIllustration, 0x19f8);
        CHECK_COLLECTION(MomentIllustrationType, 0x1a10);
        CHECK_COLLECTION(Month, 0x1a40);
        CHECK_COLLECTION(MutuallyExclusiveBuilding, 0x1a70);
        CHECK_COLLECTION(MutuallyExclusiveDistrict, 0x1a88);
        CHECK_COLLECTION(NamedDesert, 0x1aa0);
        CHECK_COLLECTION(NamedDesertCivilization, 0x1ad0);
        CHECK_COLLECTION(NamedLake, 0x1ae8);
        CHECK_COLLECTION(NamedLakeCivilization, 0x1b18);
        CHECK_COLLECTION(NamedMountain, 0x1b30);
        CHECK_COLLECTION(NamedMountainCivilization, 0x1b60);
        CHECK_COLLECTION(NamedOcean, 0x1b78);
        CHECK_COLLECTION(NamedOceanCivilization, 0x1ba8);
        CHECK_COLLECTION(NamedRiver, 0x1bc0);
        CHECK_COLLECTION(NamedRiverCivilization, 0x1bf0);
        CHECK_COLLECTION(NamedSea, 0x1c08);
        CHECK_COLLECTION(NamedSeaCivilization, 0x1c38);
        CHECK_COLLECTION(NamedVolcano, 0x1c50);
        CHECK_COLLECTION(NamedVolcanoCivilization, 0x1c80);
        CHECK_COLLECTION(NodeDefinition, 0x1c98);
        CHECK_COLLECTION(Notification, 0x1cc8);
        CHECK_COLLECTION(ObsoletePolicy, 0x1cf8);
        CHECK_COLLECTION(PlotEvalCondition, 0x1d10);
        CHECK_COLLECTION(Policy, 0x1d40);
        CHECK_COLLECTION(Policy_GovernmentExclusive_XP2, 0x1d70);
        CHECK_COLLECTION(Policy_XP1, 0x1d88);
        CHECK_COLLECTION(PolicyModifier, 0x1db8);
        CHECK_COLLECTION(PrevailingWind, 0x1dd0);
        CHECK_COLLECTION(Project, 0x1de8);
        CHECK_COLLECTION(Project_BuildingCost, 0x1e18);
        CHECK_COLLECTION(Project_GreatPersonPoint, 0x1e30);
        CHECK_COLLECTION(Project_MODE, 0x1e48);
        CHECK_COLLECTION(Project_ResourceCost, 0x1e78);
        CHECK_COLLECTION(Project_XP1, 0x1e90);
        CHECK_COLLECTION(Project_XP2, 0x1ec0);
        CHECK_COLLECTION(Project_YieldConversion, 0x1ef0);
        CHECK_COLLECTION(ProjectPrereq, 0x1f08);
        CHECK_COLLECTION(ProposalBlocker, 0x1f20);
        CHECK_COLLECTION(ProposalType, 0x1f50);
        CHECK_COLLECTION(PseudoYield, 0x1f80);
        CHECK_COLLECTION(Quest, 0x1fb0);
        CHECK_COLLECTION(RandomAgenda, 0x1fe0);
        CHECK_COLLECTION(RandomAgenda_XP2, 0x2010);
        CHECK_COLLECTION(RandomAgendaCivicTag, 0x2040);
        CHECK_COLLECTION(RandomAgendaEraTag, 0x2058);
        CHECK_COLLECTION(RandomAgendaForCivic, 0x2070);
        CHECK_COLLECTION(RandomAgendaInEra, 0x20a0);
        CHECK_COLLECTION(RandomEvent, 0x20d0);
        CHECK_COLLECTION(RandomEvent_Damage, 0x2100);
        CHECK_COLLECTION(RandomEvent_DamagedUnit, 0x2118);
        CHECK_COLLECTION(RandomEvent_Feature, 0x2130);
        CHECK_COLLECTION(RandomEvent_Frequency, 0x2148);
        CHECK_COLLECTION(RandomEvent_ImprovementPlacement, 0x2160);
        CHECK_COLLECTION(RandomEvent_Notification, 0x2178);
        CHECK_COLLECTION(RandomEvent_PillagedBuilding, 0x2190);
        CHECK_COLLECTION(RandomEvent_PillagedDistrict, 0x21a8);
        CHECK_COLLECTION(RandomEvent_PillagedImprovement, 0x21c0);
        CHECK_COLLECTION(RandomEvent_Terrain, 0x21d8);
        CHECK_COLLECTION(RandomEvent_Yield, 0x21f0);
        CHECK_COLLECTION(RealismSetting, 0x2208);
        CHECK_COLLECTION(Religion, 0x2238);
        CHECK_COLLECTION(Resolution, 0x2268);
        CHECK_COLLECTION(ResolutionEffect, 0x2298);
        CHECK_COLLECTION(Resource, 0x22b0);
        CHECK_COLLECTION(Resource_Condition, 0x22e0);
        CHECK_COLLECTION(Resource_Consumption, 0x2310);
        CHECK_COLLECTION(Resource_Distribution, 0x2340);
        CHECK_COLLECTION(Resource_Harvest, 0x2358);
        CHECK_COLLECTION(Resource_SeaLuxury, 0x2370);
        CHECK_COLLECTION(Resource_SeaStrategic, 0x2388);
        CHECK_COLLECTION(Resource_TradeRouteYield, 0x23a0);
        CHECK_COLLECTION(Resource_ValidFeature, 0x23b8);
        CHECK_COLLECTION(Resource_YieldChange, 0x23d0);
        CHECK_COLLECTION(ResourceCorporation, 0x23e8);
        CHECK_COLLECTION(ResourceIndustry, 0x2418);
        CHECK_COLLECTION(Route, 0x2448);
        CHECK_COLLECTION(Route_ResourceCost, 0x2478);
        CHECK_COLLECTION(Route_ValidBuildUnit, 0x2490);
        CHECK_COLLECTION(Route_XP2, 0x24a8);
        CHECK_COLLECTION(SavingType, 0x24d8);
        CHECK_COLLECTION(ScenarioSpecificCommand, 0x2508);
        CHECK_COLLECTION(ScoringCategory, 0x2520);
        CHECK_COLLECTION(ScoringLineItem, 0x2550);
        CHECK_COLLECTION(Season, 0x2580);
        CHECK_COLLECTION(SecretSociety, 0x25b0);
        CHECK_COLLECTION(SettlementPreference, 0x25e0);
        CHECK_COLLECTION(StartBiasFeature, 0x2610);
        CHECK_COLLECTION(StartBiasResource, 0x2628);
        CHECK_COLLECTION(StartBiasRiver, 0x2640);
        CHECK_COLLECTION(StartBiasTerrain, 0x2670);
        CHECK_COLLECTION(StartEra, 0x2688);
        CHECK_COLLECTION(StartEra_XP2, 0x26b8);
        CHECK_COLLECTION(StartingBoostedCivic, 0x26e8);
        CHECK_COLLECTION(StartingBoostedTechnology, 0x2700);
        CHECK_COLLECTION(StartingBuilding, 0x2718);
        CHECK_COLLECTION(StartingCivic, 0x2730);
        CHECK_COLLECTION(StartingGovernment, 0x2748);
        CHECK_COLLECTION(Strategy, 0x2760);
        CHECK_COLLECTION(Strategy_Priority, 0x2790);
        CHECK_COLLECTION(Strategy_YieldPriority, 0x27a8);
        CHECK_COLLECTION(StrategyCondition, 0x27c0);
        CHECK_COLLECTION(TargetType, 0x27d8);
        CHECK_COLLECTION(Technology, 0x2808);
        CHECK_COLLECTION(Technology_XP2, 0x2838);
        CHECK_COLLECTION(TechnologyPrereq, 0x2868);
        CHECK_COLLECTION(TechnologyRandomCost, 0x2880);
        CHECK_COLLECTION(Terrain, 0x2898);
        CHECK_COLLECTION(Terrain_YieldChange, 0x28c8);
        CHECK_COLLECTION(TerrainClass, 0x28e0);
        CHECK_COLLECTION(Trait, 0x2910);
        CHECK_COLLECTION(TraitModifier, 0x2940);
        CHECK_COLLECTION(TriggeredBehaviorTree, 0x2958);
        CHECK_COLLECTION(TurnPhase, 0x2988);
        CHECK_COLLECTION(TurnSegment, 0x29a0);
        CHECK_COLLECTION(TurnTimer, 0x29d0);
        CHECK_COLLECTION(Type, 0x2a00);
        CHECK_COLLECTION(Unit, 0x2a30);
        CHECK_COLLECTION(Unit_BuildingPrereq, 0x2a60);
        CHECK_COLLECTION(Unit_MODE, 0x2a78);
        CHECK_COLLECTION(Unit_RebellionTag, 0x2aa8);
        CHECK_COLLECTION(Unit_RockbandResult_XP2, 0x2ac0);
        CHECK_COLLECTION(Unit_XP2, 0x2af0);
        CHECK_COLLECTION(UnitAbility, 0x2b20);
        CHECK_COLLECTION(UnitAbilityModifier, 0x2b50);
        CHECK_COLLECTION(UnitAiInfo, 0x2b68);
        CHECK_COLLECTION(UnitAiType, 0x2b80);
        CHECK_COLLECTION(UnitCapture, 0x2bb0);
        CHECK_COLLECTION(UnitCommand, 0x2bc8);
        CHECK_COLLECTION(UnitOperation, 0x2bf8);
        CHECK_COLLECTION(UnitOperation_XP2, 0x2c28);
        CHECK_COLLECTION(UnitPromotion, 0x2c58);
        CHECK_COLLECTION(UnitPromotionClass, 0x2c88);
        CHECK_COLLECTION(UnitPromotionPrereq, 0x2cb8);
        CHECK_COLLECTION(UnitReplace, 0x2cd0);
        CHECK_COLLECTION(UnitRetreat_XP1, 0x2d00);
        CHECK_COLLECTION(UnitUpgrade, 0x2d18);
        CHECK_COLLECTION(Victory, 0x2d30);
        CHECK_COLLECTION(Visibility, 0x2d60);
        CHECK_COLLECTION(Visibility_XP2, 0x2d90);
        CHECK_COLLECTION(VotingBlocker, 0x2dc0);
        CHECK_COLLECTION(War, 0x2df0);
        CHECK_COLLECTION(WMD, 0x2e20);
        CHECK_COLLECTION(Yield, 0x2e50);
#undef CHECK_COLLECTION
        initialization_switch(fixture.stream, repo);
        context.m_pkDefinitions.reset();
        check(!Globals::GetDefinitions(), "released repository");
    }

    static void initialization_switch(c6::initialization::GameStream& stream, const Repository& previous) {
        c6::initialization::ContextStream other{stream};
        other.m_pkDefinitions = std::make_unique<Repository>();
        auto* original = std::exchange(Context::Globals::ms_pkCurrentContext, &other);
        check(&Definitions::GetYieldDefinitions() != &previous.GetYieldDefinitions() &&
              &Definitions::GetYieldDefinitions() == &other.GetDefinitions()->GetYieldDefinitions(),
              "lookups follow context switches");
        Context::Globals::ms_pkCurrentContext = original;
    }

    struct Connection : Database::IDatabaseConnection1 {
        Database::SQLiteConnection sqlite;
        std::vector<std::string_view> queries;
        explicit Connection(sqlite3* db) : sqlite(db) {}
        void Destroy() override { std::terminate(); }
        Database::IDatabaseQuery1* Query(const char* sql, int length) override {
            check(length == -1, "SQL length");
            queries.emplace_back(sql);
            return sqlite.Query(sql, length);
        }
    };

    static void initialize() {
        sqlite3* db = nullptr;
        check(sqlite3_open(":memory:", &db) == 0, "open database");
        check(sqlite3_exec(db, R"(
            CREATE TABLE Agendas(AgendaType, Description, Name, OperationList);
            INSERT INTO Agendas(rowid, AgendaType, Description, Name) VALUES
                (21, 'SECOND', '', ''), (5, 'FIRST', '', '');
            CREATE TABLE ExclusiveAgendas(AgendaOne, AgendaTwo);
            INSERT INTO ExclusiveAgendas VALUES ('FIRST', 'SECOND'), ('FIRST', 'ABSENT');
            CREATE TABLE TypeProperties(Type, Name, Value);
            INSERT INTO TypeProperties VALUES ('FIRST', 'test', '42');
        )", nullptr, nullptr, nullptr) == 0, "seed definitions");
        Connection connection(db);
        Repository repo;
        repo.Initialize(&connection);
        const auto& rows = repo.GetAgendaDefinitions();
        const auto* first = rows.Find("FIRST");
        const auto* second = rows.Find("SECOND");
        check(rows.size() == 2 && first && second && first == rows.At(0) && second == rows.At(1) &&
              first->GetDatabaseRowId() == 5 && second->GetCollectionIndex() == 1, "ordered primary and hash index");
        check(repo.GetExclusiveAgendaDefinitions().size() == 2 && repo.GetYieldDefinitions().size() == 0 &&
              first->GetFirstExclusions().GetCount() == 1 && first->GetFirstExclusions().At(0) == second &&
              second->GetSecondExclusions().At(0) == first, "links, missing target and absent table");
        check(first->GetProperty(0x278081f3).AsInt() == 42 && !second->FindProperty(0x278081f3),
              "properties by type name");
        const auto& queries = connection.queries;
        check(queries.size() == 324 * 2 + 527 + 324 && queries[4] == "SELECT count(*) from Agendas" &&
              queries[647].find("FROM Yields") != std::string_view::npos &&
              queries[648].find("District") != std::string_view::npos &&
              queries[1174].find("Terrain") != std::string_view::npos, "pass boundaries");
        for (std::size_t i = 1175; i < queries.size(); ++i)
            check(queries[i] == "SELECT Name, Value FROM TypeProperties WHERE Type = ? ORDER BY Name ",
                  "per-collection property query");
        repo.Initialize(&connection);
        check(rows.size() == 4 && rows.At(0) == first && rows.At(2)->GetCollectionIndex() == 2 &&
              rows.Find("FIRST") == rows.At(2), "reinitialization appends and prefers newest equal hash");
        check(sqlite3_close(db) == 0, "release prepared statements");
    }

    template<class Row>
    struct Tracked : Row {
        std::vector<int>& order;
        int id;
        Tracked(std::vector<int>& order, int id) : order(order), id(id) {}
        ~Tracked() override { order.push_back(id); }
    };

    static void release() {
        std::vector<int> order;
        {
            c6::test::DefinitionContext fixture;
            auto& owner = fixture.context.m_pkDefinitions;
            owner = std::make_unique<Repository>();
            owner->m_AgendaDefinitions.push_back(std::make_unique<Tracked<Agenda>>(order, 1));
            owner->m_AgendaDefinitions.push_back(std::make_unique<Tracked<Agenda>>(order, 2));
            owner->m_YieldDefinitions.push_back(std::make_unique<Tracked<Yield>>(order, 3));
            owner = std::make_unique<Repository>();
            check(order == std::vector{3, 1, 2}, "reverse collections and forward rows on replacement");
            owner->m_YieldDefinitions.push_back(std::make_unique<Tracked<Yield>>(order, 4));
        }
        check(order == std::vector{3, 1, 2, 4}, "context releases last catalog");
    }
};

} // namespace GameCore::Definition

int main() {
    GameCore::Definition::RepositoryTest::getters();
    GameCore::Definition::RepositoryTest::release();
    GameCore::Definition::RepositoryTest::initialize();
}
