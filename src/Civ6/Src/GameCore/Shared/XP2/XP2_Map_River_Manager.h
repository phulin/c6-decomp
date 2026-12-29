#pragma once

#include "Reconstruction/inc/Localization/String.hpp"

#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Reflection { struct RiverFlood1; }

namespace GameCore::Map::River {

using FloodInfo = GameCore::Map::Reflection::RiverFlood1;

} // namespace GameCore::Map::River

#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Reflection.h"

namespace GameCore::Map::River {

struct Flood : public GameCore::Map::River::FloodInfo {
};

} // namespace GameCore::Map::River

namespace GameCore::Map::River { struct Flood; }

namespace GameCore::Map::River {

using FloodList = eastl::vector<GameCore::Map::River::Flood, eastl::allocator>;

} // namespace GameCore::Map::River

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace GameCore::Map::River {

using FloodPeriodVector = eastl::vector<FixedPointT<8>, eastl::allocator>;

using FloodChanceVector = eastl::vector<FixedPointT<8>, eastl::allocator>;

using PlotIndexVector = eastl::vector<int, eastl::allocator>;

using PlotIndexVectorPtr = const eastl::vector<int, eastl::allocator> *;

} // namespace GameCore::Map::River

namespace GameCore { struct PlotCoord; }

namespace GameCore::Map::River {

using PlotIndexPairVector = eastl::vector<GameCore::PlotCoord, eastl::allocator>;

} // namespace GameCore::Map::River

namespace GameCore { struct PlotCoord; }

namespace GameCore::Map::River {

using PlotIndexPairVectorPtr = const eastl::vector<GameCore::PlotCoord, eastl::allocator> *;

} // namespace GameCore::Map::River

