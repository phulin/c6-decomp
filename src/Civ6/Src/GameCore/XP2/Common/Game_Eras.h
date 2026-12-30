#pragma once

#include <EASTL/vector.h>

class AutoVariableString;
namespace GameCore::Cache::Game { class Eras; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Game_ComponentAccessor.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Game { class Eras; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::Game::Eras &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Eras &);
}

namespace GameCore::Game {

class Eras : public GameCore::Game::Component::IInstance {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::Game::Eras &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Eras &);
    friend class GameCore::Cache::Game::Eras;
public:
    struct PlayerScores;
    struct PlayerChoices;
    struct PlayerThresholds;
    enum class EraScoreTypes : int { PRIDE_MOMENT = 0, TECH_BOOST = 1, CIVIC_BOOST = 2, CITY_RELIGION_CONVERSIONS = 3, DISTRICT_CONSTRUCTIONS = 4, CORPS_KILLED = 5, ARMY_KILLED = 6, NON_BARBARIAN_UNIT_KILLS = 7, TRADE_ROUTE_COMPLETIONS = 8, MAP_DISCOVERIES = 9, NON_BARBARIAN_UNIT_SEA_KILLS = 10, SCIENCE_BUILDING_CONSTRUCTIONS = 11, CULTURE_BUILDING_CONSTRUCTIONS = 12, AERODROME_BUILDING_CONSTRUCTIONS = 13, INDUSTRIAL_BUILDING_CONSTRUCTIONS = 14, SPY_SUCCESSFUL_MISSIONS = 15, ARTIFACT_EXTRACTIONS = 16, GREAT_PEOPLE_EARNED = 17, CURRENT_TECH = 18, CURRENT_CIVIC = 19, NON_BARBARIAN_UNITS_KILLED_BY_GDR = 20, UNIT_PROMOTIONS_EARNED = 21, NUM_ERA_SCORE_TYPES = 22, };
private:
    using EraScores = eastl::vector<int, eastl::allocator>;
    using CommemorateOptions = eastl::vector<GameCore::CommemorationTypes, eastl::allocator>;
    using ComplimentOptions = eastl::vector<int, eastl::allocator>;
    using ActiveCommemorations = eastl::vector<GameCore::CommemorationTypes, eastl::allocator>;
public:
    enum class ThresholdShiftTypes : int { CITIES = 0, UNHAPPY_CITIES = 1, GOVERNMENT = 2, INCOMPLETE_TECH = 3, INCOMPLETE_CIVIC = 4, INCOMPLETE_OLD_TECH = 5, INCOMPLETE_OLD_CIVIC = 6, PAST_GOLDEN_AGES = 7, PAST_DARK_AGES = 8, ANARCHY = 9, ERA_DEFINED = 10, NUM_THRESHOLD_SHIFT_TYPES = 11, };
private:
    using ThresholdShifts = eastl::vector<int, eastl::allocator>;
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
public:
    struct PlayerScores {
        GameCore::Game::Eras::EraScores vEraScores;
        int iEraScorePerTechBoost;
        int iEraScorePerCivicBoost;
        int iEraScorePerCurrentTech;
        int iEraScorePerCurrentCivic;
        int iEraScorePerCityReligionConversion;
        int iEraScorePerDistrictConstructed;
        int iEraScorePerNonBarbarianUnitKilled;
        int iEraScorePerCorpsKilled;
        int iEraScorePerArmyKilled;
        int iEraScorePerTradeRouteCompleted;
        int iEraScorePerContinentDiscovered;
        int iEraScorePerNaturalWonderDiscovered;
        int iEraScorePerNonBarbarianUnitSeaKilled;
        int iEraScorePerScienceBuildingConstructed;
        int iEraScorePerCultureBuildingConstructed;
        int iEraScorePerAerodromeBuildingConstructed;
        int iEraScorePerIndustrialBuildingConstructed;
        int iEraScorePerSpySuccessfulMission;
        int iEraScorePerArtifactExtracted;
        int iEraScorePerGreatPersonEarned;
        int iEraScorePerNonBarbarianUnitKilledByGDR;
        int iEraScorePerUnitPromotionEarned;
        // XP2 declaration 0x29941d0
        PlayerScores();
        // XP2 declaration 0x2994200
        void Reset();
        // XP2 declaration 0x2994250
        int GetTotalScore() const;
        // XP2 declaration 0x2994290
        ::String::Basic GetLogString() const;
        // XP2 declaration 0x29943c0
        AutoVariableString toString() const;
    };
    struct PlayerChoices {
        GameCore::Game::Eras::CommemorateOptions vCommemorateOptions;
        GameCore::Game::Eras::ComplimentOptions vComplimentOptions;
        GameCore::Game::Eras::ActiveCommemorations vActiveCommemorations;
        int iNumAllowedCommemorations;
        // XP2 declaration 0x2994540
        PlayerChoices();
        // XP2 declaration 0x2994590
        void Reset();
        // XP2 declaration 0x29945c0
        AutoVariableString toString() const;
    };
    struct PlayerThresholds {
        int iGoldenAgeBaseThreshold;
        int iDarkAgeBaseThreshold;
        int iBaseline;
        GameCore::Game::Eras::ThresholdShifts vThresholdShifts;
        // XP2 declaration 0x29946a0
        PlayerThresholds();
        // XP2 declaration 0x29946e0
        void Reset();
        // XP2 declaration 0x2994790
        int GetGoldenAgeThreshold() const;
        // XP2 declaration 0x29947e0
        int GetDarkAgeThreshold() const;
        // XP2 declaration 0x2994830
        int GetBaseline() const;
        // XP2 declaration 0x2994720
        void SetBaseline(int iValue);
        // XP2 declaration 0x2994840
        AutoVariableString toString() const;
    };
    static const int GAME_ERAS_LOGGING = 1086854627;
private:
    static const uint GAME_ERA_MOMENTS_LOG_ID = 2969707966;
    FAutoArchiveClassContainer<GameCore::Game::Eras> m_syncArchive;
    FAutoVariable<GameCore::EraTypes, GameCore::Game::Eras> m_eCurrentGameEra;
    FAutoVariable<int, GameCore::Game::Eras> m_iCurrentEraStartTurn;
    FAutoVariable<int, GameCore::Game::Eras> m_iNextEraCountdown;
    FAutoVariable<bool, GameCore::Game::Eras> m_bPlayerErasChanged;
    FAutoVariable<bool, GameCore::Game::Eras> m_bStartingThresholdsCalculated;
    FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::Eras> m_vCurrentGoldenAges;
    FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::Eras> m_vCurrentDarkAges;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras> m_vSuperGoldenAgeCredits;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras> m_vAlwaysAllowCommemorationQuestCounts;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras> m_vExtraEraScorePerPrideMoment;
    FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::Eras> m_vMinScoreForExtraEraScore;
    FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>, GameCore::Game::Eras> m_vCurrentScores;
    FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>, GameCore::Game::Eras> m_vPreviousScores;
    FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerScores, eastl::allocator>, GameCore::Game::Eras> m_vPreviousPreviousScores;
    FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerChoices, eastl::allocator>, GameCore::Game::Eras> m_vCurrentChoices;
    FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerThresholds, eastl::allocator>, GameCore::Game::Eras> m_vCurrentThresholds;
    FAutoVariable<eastl::vector<GameCore::Game::Eras::PlayerThresholds, eastl::allocator>, GameCore::Game::Eras> m_vPreviousThresholds;
    GameCore::Message::Handle m_kOnTechnologyBoostTriggeredHandle;
    GameCore::Message::Handle m_kOnCivicBoostTriggeredHandle;
    GameCore::Message::Handle m_kOnTechnologyResearchedHandle;
    GameCore::Message::Handle m_kOnCivicCulturevatedHandle;
    GameCore::Message::Handle m_kOnCityChangesReligionHandle;
    GameCore::Message::Handle m_kOnDistrictConstructedHandle;
    GameCore::Message::Handle m_kOnCombatOccurredHandle;
    GameCore::Message::Handle m_kOnTradeRouteEndedHandle;
    GameCore::Message::Handle m_kOnFindNewContinentHandle;
    GameCore::Message::Handle m_kOnFindWonderHandle;
    GameCore::Message::Handle m_kOnAchieveMomentHandle;
    GameCore::Message::Handle m_kOnBuildingConstructedHandle;
    GameCore::Message::Handle m_kOnSpyDisruptRocketry;
    GameCore::Message::Handle m_kOnSpyGreatWorkHeist;
    GameCore::Message::Handle m_kOnSpyRecruitPartisans;
    GameCore::Message::Handle m_kOnSpySabotageProduction;
    GameCore::Message::Handle m_kOnSpySiphonFunds;
    GameCore::Message::Handle m_kOnSpyStealTechBoost;
    GameCore::Message::Handle m_kOnSpyFabricateScandal;
    GameCore::Message::Handle m_kOnSpyFomentUnrest;
    GameCore::Message::Handle m_kOnSpyNeutralizeGovernor;
    GameCore::Message::Handle m_kOnSpyBreachDam;
    GameCore::Message::Handle m_kOnArtifactExtracted;
    GameCore::Message::Handle m_kOnGreatPersonCreated;
    GameCore::Message::Handle m_kOnTeamVictorious;
    GameCore::Message::Handle m_kOnPromotionEarned;
public:
    // XP2 declaration 0x29948b0
    static const GameCore::Game::Eras & Get();
    // XP2 declaration 0x29948d0
    static GameCore::Game::Eras & Edit();
    // XP2 declaration 0x29948f0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2994970
    static GameCore::Game::Eras * CreateComponent();
    // XP2 declaration 0x29949e0
    Eras();
    Eras(const GameCore::Game::Eras &);
    GameCore::Game::Eras & operator=(const GameCore::Game::Eras &);
    // XP2 declaration 0x2995540
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x29962c0
    virtual void Uninitialize();
    // XP2 declaration 0x2999ec0
    virtual void Reset();
    // XP2 declaration 0x2996600
    const GameCore::Game::Instance * GetParent() const;
    // XP2 declaration 0x299aa40
    GameCore::Game::Instance * EditParent();
    // XP2 declaration 0x20de3f0
    GameCore::EraTypes GetCurrentEra() const;
    // XP2 declaration 0x274c3c0
    int GetCurrentEraStartTurn() const;
    // XP2 declaration 0x2996430
    int GetCurrentEraMinimumEndTurn() const;
    // XP2 declaration 0x29964f0
    int GetCurrentEraMaximumEndTurn() const;
    // XP2 declaration 0x2996610
    int GetCurrentEraNumPlayersMoreAdvanced() const;
    // XP2 declaration 0x29966c0
    int GetCurrentEraNumPlayersAsOrLessAdvanced() const;
    int GetNextEraCountdown() const;
    // XP2 declaration 0x29966f0
    bool HasGoldenAge(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2996730
    bool HasHeroicGoldenAge(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29967a0
    bool HasDarkAge(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29967e0
    void GetPlayerCommemorateChoices(GameCore::PlayerTypes ePlayer, GameCore::Game::Eras::CommemorateOptions & vChoices) const;
    // XP2 declaration 0x2996830
    void GetPlayerComplimentChoices(GameCore::PlayerTypes ePlayer, eastl::vector<int, eastl::allocator> & vChoices) const;
    // XP2 declaration 0x2996880
    int GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29968d0
    int GetPlayerPreviousScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2996920
    bool HasActiveCommemoration(GameCore::PlayerTypes ePlayer, GameCore::CommemorationTypes eCommemoration) const;
    // XP2 declaration 0x29969a0
    void GetPlayerActiveCommemorations(GameCore::PlayerTypes ePlayer, GameCore::Game::Eras::ActiveCommemorations & vCommemorations) const;
    // XP2 declaration 0x29969f0
    int GetPlayerNumAllowedCommemorations(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2996a30
    int GetPlayerGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2996a80
    int GetPlayerDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2996ad0
    int GetPlayerPreviousGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2996b20
    int GetPlayerPreviousDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2996b70
    bool IsPlayerAlwaysAllowedCommemorationQuest(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2996bb0
    void ChangeExtraScorePerPrideMoment(GameCore::PlayerTypes ePlayer, int iDelta);
    // XP2 declaration 0x2996c00
    int GetExtraScorePerPrideMoment(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2996c40
    void SetMinScoreForExtraEraScore(GameCore::PlayerTypes ePlayer, int iNewValue);
    // XP2 declaration 0x2996c90
    int GetMinScoreForExtraEraScore(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x21d5c00
    static int GetThresholdShiftFromGovernment(GameCore::GovernmentTypes eGovernment);
    // XP2 declaration 0x2996cd0
    virtual void DoTurn();
    // XP2 declaration 0x2998080
    void ChangeEraScore(GameCore::PlayerTypes ePlayer, int iAmount, GameCore::Game::Eras::EraScoreTypes eScoreType);
    // XP2 declaration 0x2998cd0
    void ChangePlayerEraScorePerTechBoost(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2998d40
    void ChangePlayerEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2998db0
    void ChangePlayerEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2998e20
    void ChangePlayerEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2998e90
    void ChangePlayerEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2998f00
    void ChangePlayerEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2998f70
    void ChangePlayerEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2998fe0
    void ChangePlayerEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x29990c0
    void ChangePlayerEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2999130
    void ChangePlayerEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x29991a0
    void ChangePlayerEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2999050
    void ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2999210
    void ChangePlayerEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2999280
    void ChangePlayerEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x29992f0
    void ChangePlayerEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2999360
    void ChangePlayerEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x29993d0
    void ChangePlayerEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2999440
    void ChangePlayerEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x29994b0
    void ChangePlayerEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2999520
    void ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2999590
    void ChangePlayerEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2999b40
    void Commemorate(GameCore::PlayerTypes ePlayer, GameCore::CommemorationTypes eCommemoration);
    // XP2 declaration 0x2999d50
    void ComplimentPrideMoment(GameCore::PlayerTypes ePlayer, int iMomentID);
    // XP2 declaration 0x2999e70
    void ChangePlayerAlwaysAllowedCommemorationQuestCount(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x2999600
    int GetPlayerEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999640
    int GetPlayerEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999680
    int GetPlayerEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29996c0
    int GetPlayerEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999700
    int GetPlayerEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999740
    int GetPlayerEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999780
    int GetPlayerEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29997c0
    int GetPlayerEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999840
    int GetPlayerEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999880
    int GetPlayerEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29998c0
    int GetPlayerEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999800
    int GetPlayerEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999940
    int GetPlayerEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999900
    int GetPlayerEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999980
    int GetPlayerEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x29999c0
    int GetPlayerEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999a00
    int GetPlayerEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999a40
    int GetPlayerEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999a80
    int GetPlayerEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999ac0
    int GetPlayerEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2999b00
    int GetPlayerEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const;
private:
    // XP2 declaration 0x2997890
    bool IsReadyForTransition();
    GameCore::EraTypes CalculateCurrentEra() const;
    // XP2 declaration 0x29961d0
    void SetCurrentEra(GameCore::EraTypes eEra);
    // XP2 declaration 0x299a2a0
    void SetGoldenAge(GameCore::PlayerTypes ePlayer, bool bIsGoldenAge);
    // XP2 declaration 0x299a320
    void SetDarkAge(GameCore::PlayerTypes ePlayer, bool bIsDarkAge);
    // XP2 declaration 0x2997bf0
    void DoGoldenAgesAndDarkAges(GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra);
    // XP2 declaration 0x299a3a0
    void HandleDarkAgeCityLoss(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x2997ad0
    void UncommemorateAll(GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x29972b0
    void RecalculateThresholdShifts(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eCurrentEra);
    // XP2 declaration 0x2995590
    void SubscribeToSignals();
    // XP2 declaration 0x29962e0
    void UnsubscribeFromSignals();
    // XP2 declaration 0x2996140
    void InitializeLogging();
    // XP2 declaration 0x2997910
    void LogTopGlobalMoments(GameCore::EraTypes eEra, const GameCore::Game::History::MomentList & vMoments);
    // XP2 declaration 0x299a620
    void LogGoldenAgesAndDarkAges(GameCore::EraTypes eEra, const eastl::vector<bool, eastl::allocator> & vPreviousGoldenAges, const eastl::vector<bool, eastl::allocator> & vPreviousDarkAges);
    // XP2 declaration 0x299ab90
    void LogPrideMoment(int momentId, GameCore::MomentTypes momentType, GameCore::PlayerTypes player);
    // XP2 declaration 0x2998b70
    void SendQuestRecordedNotification(GameCore::PlayerTypes ePlayer, Localization::String szEra, GameCore::Game::Eras::EraScoreTypes eScore);
};

} // namespace GameCore::Game

namespace Serialization {

// XP2 declaration 0x2993570
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Eras::PlayerScores & readFrom);
// XP2 declaration 0x2993ae0
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Eras::PlayerChoices & readFrom);
// XP2 declaration 0x2993c70
::Serialization::OStream & operator<<(::Serialization::OStream & saveTo, const GameCore::Game::Eras::PlayerThresholds & readFrom);
// XP2 declaration 0x29936b0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Eras::PlayerScores & writeTo);
// XP2 declaration 0x2993b40
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Eras::PlayerChoices & writeTo);
// XP2 declaration 0x2993cd0
::Serialization::IStream & operator>>(::Serialization::IStream & loadFrom, GameCore::Game::Eras::PlayerThresholds & writeTo);

} // namespace Serialization

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x20de3f0
inline GameCore::EraTypes Eras::GetCurrentEra() const {
    return m_eCurrentGameEra.get();
}

// Linux XP2 RVA 0x274c3c0
inline int Eras::GetCurrentEraStartTurn() const {
    return m_iCurrentEraStartTurn.get();
}

} // namespace GameCore::Game

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "CivTech/Libs/Types/Types_Vector.h"
namespace GameCore::Game {
inline int Eras::GetThresholdShiftFromGovernment(GameCore::GovernmentTypes) { return 0; }
}

namespace GameCore::Game {

inline int ShiftAgeThreshold(int base, const eastl::vector<int>& shifts) {
    unsigned total = base;
    for (int shift : shifts) total += shift;
    const int result = static_cast<int>(total);
    return result < 0 ? 0 : result;
}

} // namespace GameCore::Game

// XP2 declaration 0x299adf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerScores & readFrom);
// XP2 declaration 0x299ae40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerChoices & readFrom);
// XP2 declaration 0x299ae90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerThresholds & readFrom);
