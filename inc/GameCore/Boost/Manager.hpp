#pragma once

#include "Libraries.hpp"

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

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/ContinentTypes.hpp"
#include "GameCore/Definition/BoostReference.hpp"
#include "GameCore/Definition/CivicReference.hpp"
#include "GameCore/Definition/TechnologyReference.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/UnitPromotionTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/WarTypes.hpp"
#include "GameEffects/RequirementSetReference.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
