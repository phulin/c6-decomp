#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Game::Climate { class AtmosphereModel; }
namespace GameCore::Game::Climate { class ClimateData; }
namespace GameCore::Game::Climate { class ClimateDataModel; }
namespace GameCore::Game::Climate { class Drought; }
namespace GameCore::Game::Climate { class DroughtModel; }
namespace GameCore::Game::Climate { class OneOff; }
namespace GameCore::Game::Climate { class ResourceModel; }
namespace GameCore::Game::Climate { class SeaLevelModel; }
namespace GameCore::Game::Climate { class Storm; }
namespace GameCore::Game::Climate { class StormModel; }
namespace GameCore::Game { struct HistoricalEvent; }
namespace GameCore::Game { class IInstance; }
namespace GameCore::Game { class Instance; }
namespace GameCore::Game { struct PossibleEvent; }
namespace GameCore::Map::Plot { class Instance; }
namespace Serialization { class IStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "GameCore/DeforestationTypes.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/Game/Climate/ClimateDataHandler.hpp"
#include "GameCore/Game/Climate/PlotIndexVector.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/Component/VisualStateSequence.hpp"
#include "GameCore/Game/CreateComponentFunc.hpp"
#include "GameCore/Game/PossibleEventList.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "GameCore/RealismSettingTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/ResourceUsageType.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "String/Basic.hpp"
#include "uint.hpp"

namespace GameCore::Game::Climate { class Manager; }
namespace Serialization {
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::Game::Climate::Manager &);
}