class AutoVariableString;
namespace GameCore::Map::River { class Manager; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map::River {

class Instance {
    friend class Manager;
protected:
    GameCore::NamedRiverTypes m_eRiver;
    int m_iRiverID;
    GameCore::Map::River::PlotIndexVector m_aPlotIndices;
    GameCore::Map::River::PlotIndexVector m_aFloodplainIndices;
    uint m_uiDiscoveringCivHash;
    ::String::Basic m_szCustomName;
    GameCore::Map::River::PlotIndexPairVector m_aRiverEdgeList;
    GameCore::Map::River::FloodList m_aFloods;
    GameCore::Map::River::FloodPeriodVector m_floodPeriodsBySeverity;
    GameCore::Map::River::FloodChanceVector m_floodChanceBySeverity;
public:
    // XP2 declaration 0x2d61470
    int GetID() const;
    // XP2 declaration 0x2d66ff0
    GameCore::NamedRiverTypes GetType() const;
    // XP2 declaration 0x2d67020
    void SetType(GameCore::NamedRiverTypes eType);
    // XP2 declaration 0x2de4080
    int GetFloods(GameCore::RandomEventSeverityTypes eSeverity) const;
    // XP2 declaration 0x2de9d00
    bool IsFloodable() const;
    // XP2 declaration 0x2de9d30
    bool IsPlotFloodable(int plotIndex) const;
    // XP2 declaration 0x2de4290
    void SetFlooded(const GameCore::Map::River::Flood & kFlood);
    // XP2 declaration 0x2de4450
    bool IsFlooded(GameCore::Map::River::FloodInfo * pkFloodInfo) const;
    // XP2 declaration 0x2de9d20
    uint GetNumFloods() const;
    // XP2 declaration 0x2d67000
    GameCore::CivilizationTypes GetDiscoveringCiv() const;
    // XP2 declaration 0x2d67030
    void SetDiscoveringCiv(GameCore::CivilizationTypes eCiv);
    // XP2 declaration 0x2d67010
    const ::String::Basic & GetCustomName() const;
    // XP2 declaration 0x2d67040
    void SetCustomName(const ::String::Basic & kStr);
    // XP2 declaration 0x2de40d0
    void StoreRiverFloodingData();
    // XP2 declaration 0x2de9d90
    const GameCore::Map::River::FloodPeriodVector & GetFloodPeriods() const;
    const GameCore::Map::River::PlotIndexVector & GetRiverPlots() const;
    // XP2 declaration 0x2d724f0
    const GameCore::Map::River::PlotIndexVector & GetPlots() const;
    int GetPlotCount() const;
    // XP2 declaration 0x2d72510
    GameCore::Map::River::PlotIndexVector & EditPlots();
    // XP2 declaration 0x21d5a00
    const GameCore::Map::River::PlotIndexVector & GetRiverFloodplains() const;
    // XP2 declaration 0x2a13660
    const GameCore::Map::River::PlotIndexVector & GetFloodplains() const;
    // XP2 declaration 0x2de9cf0
    const GameCore::Map::River::PlotIndexPairVector & GetEdges() const;
    // XP2 declaration 0x2d61460
    int GetEdgeCount() const;
    // XP2 declaration 0x2de4690
    bool IsPlotInRiver(int iPlotIndex) const;
    // XP2 declaration 0x2de4730
    bool IsEdgeInRiver(int iPlotIndex, GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2de4760
    bool IsEdgeInRiver(int iPlotIndex1, int iPlotIndex2) const;
    // XP2 declaration 0x2de4800
    int GetRiverEdgeIndex(int iPlotIndex, GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2de4830
    int GetRiverEdgeIndex(int iPlotIndex1, int iPlotIndex2) const;
    // XP2 declaration 0x2de4640
    bool IsPlotInFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2de48d0
    int ValidatePlotInRiver(int iPlotIndex) const;
    // XP2 declaration 0x2de3fa0
    void Read(::Serialization::IStream & kLoadFrom);
    // XP2 declaration 0x2de3ee0
    void Write(::Serialization::OStream & kSaveTo) const;
    // XP2 declaration 0x2de44b0
    void DoTurn(int iCurrentTurn);
    // XP2 declaration 0x2dea3e0
    AutoVariableString toString() const;
protected:
    // XP2 declaration 0x2de4920
    bool InsertEdge(int iPlotIndex, GameCore::DirectionTypes eDirection, int iIndex);
    // XP2 declaration 0x2de4960
    bool InsertEdge(int iPlotIndex1, int iPlotIndex2, int iIndex);
    // XP2 declaration 0x2de4b10
    bool RemoveEdge(int iPlotIndex, GameCore::DirectionTypes eDirection);
    // XP2 declaration 0x2de4a90
    bool RemoveEdge(int iPlotIndex1, int iPlotIndex2);
    // XP2 declaration 0x2de4b40
    bool AddPlot(int iPlotIndex);
    // XP2 declaration 0x2de4ba0
    bool RemovePlot(int iPlotIndex);
    // XP2 declaration 0x2de4a10
    void RebuildPlotList();
};

using RiverID = int;

using RiverIDVector = eastl::vector<int, eastl::allocator>;

} // namespace GameCore::Map::River

namespace GameCore::Map::River { class Instance; }

namespace GameCore::Map::River {

using RiverList = eastl::vector<GameCore::Map::River::Instance *, eastl::allocator>;

using NamedRiverTypesVector = eastl::vector<GameCore::NamedRiverTypes, eastl::allocator>;

} // namespace GameCore::Map::River

namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

namespace GameCore::Map::River {

class IRiverDataModel {
public:
    // XP2 declaration 0x28156e0
    // XP2 declaration 0x2815760
    virtual ~IRiverDataModel() {}
    virtual uint GetNumRivers() const = 0;
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint) const = 0;
    virtual GameCore::Map::River::RiverID GetRiverIDAtIndex(uint) const = 0;
    virtual int GetRiverIndexByID(GameCore::Map::River::RiverID) const = 0;
    virtual GameCore::Map::River::NamedRiverTypesVector GetRiverTypes(int) const = 0;
    virtual const GameCore::Map::River::RiverIDVector & GetRiverIDs(int) const = 0;
    virtual GameCore::Map::River::RiverID GetRiverIDAtEdge(int, GameCore::DirectionTypes) const = 0;
    virtual Localization::String GetRiverNameString(int) const = 0;
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes) const = 0;
    virtual GameCore::Map::River::PlotIndexPairVectorPtr GetRiverEdges(GameCore::NamedRiverTypes) const = 0;
    virtual GameCore::Map::River::PlotIndexPairVectorPtr GetRiverEdgesAtIndex(uint) const = 0;
    virtual GameCore::Map::River::PlotIndexVectorPtr GetRiverPlotsAtIndex(uint) const = 0;
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes) const = 0;
    virtual GameCore::Map::River::PlotIndexVectorPtr GetFloodplainPlots(GameCore::NamedRiverTypes) const = 0;
    virtual GameCore::Map::River::PlotIndexVectorPtr GetFloodplainPlotsAtIndex(uint) const = 0;
    virtual int GetNumFloodableRivers() const = 0;
    virtual int GetNumFloods() const = 0;
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int) const = 0;
    virtual bool CanBeFlooded(int) const = 0;
    virtual bool IsFlooded(int, GameCore::Map::River::FloodInfo *) const = 0;
    virtual bool HasDistrictOnFloodplain(GameCore::DistrictTypes, GameCore::NamedRiverTypes, bool, GameCore::PlayerTypes, GameCore::PlayerTypes &) const = 0;
    virtual bool HasWonderOnFloodplain(GameCore::BuildingTypes, GameCore::NamedRiverTypes, bool, GameCore::PlayerTypes, GameCore::PlayerTypes &) const = 0;
    virtual bool AvoidsRandomEvent(int, GameCore::RandomEventTypes) const = 0;
};

} // namespace GameCore::Map::River

