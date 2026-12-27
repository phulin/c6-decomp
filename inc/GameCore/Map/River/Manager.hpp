#pragma once

#include "Libraries.hpp"

namespace GameCore::Game { struct HistoricalEvent; }
namespace GameCore::Game { struct PossibleEvent; }
namespace GameCore::Map { class IInstance; }
namespace GameCore::Map::River { struct Flood; }
namespace GameCore::Map::River { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::XP2::Map { class Instance; }
namespace Localization { class String; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FAutoArchiveClassContainer.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Game/PossibleEventList.hpp"
#include "GameCore/Map/Component/IInstance.hpp"
#include "GameCore/Map/CreateComponentFunc.hpp"
#include "GameCore/Map/River/NamedRiverTypesVector.hpp"
#include "GameCore/Map/River/PlotIndexVector.hpp"
#include "GameCore/Map/River/RiverDataModel.hpp"
#include "GameCore/Map/River/RiverID.hpp"
#include "GameCore/Map/River/RiverIDVector.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "GameCore/RealismSettingTypes.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "uint.hpp"

namespace GameCore::Map::River {

class Manager : public GameCore::Map::Component::IInstance {
protected:
    static uint ms_uiComponentIndex;
    FAutoArchiveClassContainer<GameCore::Map::River::Manager> m_syncArchive;
    GameCore::Map::River::RiverDataModel m_kValues;
public:
    // XP2 declaration 0x2de46c0
    static const GameCore::Map::River::Manager & Get();
    // XP2 declaration 0x2de61f0
    static const GameCore::Map::River::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de6210
    static const GameCore::Map::River::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2de6230
    static GameCore::Map::River::Manager & Edit();
    // XP2 declaration 0x2de6250
    static GameCore::Map::River::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de6270
    static GameCore::Map::River::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2de6290
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2de6300
    static GameCore::Map::River::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de9f60
    const GameCore::XP2::Map::Instance & GetParent() const;
    GameCore::XP2::Map::Instance & EditParent();
    // XP2 declaration 0x2de6380
    Manager(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de6420
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2de6430
    virtual void Uninitialize();
    // XP2 declaration 0x2de6440
    virtual void Reset();
    // XP2 declaration 0x2de67b0
    virtual void DoTurn();
    // XP2 declaration 0x2de6450
    virtual bool Read(::Serialization::IStream & loadFrom, uint uiBlockSize);
    // XP2 declaration 0x2de66e0
    virtual bool Write(::Serialization::OStream & saveTo) const;
    // XP2 declaration 0x21d6940
    const GameCore::Map::River::RiverDataModel & GetRiverModel() const;
    // XP2 declaration 0x2de6920
    GameCore::Map::River::Instance * AddRiver(int iRiverID);
    // XP2 declaration 0x2de68c0
    GameCore::Map::River::Instance * AppendRiver();
    // XP2 declaration 0x2de6bf0
    void AddRiverEdge(int iPlotIndexA, int iPlotIndexB, int iRiverID);
    // XP2 declaration 0x2de6dd0
    void AddRiverEdge(int iPlotIndex, GameCore::DirectionTypes eDirection, int iRiverID);
    // XP2 declaration 0x2de6e70
    void AddRiverEdge(GameCore::PlotCoord kCoordA, GameCore::PlotCoord kCoordB, int iRiverID);
    // XP2 declaration 0x2de6ed0
    void AddRiverEdge(GameCore::PlotCoord kCoord, GameCore::DirectionTypes eDirection, int iRiverID);
    // XP2 declaration 0x2de6c50
    void InsertRiverEdge(int iPlotIndexA, int iPlotIndexB, int iRiverID, int iIndex);
    // XP2 declaration 0x2de6e30
    void InsertRiverEdge(int iPlotIndex, GameCore::DirectionTypes eDirection, int iRiverID, int iIndex);
    // XP2 declaration 0x2de6f40
    void InsertRiverEdge(GameCore::PlotCoord kCoordA, GameCore::PlotCoord kCoordB, int iRiverID, int iIndex);
    // XP2 declaration 0x2de6fa0
    void RemoveRiverEdge(int iPlotIndexA, int iPlotIndexB, int iRiverID);
    // XP2 declaration 0x2de7130
    void RemoveRiverEdge(GameCore::PlotCoord kCoordA, GameCore::PlotCoord kCoordB, int iRiverID);
    // XP2 declaration 0x2de7190
    void RemoveRiverEdge(int iPlotIndex, GameCore::DirectionTypes eDirection, int iRiverID);
    // XP2 declaration 0x2de6a80
    bool RemoveRiver(int iRiverID);
    // XP2 declaration 0x2de71d0
    void DiscoverRiver(int iPlotIndex, GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2de7540
    void GenerateFloodplains(bool bRiversStartInland, int iMinSize, int iMaxSize, GameCore::Map::River::PlotIndexVector * pkOutput);
    // XP2 declaration 0x2de7a40
    void RestoreFloodplains();
    // XP2 declaration 0x2de7c60
    int PopulatePossibleEvents(GameCore::RealismSettingTypes eRealism, GameCore::RandomEventTypes eEvent, float fOccurrences, GameCore::Game::PossibleEventList * pkEventList, GameCore::Utilities::WeightedVector<int, 1> * pkWeightedList, int & iClimateIncreasedWeight);
    // XP2 declaration 0x2de7e60
    void TriggerEvent(GameCore::Game::PossibleEvent & kEvent, GameCore::Game::HistoricalEvent & kThisTurnEvent);
    // XP2 declaration 0x2de8010
    bool FloodRiver(GameCore::NamedRiverTypes eRiver, GameCore::RandomEventTypes eEvent, GameCore::PlayerTypes & eMitigatingPlayer, int & iTilesDamaged, int & iPopLost, int & iUnitsLost);
    // XP2 declaration 0x2de8410
    void SpreadYields(GameCore::NamedRiverTypes eRiver, GameCore::RandomEventTypes eEvent, bool bMitigated, int & iFertilityAdded);
    // XP2 declaration 0x2de95e0
    void DamageAllStructures(GameCore::NamedRiverTypes eRiver);
    // XP2 declaration 0x2de8600
    void SendNotification(GameCore::NamedRiverTypes eRiver, GameCore::RandomEventTypes eEvent, bool bMitigated, int iTilesDamaged, int iPopLost, int iUnitsLost, int iFertilityAdded);
    // XP2 declaration 0x2d66fc0
    uint GetNumRivers() const;
    // XP2 declaration 0x2d66fd0
    const GameCore::Map::River::Instance * GetRiverByIndex(uint uiIndex) const;
    GameCore::Map::River::Instance * EditiverByIndex(uint);
    const GameCore::Map::River::Instance * GetRiverByID(GameCore::Map::River::RiverID) const;
    // XP2 declaration 0x2d724d0
    GameCore::Map::River::Instance * EditRiverByID(GameCore::Map::River::RiverID riverID);
    GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint) const;
    // XP2 declaration 0x21d59e0
    const GameCore::Map::River::Instance * GetRiver(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x21d5990
    GameCore::Map::River::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const;
    // XP2 declaration 0x2d72880
    const GameCore::Map::River::RiverIDVector & GetRiverIDs(int iPlotIndex) const;
    // XP2 declaration 0x2cce6b0
    GameCore::Map::River::RiverID GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const;
    // XP2 declaration 0x2d61500
    const GameCore::Map::River::Instance * GetRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const;
    // XP2 declaration 0x2d61440
    GameCore::Map::River::Instance * EditRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection);
    // XP2 declaration 0x2de46e0
    bool IsPlotInRiverID(GameCore::Map::River::RiverID riverID, int iPlotIndex) const;
    Localization::String GetRiverNameString(int) const;
    // XP2 declaration 0x2dea0a0
    Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2dea170
    GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2a13550
    int GetNumFloodableRivers() const;
    // XP2 declaration 0x2a13560
    int GetNumFloods() const;
    // XP2 declaration 0x285fe70
    GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2a13640
    const GameCore::Map::River::Instance * GetRiverInstanceForFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2a3e2c0
    int GetRiverEdgesAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x29efc10
    bool CanBeFlooded(int iPlotIndex) const;
    bool IsFlooded(int, GameCore::Map::River::Flood *) const;
    // XP2 declaration 0x2a3e2e0
    bool HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;
    // XP2 declaration 0x2dea1a0
    bool HasWonderOnFloodplain(GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;
    // XP2 declaration 0x2dea1e0
    bool AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const;
    // XP2 declaration 0x21d5730
    bool IsPlotFloodable(int plotIndex) const;
    // XP2 declaration 0x21d5750
    GameCore::FixedPoint GetFloodPeriod(int plotIndex, int minSeverity) const;
    // XP2 declaration 0x2de9790
    virtual void OnPostWorldBuilderMapLoad();
protected:
    // XP2 declaration 0x2de6830
    void InitializeModel();
    // XP2 declaration 0x2d626c0
    GameCore::Map::River::RiverDataModel & EditRiverModel();
    // XP2 declaration 0x2de7750
    GameCore::Map::River::PlotIndexVector GenerateOneFloodplain(const GameCore::Map::River::Instance & river, bool bRiversStartInland, int iMinSize, int iMaxSize);
    // XP2 declaration 0x2de7b70
    bool FindFloodplain(const GameCore::Map::River::Instance & river, GameCore::Map::River::PlotIndexVector & aReturnPlotIndices);
    // XP2 declaration 0x2de9720
    GameCore::FeatureTypes HasFloodplainFeature(int iPlotIndex) const;
    // XP2 declaration 0x2de7260
    GameCore::NamedRiverTypes ChooseRiverName(GameCore::CivilizationTypes eDiscoveringCiv);
    // XP2 declaration 0x2dea260
    bool IsRiverInGame(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de7960
    GameCore::FeatureTypes GetValidFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2de92a0
    void MarkFlooded(GameCore::NamedRiverTypes eRiver, int iSeverity, int iTurn, bool bMitigated);
    // XP2 declaration 0x2de91a0
    GameCore::DistrictTypes GetFloodPreventionDistrict() const;
    // XP2 declaration 0x2de9220
    GameCore::BuildingTypes GetFloodPreventionBuilding() const;
    // XP2 declaration 0x2de9690
    bool IsFloodplainRevealed(GameCore::NamedRiverTypes eRiver, GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2de9340
    void AvoidsRandomEventNotification(int iPlotIndex, GameCore::RandomEventTypes eEvent);
    // XP2 declaration 0x2de67c0
    void UpdateFloods();
    // XP2 declaration 0x2de9780
    int GetDefaultFloodDuration(GameCore::RandomEventSeverityTypes eSeverity);
};

} // namespace GameCore::Map::River