namespace GameCore::Game::Climate {

class Manager : public GameCore::Game::Component::IInstance {
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::Game::Climate::Manager &);
protected:
    static uint ms_uiComponentIndex;
    static uint ms_uiComponentID;
private:
    static const uint GAME_CLIMATE = 1015897953;
    FAutoArchiveClassContainer<GameCore::Game::Climate::Manager> m_syncArchive;
    GameCore::Game::Climate::ClimateDataHandler m_kValues;
public:
    // XP2 declaration 0x296ae80
    static const GameCore::Game::Climate::Manager & Get();
    // XP2 declaration 0x296aea0
    static GameCore::Game::Climate::Manager & Edit();
    // XP2 declaration 0x296aec0
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x296af40
    static GameCore::Game::Climate::Manager * CreateComponent();
    // XP2 declaration 0x296afb0
    Manager();
    // XP2 declaration 0x296b090
    // XP2 declaration 0x296b0c0
    virtual ~Manager() = default;
    Manager(const GameCore::Game::Climate::Manager &);
    GameCore::Game::Climate::Manager & operator=(const GameCore::Game::Climate::Manager &);
    // XP2 declaration 0x296b0e0
    virtual void Initialize(GameCore::Game::IInstance * pkParent);
    // XP2 declaration 0x296b100
    virtual void Uninitialize();
    // XP2 declaration 0x296b110
    virtual void Reset();
    // XP2 declaration 0x296b120
    virtual bool RestoreVisualState(GameCore::Game::Component::VisualStateSequence eSequence);
    // XP2 declaration 0x296b470
    virtual void DoTurn();
    const GameCore::Game::Instance & GetParent() const;
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2730cc0
    const GameCore::Game::Climate::ClimateData & GetValues() const;
    // XP2 declaration 0x2730900
    const GameCore::Game::Climate::ClimateDataModel & GetClimateModel() const;
    // XP2 declaration 0x2c87b40
    const GameCore::Game::Climate::SeaLevelModel & GetSeaLevelModel() const;
    // XP2 declaration 0x2c87b90
    const GameCore::Game::Climate::AtmosphereModel & GetAtmosphereModel() const;
    // XP2 declaration 0x2a13520
    const GameCore::Game::Climate::ResourceModel & GetResourceModel() const;
    // XP2 declaration 0x213d1c0
    const GameCore::Game::Climate::StormModel & GetStormModel() const;
    // XP2 declaration 0x21d5d20
    const GameCore::Game::Climate::DroughtModel & GetDroughtModel() const;
    // XP2 declaration 0x29722a0
    void ContinueEvents();
    // XP2 declaration 0x29724d0
    void SendNotifications();
    // XP2 declaration 0x2430380
    int GetClimateChangeLevel() const;
    // XP2 declaration 0x2974490
    int GetClimateChangeFromRealism() const;
    int GetClimateChangeFromTemperature() const;
    // XP2 declaration 0x2974420
    int GetClimateChangeForLastSeaLevelEvent() const;
    // XP2 declaration 0x2974580
    void SetClimateChangeForLastSeaLevelEvent(int iLevel);
    // XP2 declaration 0x2974520
    int GetSeverityForLastSeaLevelEvent() const;
    // XP2 declaration 0x2974590
    void SetSeverityForLastSeaLevelEvent(int iLevel);
    // XP2 declaration 0x29746f0
    float GetTemperatureChange() const;
    // XP2 declaration 0x2a13500
    int GetTotalCO2Footprint() const;
    // XP2 declaration 0x242d2e0
    int GetPlayerCO2Footprint(GameCore::PlayerTypes ePlayer, bool bLastTurn) const;
    // XP2 declaration 0x2939330
    int GetPlayerThisTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2939350
    int GetPlayerLastTurnCO2(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2939390
    int GetLastTurnAverageCO2() const;
    // XP2 declaration 0x2939370
    int GetLastTurnWorstCO2() const;
    int GetTilesFlooded() const;
    // XP2 declaration 0x2df1f60
    void ChangeTilesFlooded(int iDelta);
    int GetTilesSubmerged() const;
    // XP2 declaration 0x2df1f80
    void ChangeTilesSubmerged(int iDelta);
    int GetTotalForestedTiles() const;
    int GetTurnFirstResourceConsumed() const;
    int GetCumulativeDeforestationPoints() const;
    // XP2 declaration 0x29743f0
    int GetCO2FootprintModifier() const;
    GameCore::DeforestationTypes GetDeforestationType() const;
    int GetNextIceLossTurns() const;
    int GetNextSeaLevelRiseTurns() const;
    bool HaltFloodFertility() const;
    // XP2 declaration 0x2974ab0
    bool HaltStormFertility() const;
    // XP2 declaration 0x2974b30
    int GetFertilityRemovalChance() const;
    int GetPlayerResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const;
    int GetPlayerRawResourceConsumption(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const;
    int GetPlayerResourceCO2Footprint(GameCore::PlayerTypes, GameCore::ResourceTypes, bool) const;
    // XP2 declaration 0x296be00
    void ConsumeResource(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource, int iAmount, GameCore::ResourceUsageType eUsageType);
    // XP2 declaration 0x296c310
    void ResetPlayerTurnResourceConsumption(GameCore::PlayerTypes ePlayer);
    int GetPlayerCarbonSequestered(GameCore::PlayerTypes) const;
    // XP2 declaration 0x296c380
    void SequesterCarbon(GameCore::PlayerTypes ePlayer, int iAmount);
    // XP2 declaration 0x296bc30
    int GetCurrentTurnDeforestationPoints();
    // XP2 declaration 0x296c4c0
    int GetFloodBarrierCostMultiplier(const GameCore::City::Instance * pkCity, int iMultiplierPerTile, int iMultiplierPerSeaLevel) const;
    // XP2 declaration 0x296c600
    void TriggerEvent(GameCore::Game::PossibleEvent & kEvent, GameCore::Game::HistoricalEvent & kThisTurnEvent);
    // XP2 declaration 0x2970890
    int PopulatePossibleEvents(GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent, float fOccurrences, GameCore::Game::PossibleEventList * pkEventList, GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList, int & iClimateIncreasedWeight) const;
    // XP2 declaration 0x29710f0
    int GetNextStormPlot(GameCore::Game::PossibleEvent & kEvent, int iCurrentLocation, int & iMovesRemaining);
    // XP2 declaration 0x296d9a0
    GameCore::DirectionTypes GetStormDirection(int iCurrentLocation);
    // XP2 declaration 0x296d840
    int ChooseStormStartPlot(GameCore::Game::PossibleEvent & kEvent);
    // XP2 declaration 0x29712e0
    int ScoreStormPlot(GameCore::Game::PossibleEvent & kEvent, const GameCore::Map::Plot::Instance * pkCandidatePlot, int iRequiredTiles, int iSpacing) const;
    // XP2 declaration 0x29712d0
    bool IsTerrainValid(GameCore::Game::PossibleEvent & kEvent, GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x296d790
    bool IsTerrainValid(GameCore::RandomEventTypes eEventType, GameCore::TerrainTypes eTerrain) const;
    // XP2 declaration 0x29718e0
    bool IsFeatureValid(GameCore::Game::PossibleEvent & kEvent, GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x29718f0
    bool IsFeatureValid(GameCore::RandomEventTypes eEventType, GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x296db70
    void ApplyStormEffects(GameCore::Game::Climate::Storm & kStorm, int iTurnStrength, int & iTilesDamaged, int & iPopLost, int & iUnitsLost, int & iFertilityAdded);
    // XP2 declaration 0x296e330
    void SendNotification(const GameCore::Game::Climate::Storm & kStorm, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x29709d0
    int GetScaledWeightForMap(int iInitialWeight) const;
    // XP2 declaration 0x296daf0
    ::String::Basic GetStormName(int iPlotIndex);
    // XP2 declaration 0x2971a50
    GameCore::PlayerTypes GetStormNearestPlayer(int iPlotIndex);
    // XP2 declaration 0x29719e0
    ::String::Basic GetDirectionString(GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x296ed60
    int ChooseDroughtStartPlot(GameCore::Game::PossibleEvent & kEvent);
    // XP2 declaration 0x2972030
    int ScoreDroughtPlot(GameCore::Game::PossibleEvent & kEvent, const GameCore::Map::Plot::Instance * pkCandidatePlot, int iRequiredTiles, int iSpacing) const;
    // XP2 declaration 0x296f0e0
    void ApplyDroughtEffects(GameCore::Game::Climate::Drought & kDrought, int & iTilesDamaged, int & iPopLost, int & iUnitsLost, int & iFertilityAdded);
    // XP2 declaration 0x296f010
    GameCore::Game::Climate::PlotIndexVector ComputeDroughtPlots(GameCore::Game::Climate::Drought & kDrought) const;
    // XP2 declaration 0x296ece0
    bool IsValidDroughtTile(GameCore::RandomEventTypes eEventType, const GameCore::Map::Plot::Instance * pkCandidatePlot) const;
    // XP2 declaration 0x296f3c0
    void SendNotification(const GameCore::Game::Climate::Drought & kDrought, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x296eea0
    ::String::Basic GetDroughtName(int iPlotIndex);
    // XP2 declaration 0x296f860
    int ChooseOneOffStartPlot(const GameCore::Game::PossibleEvent & kEvent) const;
    // XP2 declaration 0x2972170
    int ScoreOneOffPlot(const GameCore::Game::PossibleEvent & kEvent, const GameCore::Map::Plot::Instance * pkPlot, int iRequiredTiles, int iSpacing) const;
    // XP2 declaration 0x296f7c0
    bool IsValidOneOffTile(GameCore::RandomEventTypes eEventType, const GameCore::Map::Plot::Instance * pkCandidatePlot) const;
    // XP2 declaration 0x296f9c0
    GameCore::Game::Climate::PlotIndexVector ComputeOneOffPlots(const GameCore::Game::Climate::OneOff & kOneOff, int iPlotIndex) const;
    // XP2 declaration 0x296faf0
    void ApplyOneOffEffects(const GameCore::Game::Climate::OneOff & kOneOff, int & iTilesDamaged, int & iPopLost, int & iUnitsLost, int & iFertilityAdded);
    // XP2 declaration 0x2970410
    void SendNotification(const GameCore::Game::Climate::OneOff & kOneOff, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x296fae0
    ::String::Basic GetOneOffName(int iPlotIndex);
    // XP2 declaration 0x29713c0
    bool FindRequiredTilesAroundPlot(const GameCore::Map::Plot::Instance * pkPlot, uint iRequiredTiles, std::function<bool (const GameCore::Map::Plot::Instance *)> f_ValidateSingleTile, GameCore::Game::Climate::PlotIndexVector & kFoundTiles) const;
private:
    // XP2 declaration 0x2972300
    void DoActiveOneOffs();
    // XP2 declaration 0x2970a50
    void MoveActiveStorms();
    // XP2 declaration 0x2971c10
    void CheckForEndingDroughts();
    // XP2 declaration 0x29735b0
    GameCore::Game::Climate::ClimateData & EditValues();
    // XP2 declaration 0x2972150
    void InitializeLists();
    // XP2 declaration 0x2967930
    void PostUnserialize();
};

} // namespace GameCore::Game::Climate
