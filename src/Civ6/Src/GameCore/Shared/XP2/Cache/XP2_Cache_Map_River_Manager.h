#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"

namespace GameCore::Cache::Map::River {

using FloodInfo = GameCore::Map::River::FloodInfo;

using NamedRiverTypesVector = GameCore::Map::River::NamedRiverTypesVector;

using PlotIndexPairVectorPtr = GameCore::Map::River::PlotIndexPairVectorPtr;

using PlotIndexVectorPtr = GameCore::Map::River::PlotIndexVectorPtr;

using RiverID = GameCore::Map::River::RiverID;

using RiverIDVector = GameCore::Map::River::RiverIDVector;

} // namespace GameCore::Cache::Map::River

namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Cache::Map::River {

class RiverDataModel : public GameCore::Map::River::IRiverDataModel {
public:
    // XP2 declaration 0x2815330
    virtual uint GetNumRivers() const;
    // XP2 declaration 0x2815350
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2815370
    virtual GameCore::Cache::Map::River::RiverID GetRiverIDAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2815390
    virtual int GetRiverIndexByID(GameCore::Cache::Map::River::RiverID kID) const;
    // XP2 declaration 0x28153b0
    virtual GameCore::Cache::Map::River::NamedRiverTypesVector GetRiverTypes(int iPlotIndex) const;
    // XP2 declaration 0x28153e0
    virtual const GameCore::Cache::Map::River::RiverIDVector & GetRiverIDs(int iPlotIndex) const;
    // XP2 declaration 0x2815400
    virtual GameCore::Cache::Map::River::RiverID GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const;
    // XP2 declaration 0x2815430
    virtual Localization::String GetRiverNameString(int iPlotIndex) const;
    // XP2 declaration 0x2815460
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2815490
    virtual GameCore::Cache::Map::River::PlotIndexPairVectorPtr GetRiverEdges(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x28154b0
    virtual GameCore::Cache::Map::River::PlotIndexPairVectorPtr GetRiverEdgesAtIndex(uint uiIndex) const;
    // XP2 declaration 0x28154d0
    virtual GameCore::Cache::Map::River::PlotIndexVectorPtr GetRiverPlotsAtIndex(uint uiIndex) const;
    // XP2 declaration 0x28154f0
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2815520
    virtual GameCore::Cache::Map::River::PlotIndexVectorPtr GetFloodplainPlots(GameCore::NamedRiverTypes eRiver) const;
    // XP2 declaration 0x2815540
    virtual GameCore::Cache::Map::River::PlotIndexVectorPtr GetFloodplainPlotsAtIndex(uint uiIndex) const;
    // XP2 declaration 0x2815560
    virtual int GetNumFloodableRivers() const;
    // XP2 declaration 0x2815580
    virtual int GetNumFloods() const;
    // XP2 declaration 0x28155a0
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int iPlotIndex) const;
    // XP2 declaration 0x28155c0
    virtual bool CanBeFlooded(int iPlotIndex) const;
    // XP2 declaration 0x28155e0
    virtual bool IsFlooded(int iPlotIndex, GameCore::Cache::Map::River::FloodInfo * pkFloodInfo) const;
    // XP2 declaration 0x2815610
    virtual bool HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;
    // XP2 declaration 0x2815650
    virtual bool HasWonderOnFloodplain(GameCore::BuildingTypes eBuilding, GameCore::NamedRiverTypes eRiver, bool bMustBeCompleted, GameCore::PlayerTypes eFilterByPlayer, GameCore::PlayerTypes & eOwningPlayer) const;
    // XP2 declaration 0x2815690
    virtual bool AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const;
};

} // namespace GameCore::Cache::Map::River

namespace GameCore::Cache::Map { class Instance; }
namespace GameCore::Map { class IInstance; }

#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Component.h"

#include "Civ6/Src/GameCore/Core/Common/Map_ComponentAccessor.h"

namespace GameCore::Cache::Map::River {

class Manager : public GameCore::Cache::Map::Component::IInstance {
    using ParentType = GameCore::Map::IInstance;
protected:
    static uint ms_uiComponentIndex;
    GameCore::Cache::Map::River::RiverDataModel m_kValues;
public:
    // XP2 declaration 0x28150f0
    static const GameCore::Cache::Map::River::Manager & Get();
    // XP2 declaration 0x2815110
    static const GameCore::Cache::Map::River::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2815130
    static const GameCore::Cache::Map::River::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2815150
    static GameCore::Cache::Map::River::Manager & Edit();
    // XP2 declaration 0x2815170
    static GameCore::Cache::Map::River::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2815190
    static GameCore::Cache::Map::River::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x28151b0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2815220
    static GameCore::Cache::Map::River::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    const GameCore::Cache::Map::Instance & GetParent() const;
    GameCore::Cache::Map::Instance & EditParent();
    // XP2 declaration 0x28152a0
    Manager(GameCore::Cache::Map::River::Manager::ParentType * pkParent);
    // XP2 declaration 0x28152d0
    virtual void Initialize(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x28152f0
    virtual void Uninitialize();
    // XP2 declaration 0x2815300
    virtual void Reset();
    // XP2 declaration 0x2815310
    virtual void InitializeCache(bool bInitailizeChildObjects);
    // XP2 declaration 0x2815320
    virtual void UpdateCache(bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x2c8bce0
    const GameCore::Cache::Map::River::RiverDataModel & GetRiverModel() const;
};

} // namespace GameCore::Cache::Map::River

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
namespace GameCore::Cache::Map::River {
inline const Manager& Manager::Get(const GameCore::Map::IInstance* pkParent) {
    return *static_cast<const Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::River {
inline const Manager& Manager::Get(const GameCore::Map::IInstance& kParent) {
    return *static_cast<const Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::River {
inline Manager& Manager::Edit(GameCore::Map::IInstance* pkParent) {
    return *static_cast<Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Cache::Map::River {
inline Manager& Manager::Edit(GameCore::Map::IInstance& kParent) {
    return *static_cast<Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}

namespace GameCore::Cache::Map::River {

// Linux XP2 RVA 0x2c8bce0
inline const RiverDataModel& Manager::GetRiverModel() const { return m_kValues; }

} // namespace GameCore::Cache::Map::River
