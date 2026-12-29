#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Boost {

enum class TriggerType : int { NO_BOOST_TRIGGER = -1, BOOST_TRIGGER_MEET_CIV = 0, BOOST_TRIGGER_ENCOUNTER_UNIT = 1, BOOST_TRIGGER_TRAIN_UNIT = 2, BOOST_TRIGGER_OWN_TWO_UNIT_TYPES = 3, BOOST_TRIGGER_CONSTRUCT_BUILDING = 4, BOOST_TRIGGER_KILL_WITH = 5, BOOST_TRIGGER_CLEAR_CAMP = 6, BOOST_TRIGGER_SETTLE_COAST = 7, BOOST_TRIGGER_FIND_NATURAL_WONDER = 8, BOOST_TRIGGER_OWN_X_UNITS_OF_TYPE = 9, BOOST_TRIGGER_RESEARCH_TECH = 10, BOOST_TRIGGER_IMPROVE_SPECIFIC_RESOURCE = 11, BOOST_TRIGGER_NUM_IMPROVED_TILES = 12, BOOST_TRIGGER_MEET_X_PERCENT_CIVS_HAVE_DISTRICT = 13, BOOST_TRIGGER_GOLD_PROFIT = 14, BOOST_TRIGGER_HAVE_X_GOLD_HAVE_X_UNIT = 15, BOOST_TRIGGER_HAVE_X_BUILDINGS = 16, BOOST_TRIGGER_PILLAGE = 17, BOOST_TRIGGER_REPAIR = 18, BOOST_TRIGGER_MAINTAIN_X_TRADE_ROUTES = 19, BOOST_TRIGGER_HAVE_X_DISTRICTS = 20, BOOST_TRIGGER_HAVE_X_IMPROVEMENTS = 21, BOOST_TRIGGER_NUM_CITIES = 22, BOOST_TRIGGER_LAND_UNIT_LEVEL = 23, BOOST_TRIGGER_NAVAL_UNIT_LEVEL = 24, BOOST_TRIGGER_CONQUER_CITY = 25, BOOST_TRIGGER_HAVE_X_POLICY_SLOTS = 26, BOOST_TRIGGER_RECEIVE_DOW = 27, BOOST_TRIGGER_HAVE_X_LAND_UNITS = 28, BOOST_TRIGGER_EMPIRE_POPULATION = 29, BOOST_TRIGGER_CITY_POPULATION = 30, BOOST_TRIGGER_HAVE_X_WONDERS = 31, BOOST_TRIGGER_CREATE_PANTHEON = 32, BOOST_TRIGGER_HAVE_X_UNIQUE_SPECIALTY_DISTRICTS = 33, BOOST_TRIGGER_DISCOVER_CONTINENT = 34, BOOST_TRIGGER_MEET_X_CITY_STATES = 35, BOOST_TRIGGER_FOUND_RELIGION = 36, BOOST_TRIGGER_NUM_BARBS_KILLED = 37, BOOST_TRIGGER_REQUIERMENTSET = 38, BOOST_TRIGGER_CULTURVATE_CIVIC = 39, BOOST_TRIGGER_HAVE_POLICY_TYPE = 40, BOOST_TRIGGER_HAVE_BUILDING_MOUNTAIN = 41, BOOST_TRIGGER_HAVE_WONDER_PAST_X_ERA = 42, BOOST_TRIGGER_ARTIFACT_EXTRACTED = 43, BOOST_TRIGGER_HAVE_AN_ALLIANCE = 44, BOOST_TRIGGER_HAVE_X_CITIES_FOLLOWING_YOUR_RELIGION = 45, BOOST_TRIGGER_DISTRICT_APPEAL_LEVEL_MINIMUM_X = 46, BOOST_TRIGGER_HAVE_X_CORPS = 47, BOOST_TRIGGER_NONE_LATE_GAME_CRITICAL_TECH = 48, BOOST_TRIGGER_KILL_SPECIFIC_UNIT = 49, BOOST_TRIGGER_HAVE_RESEARCH_AGREEMENT = 50, BOOST_TRIGGER_CREATED_NATIONAL_PARK = 51, BOOST_TRIGGER_HAVE_X_THEMED_BUILDINGS = 52, BOOST_TRIGGER_DOW_CASUS_BELLI = 53, BOOST_TRIGGER_AIRBASE_FOREIGN_CONTINENT = 54, BOOST_TRIGGER_HAVE_X_GREAT_PEOPLE = 55, BOOST_TRIGGER_HAVE_MAJORITY_RELIGION = 56, BOOST_TRIGGER_TURN_NUMBER = 57, BOOST_TRIGGER_REVEAL_X_OF_RESOURCE = 58, BOOST_TRIGGER_SUZERAIN_X_CITY_STATES = 59, BOOST_TRIGGER_HAVE_UNIT_AND_IMPROVEMENT = 60, BOOST_TRIGGER_HAVE_X_ARMIES = 61, BOOST_TRIGGER_HAVE_ALLIANCE_LEVEL_X = 62, BOOST_TRIGGER_HAVE_GOVERNMENT_TIER = 63, NUM_BOOST_TRIGGERS = 64, };

} // namespace GameCore::Boost

namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Message { class Handle; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { class IRequirementSet; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Boost {

class Manager : public GameCore::Game::Component::IInstance {
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    static const uint GAME_BOOSTS = 2554706693;
    ::Types::Vector<GameCore::Message::Handle, ::Types::LinearAlloc::Default<1, 0> > m_handles;
    std::vector<std::tuple<GameCore::Message::Handle, std::shared_ptr<GameEffects::IRequirementSet> >, std::allocator<std::tuple<GameCore::Message::Handle, std::shared_ptr<GameEffects::IRequirementSet> > > > m_RequirementSets;
public:
    // XP2 declaration 0x283ea20
    static const GameCore::Boost::Manager & Get();
    // XP2 declaration 0x283ea40
    static GameCore::Boost::Manager & Edit();
    // XP2 declaration 0x283ea60
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x283eae0
    static GameCore::Boost::Manager * CreateComponent();
    // XP2 declaration 0x283eb90
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x2842120
    virtual void Uninitialize();
    // XP2 declaration 0x2842200
    virtual void Reset();
    // XP2 declaration 0x283eb70
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x283eb80
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2842870
    static bool HasBoost(const GameCore::Definition::TechnologyReference & kTech);
    // XP2 declaration 0x28428c0
    static bool HasBoost(const GameCore::Definition::CivicReference & kCivic);
    // XP2 declaration 0x2842910
    static bool CanTriggerThisBoost(const GameCore::Definition::BoostReference & kBoost, const GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2842cd0
    static int GetBoostValue(const GameCore::Definition::BoostReference & kBoost);
private:
    // XP2 declaration 0x2842570
    void TriggerBoost(const GameCore::Definition::BoostReference & kBoost, GameCore::Player::Instance * pkPlayer);
    // XP2 declaration 0x2842da0
    void CheckAirbaseForeignContinent(const GameCore::Map::Plot::Instance * plot, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2842ed0
    void CheckCoastalCity(const GameCore::City::Instance * city, bool bCopiedCity, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2842f40
    void CheckForTwoUnitTypes(const GameCore::Unit::Instance * newUnit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843050
    void CheckGoldAndUnit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843100
    void CheckGoldProfit(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843160
    void CheckGreatPersonCount(const GameCore::Unit::Instance * unit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28431c0
    void CheckKillSpecificUnit(const GameCore::Combat::Results & results, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843280
    void CheckKillWith(const GameCore::Combat::Results & results, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28433f0
    void CheckNumBarbKills(const GameCore::Combat::Results & results, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843570
    void CheckNumBuildings(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843620
    void CheckBuildingMountain(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843750
    void CheckDistrictMinAppeal(const GameCore::District::Instance * district, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843810
    void CheckNumCities(const GameCore::District::Instance * district, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843880
    void CheckNumDistricts(const GameCore::District::Instance * district, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843940
    void CheckNumImprovements(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes eImprovement, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28439b0
    void CheckNumLandUnits(const GameCore::Unit::Instance * unit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843a90
    void CheckNumCorps(const GameCore::Unit::Instance * unit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843a10
    void CheckNumArmies(const GameCore::Unit::Instance * unit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843af0
    void CheckNumPolicies(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843b50
    void CheckNumThemedBuildings(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843bb0
    void CheckNumTradeRoutes(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843c30
    void CheckNumWonders(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843c90
    void CheckWonderPastEra(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843d60
    void CheckUnitLevel(const GameCore::Unit::Instance * unit, GameCore::UnitPromotionTypes promotion, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843e10
    void CheckPercentCivsMetAndDistrict(GameCore::Player::Instance * pPlayerOne, GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843f20
    void CheckNumCityStatesMet(GameCore::Player::Instance * pPlayerOne, GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2843fb0
    void CheckNumCityStatesSuzerain(GameCore::Player::Instance * pPlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844010
    void CheckUniqueSpecialtyDistricts(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844070
    void CheckNationalPark(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord plotcoord, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28440a0
    void CheckNumCitiesFollowingYourReligion(GameCore::ReligionTypes religion, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844120
    void CheckTurnNumber(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844180
    void CheckResourceRevealed(const GameCore::Player::Instance * player, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844300
    void CheckUnitAndImprovement(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28444b0
    void OnBuildingConstructed(const GameCore::City::Instance * city, GameCore::BuildingTypes building, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844540
    void OnCampDestroyed(GameCore::ImprovementTypes camp, const GameCore::Unit::Instance * unit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28445a0
    void OnCityPopulationChanged(const GameCore::City::Instance * city, int change, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844630
    void OnCivsMet(GameCore::Player::Instance * pPlayerOne, GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844750
    void OnAllianceDeclared(const GameCore::Player::Instance * pPlayerOne, const GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28447e0
    void OnResearchAgreement(const GameCore::Player::Instance * pPlayerOne, const GameCore::Player::Instance * pPlayerTwo, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844690
    void OnDOW(const GameCore::Player::Instance * pInitiator, const GameCore::Player::Instance * pTarget, GameCore::WarTypes eWarType, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844870
    void OnEncounterUnit(GameCore::PlayerTypes ePlayer, GameCore::UnitTypes eUnit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x28448f0
    void OnImprovementConstructed(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes eImprovement, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844b60
    void OnResearchedTech(GameCore::PlayerTypes player, GameCore::TechTypes tech, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844bc0
    void OnCulturvatedCivic(GameCore::PlayerTypes player, GameCore::CivicTypes civic, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844c20
    void OnPolicyEnacted(GameCore::Player::Instance * pPlayer, GameCore::PolicyTypes policy, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844d50
    void OnUnitCreated(const GameCore::Unit::Instance * unit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844e40
    void OnArtifactExtracted(GameCore::Unit::Instance * unit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844e70
    void OnHaveMajorityReligion(GameCore::City::Instance * city, GameCore::ReligionTypes eReligion, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844ec0
    void OnContinentDiscovered(GameCore::PlayerTypes player, GameCore::ContinentTypes continent, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844ca0
    void TriggerFromPlayer(GameCore::PlayerTypes ePlayer, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844cd0
    void TriggerFromPlot(const GameCore::Map::Plot::Instance * plot, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844d20
    void TriggerFromUnit(const GameCore::Unit::Instance * unit, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844a40
    void PlayerResourceCheck(GameCore::Player::Instance * pPlayer, GameCore::ResourceTypes eResource, const GameCore::Map::Plot::Instance * pkPlot, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2844f00
    void HaveAllianceLevelNum(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2845060
    void CheckGovernmentTier(GameCore::Player::Instance * pPlayer, GameCore::GovernmentTypes eGovernment, const GameCore::Definition::BoostReference & kBoost);
    // XP2 declaration 0x2842230
    void RemoveRequirement(const GameEffects::RequirementSetReference & requirement);
    // XP2 declaration 0x2842390
    void PublishTelemetry(const GameCore::Player::Instance * player, const char * systemBoosted);
};

} // namespace GameCore::Boost