class FAutoArchive;
namespace GameCore::Map::River { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

namespace GameCore::Map::River {

class RiverDataModel : public GameCore::Map::River::IRiverDataModel {
public:
    GameCore::Map::River::RiverList m_aRivers;
    FAutoVariable<int, GameCore::Map::River::RiverDataModel> m_NextRiverID;
    FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel> m_aRiverPlots;
    FAutoVariable<GameCore::Map::SparsePlotData<eastl::vector<int, eastl::allocator> >, GameCore::Map::River::RiverDataModel> m_aRiverFloodPlains;
    // XP2 declaration 0x2de4c00
    RiverDataModel(FAutoArchive & kParentArchive);
    // XP2 declaration 0x2de4d20
    // XP2 declaration 0x2de4dd0
    virtual ~RiverDataModel();
    // XP2 declaration 0x2de4e50
    virtual uint GetNumRivers() const;
    // XP2 declaration 0x2de4e60
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2de4ea0
    virtual GameCore::Map::River::RiverID GetRiverIDAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2de4ee0
    virtual int GetRiverIndexByID(GameCore::Map::River::RiverID kID) const;
    // XP2 declaration 0x2de50e0
    virtual GameCore::Map::River::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const;
    // XP2 declaration 0x2de51a0
    virtual const GameCore::Map::River::RiverIDVector & GetRiverIDs(int iPlotIndex) const;
    // XP2 declaration 0x2de5240
    virtual GameCore::Map::River::RiverID GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const;
    // XP2 declaration 0x2de53f0
    virtual Localization::String GetRiverNameString(int iPlotIndex) const;
    // XP2 declaration 0x2de5700
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de5830
    virtual GameCore::Map::River::PlotIndexPairVectorPtr GetRiverEdges(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de58b0
    virtual GameCore::Map::River::PlotIndexPairVectorPtr GetRiverEdgesAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2de58f0
    virtual GameCore::Map::River::PlotIndexVectorPtr GetRiverPlotsAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2de5930
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de59f0
    virtual GameCore::Map::River::PlotIndexVectorPtr GetFloodplainPlots(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de5a70
    virtual GameCore::Map::River::PlotIndexVectorPtr GetFloodplainPlotsAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2de5ab0
    virtual int GetNumFloodableRivers() const;
    // XP2 declaration 0x2de5b00
    virtual int GetNumFloods() const;
    // XP2 declaration 0x2de56e0
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2de5c40
    virtual bool CanBeFlooded(int iPlotIndex) const;
    // XP2 declaration 0x2de5c50
    virtual bool IsFlooded(int iPlotIndex, GameCore::Map::River::FloodInfo * pkFloodInfo) const;
    // XP2 declaration 0x2de5c70
    virtual bool HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;
    // XP2 declaration 0x2de5da0
    virtual bool HasWonderOnFloodplain(GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;
    // XP2 declaration 0x2de5ee0
    virtual bool AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const;
    // XP2 declaration 0x2de4df0
    void Initialize();
    // XP2 declaration 0x2de4f50
    const GameCore::Map::River::Instance * GetRiver(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2de4fc0
    const GameCore::Map::River::Instance * GetRiverByIndex(uint uiIndex) const;
    // XP2 declaration 0x2de4ff0
    GameCore::Map::River::Instance * EditRiverByIndex(uint uiIndex);
    // XP2 declaration 0x2de5020
    const GameCore::Map::River::Instance * GetRiverByID(GameCore::Map::River::RiverID riverID) const;
    // XP2 declaration 0x2de5080
    GameCore::Map::River::Instance * EditRiverByID(GameCore::Map::River::RiverID riverID);
    // XP2 declaration 0x2de52d0
    const GameCore::Map::River::Instance * GetRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const;
    // XP2 declaration 0x2de5360
    GameCore::Map::River::Instance * EditRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection);
    // XP2 declaration 0x2de5b50
    const GameCore::Map::River::Instance * GetRiverInstanceForFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x2de5bb0
    int GetRiverEdgesAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2de5f90
    bool IsPlotFloodable(int plotIndex) const;
    // XP2 declaration 0x2de5fe0
    GameCore::FixedPoint GetFloodPeriod(int plotIndex, int minSeverity) const;
    // XP2 declaration 0x2de6190
    bool IsRiverInGame(GameCore::NamedRiverTypes eRiver) const;
protected:
    // XP2 declaration 0x2de4d70
    void ClearRivers();
};

} // namespace GameCore::Map::River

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

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Map_ComponentAccessor.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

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

namespace GameCore::Map {

// Linux XP2 RVA 0x2d61470
inline int River::Instance::GetID() const {
    return m_iRiverID;
}

// Linux XP2 RVA 0x2d66ff0
inline GameCore::NamedRiverTypes River::Instance::GetType() const {
    return m_eRiver;
}

// Linux XP2 RVA 0x2d67010
inline const String::Basic & River::Instance::GetCustomName() const {
    return m_szCustomName;
}

// Linux XP2 RVA 0x2d67020
inline void River::Instance::SetType(GameCore::NamedRiverTypes eType) {
    m_eRiver = eType;
}

// Linux XP2 RVA 0x2d67000
inline GameCore::CivilizationTypes River::Instance::GetDiscoveringCiv() const {
    return static_cast<CivilizationTypes>(m_uiDiscoveringCivHash);
}

// Linux XP2 RVA 0x2d67030
inline void River::Instance::SetDiscoveringCiv(GameCore::CivilizationTypes eCiv) {
    m_uiDiscoveringCivHash = static_cast<uint>(eCiv);
}

// Linux XP2 RVA 0x2d67040
inline void River::Instance::SetCustomName(const String::Basic & kStr) {
    m_szCustomName = kStr;
}

// Linux XP2 RVA 0x2de9d00
inline bool River::Instance::IsFloodable() const {
    return m_eRiver != static_cast<NamedRiverTypes>(-1) && m_aFloodplainIndices.size() > 0;
}

} // namespace GameCore::Map

namespace GameCore::Map::River {

// Linux XP2 RVA 0x21d5a00
inline const GameCore::Map::River::PlotIndexVector & Instance::GetRiverFloodplains() const {
    return m_aFloodplainIndices;
}

} // namespace GameCore::Map::River

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
namespace GameCore::Map {
inline uint River::Instance::GetNumFloods() const {
    return m_aFloods.size();
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::FloodPeriodVector & River::Instance::GetFloodPeriods() const {
    return m_floodPeriodsBySeverity;
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::PlotIndexVector & River::Instance::GetPlots() const {
    return m_aPlotIndices;
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::PlotIndexVector & River::Instance::GetFloodplains() const {
    return m_aFloodplainIndices;
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::PlotIndexPairVector & River::Instance::GetEdges() const {
    return m_aRiverEdgeList;
}
}

namespace GameCore::Map::River {
inline bool Instance::IsPlotFloodable(int plotIndex) const {
    if (!IsFloodable()) return false;
    auto it = m_aFloodplainIndices.begin();
    const auto end = m_aFloodplainIndices.end();
    for (; it != end && *it != plotIndex; ++it) {}
    return it != m_aFloodplainIndices.end();
}
}
namespace GameCore::Map {
inline GameCore::Map::River::PlotIndexVector & River::Instance::EditPlots() {
    return m_aPlotIndices;
}
}
namespace GameCore::Map {
inline int River::Instance::GetEdgeCount() const {
    return m_aRiverEdgeList.size();
}
}

namespace GameCore::Map::River {
inline bool Instance::IsEdgeInRiver(int iPlotIndex, DirectionTypes eDirection) const {
    return IsEdgeInRiver(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection));
}
}
namespace GameCore::Map::River {
inline bool Instance::InsertEdge(int iPlotIndex, DirectionTypes eDirection, int iIndex) {
    return InsertEdge(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection), iIndex);
}
}
namespace GameCore::Map::River {
inline bool Instance::RemoveEdge(int iPlotIndex, DirectionTypes eDirection) {
    return RemoveEdge(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection));
}
}

namespace GameCore::Map {

// Linux XP2 RVA 0x21d6940
inline const GameCore::Map::River::RiverDataModel & River::Manager::GetRiverModel() const {
    return m_kValues;
}

// Linux XP2 RVA 0x2d626c0
inline GameCore::Map::River::RiverDataModel & River::Manager::EditRiverModel() {
    return m_kValues;
}

// Linux XP2 RVA 0x2d72880
inline const GameCore::Map::River::RiverIDVector & River::Manager::GetRiverIDs(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIDs(iPlotIndex);
}

// Linux XP2 RVA 0x2dea1a0
inline bool River::Manager::HasWonderOnFloodplain(
    GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver,
    bool, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const {
    return GetRiverModel().River::RiverDataModel::HasWonderOnFloodplain(
        eBuilding, eRiver, false, eFilterByPlayer, eOwningPlayer);
}

} // namespace GameCore::Map

namespace GameCore::Map::River {

inline uint Manager::GetNumRivers() const { return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumRivers(); }

} // namespace GameCore::Map::River

namespace GameCore::Map {

inline int River::Manager::GetNumFloodableRivers() const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumFloodableRivers();
}

inline int River::Manager::GetNumFloods() const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumFloods();
}

inline const GameCore::Map::River::Instance * River::Manager::GetRiver(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GetRiver(eRiver);
}

inline GameCore::Map::River::NamedRiverTypesVector River::Manager::GetRiverTypes(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverTypes(iPlotIndex);
}

inline GameCore::Map::River::RiverID River::Manager::GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIDAtEdge(iPlotIndex, eEdgeDirection);
}

inline GameCore::NamedRiverTypes River::Manager::GetRiverForFloodplain(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverForFloodplain(iPlotIndex);
}

inline const GameCore::Map::River::Instance * River::Manager::GetRiverInstanceForFloodplain(int iPlotIndex) const {
    return GetRiverModel().GetRiverInstanceForFloodplain(iPlotIndex);
}

inline int River::Manager::GetRiverEdgesAtPlot(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverEdgesAtPlot(iPlotIndex);
}

inline bool River::Manager::CanBeFlooded(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::CanBeFlooded(iPlotIndex);
}

inline bool River::Manager::IsPlotFloodable(int plotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::IsPlotFloodable(plotIndex);
}

inline GameCore::FixedPoint River::Manager::GetFloodPeriod(int plotIndex, int minSeverity) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetFloodPeriod(plotIndex, minSeverity);
}

} // namespace GameCore::Map

namespace GameCore::Map::River {

inline bool Manager::HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict,
                                      GameCore::NamedRiverTypes eRiver,
                                      bool bMustBeCompleted,
                                      GameCore::PlayerTypes eFilterByPlayer,
                                      GameCore::PlayerTypes & eOwningPlayer) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::HasDistrictOnFloodplain(
        eDistrict, eRiver, bMustBeCompleted, eFilterByPlayer, eOwningPlayer);
}

inline bool Manager::AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const {
    return GetRiverModel().RiverDataModel::AvoidsRandomEvent(iPlotIndex, eEvent);
}

inline const GameCore::Map::River::Instance * Manager::GetRiverByIndex(uint i) const {
    return GetRiverModel().GetRiverByIndex(i);
}

} // namespace GameCore::Map::River

namespace GameCore::Map {

inline GameCore::Map::River::Instance * River::Manager::EditRiverByID(GameCore::Map::River::RiverID riverID) {
    return EditRiverModel().EditRiverByID(riverID);
}

inline const GameCore::Map::River::Instance * River::Manager::GetRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const {
    return GetRiverModel().GetRiverAtEdge(iPlotIndex, eEdgeDirection);
}

inline GameCore::Map::River::Instance * River::Manager::EditRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) {
    return EditRiverModel().EditRiverAtEdge(iPlotIndex, eEdgeDirection);
}

inline Localization::String River::Manager::GetRiverName(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverName(eRiver);
}

inline GameCore::PlotCoord River::Manager::GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetFloodplainLocation(eRiver);
}

inline bool River::Manager::IsRiverInGame(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::IsRiverInGame(eRiver);
}

} // namespace GameCore::Map

namespace GameCore::Map::River {

inline const XP2::Map::Instance & Manager::GetParent() const {
    return *static_cast<const XP2::Map::Instance*>(m_pkParent);
}

} // namespace GameCore::Map::River
