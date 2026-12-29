#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
namespace GameCore::Map::River {
inline uint Manager::GetNumRivers() const { return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumRivers(); }
}
namespace GameCore::Map {
inline int River::Manager::GetNumFloodableRivers() const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumFloodableRivers();
}
}
namespace GameCore::Map {
inline int River::Manager::GetNumFloods() const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetNumFloods();
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::Instance * River::Manager::GetRiver(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GetRiver(eRiver);
}
}
namespace GameCore::Map {
inline GameCore::Map::River::NamedRiverTypesVector River::Manager::GetRiverTypes(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverTypes(iPlotIndex);
}
}
namespace GameCore::Map {
inline GameCore::Map::River::RiverID River::Manager::GetRiverIDAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverIDAtEdge(iPlotIndex, eEdgeDirection);
}
}
namespace GameCore::Map {
inline GameCore::NamedRiverTypes River::Manager::GetRiverForFloodplain(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverForFloodplain(iPlotIndex);
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::Instance * River::Manager::GetRiverInstanceForFloodplain(int iPlotIndex) const {
    return GetRiverModel().GetRiverInstanceForFloodplain(iPlotIndex);
}
}
namespace GameCore::Map {
inline int River::Manager::GetRiverEdgesAtPlot(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverEdgesAtPlot(iPlotIndex);
}
}
namespace GameCore::Map {
inline bool River::Manager::CanBeFlooded(int iPlotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::CanBeFlooded(iPlotIndex);
}
}
namespace GameCore::Map {
inline bool River::Manager::IsPlotFloodable(int plotIndex) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::IsPlotFloodable(plotIndex);
}
}
namespace GameCore::Map {
inline GameCore::FixedPoint River::Manager::GetFloodPeriod(int plotIndex, int minSeverity) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetFloodPeriod(plotIndex, minSeverity);
}
}
namespace GameCore::Map::River {
inline bool Manager::IsPlotInRiverID(RiverID riverID, int iPlotIndex) const {
    for (auto id : GetRiverIDs(iPlotIndex))
        if (id == riverID) return true;
    return false;
}
}
namespace GameCore::Map::River {
inline bool Manager::HasDistrictOnFloodplain(GameCore::DistrictTypes eDistrict,
                                      GameCore::NamedRiverTypes eRiver,
                                      bool bMustBeCompleted,
                                      GameCore::PlayerTypes eFilterByPlayer,
                                      GameCore::PlayerTypes & eOwningPlayer) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::HasDistrictOnFloodplain(
        eDistrict, eRiver, bMustBeCompleted, eFilterByPlayer, eOwningPlayer);
}
}
namespace GameCore::Map::River {
inline bool Manager::AvoidsRandomEvent(int iPlotIndex, GameCore::RandomEventTypes eEvent) const {
    return GetRiverModel().RiverDataModel::AvoidsRandomEvent(iPlotIndex, eEvent);
}
}
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.parts/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.parts/RandomEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.parts/NamedRiver.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiverCivilization.parts/NamedRiverCivilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Floodplain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Damage.parts/RandomEvent_Damage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
inline void GameCore::Map::River::Manager::Uninitialize() {
}
namespace GameCore::Map::River {
inline const GameCore::Map::River::Instance * Manager::GetRiverByIndex(uint i) const {
    return GetRiverModel().GetRiverByIndex(i);
}
}
namespace GameCore::Map {
inline int River::Manager::GetDefaultFloodDuration(GameCore::RandomEventSeverityTypes eSeverity) {
    return 1;
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::Manager & River::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const River::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::Manager & River::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const River::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::River::Manager & River::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<River::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::River::Manager & River::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<River::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Map {
inline GameCore::Map::River::Instance * River::Manager::EditRiverByID(GameCore::Map::River::RiverID riverID) {
    return EditRiverModel().EditRiverByID(riverID);
}
}
namespace GameCore::Map {
inline const GameCore::Map::River::Instance * River::Manager::GetRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) const {
    return GetRiverModel().GetRiverAtEdge(iPlotIndex, eEdgeDirection);
}
}
namespace GameCore::Map {
inline GameCore::Map::River::Instance * River::Manager::EditRiverAtEdge(int iPlotIndex, GameCore::DirectionTypes eEdgeDirection) {
    return EditRiverModel().EditRiverAtEdge(iPlotIndex, eEdgeDirection);
}
}
namespace GameCore::Map {
inline Localization::String River::Manager::GetRiverName(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetRiverName(eRiver);
}
}
namespace GameCore::Map {
inline GameCore::PlotCoord River::Manager::GetFloodplainLocation(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::GetFloodplainLocation(eRiver);
}
}
namespace GameCore::Map {
inline bool River::Manager::IsRiverInGame(GameCore::NamedRiverTypes eRiver) const {
    return GetRiverModel().GameCore::Map::River::RiverDataModel::IsRiverInGame(eRiver);
}
}
namespace GameCore::Map::River {
inline const XP2::Map::Instance & Manager::GetParent() const {
    return *static_cast<const XP2::Map::Instance*>(m_pkParent);
}
}
namespace GameCore::Map::River {
inline GameCore::FeatureTypes Manager::HasFloodplainFeature(int iPlotIndex) const {
    const GameCore::Map::Instance & kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Plot::Instance * pkPlot = kMap.GetPlot(iPlotIndex);
    if (pkPlot) {
        GameCore::FeatureTypes eFeature = pkPlot->GetFeatureType();
        if (eFeature != static_cast<GameCore::FeatureTypes>(-1)) {
            const uint uiFeatureHash = GameCore::Types::GetHash(eFeature);
            const auto * pkFloodplainInfo =
                GameCore::Definitions::GetFeature_FloodplainDefinitions().Find(uiFeatureHash);
            if (pkFloodplainInfo) return eFeature;
        }
    }
    return static_cast<GameCore::FeatureTypes>(-1);
}
}
namespace GameCore::Map {
inline void River::Manager::InsertRiverEdge(int iPlotIndex, GameCore::DirectionTypes eDirection, int iRiverID, int iIndex) {
    InsertRiverEdge(iPlotIndex, Map::Get().GetAdjacentPlotIndex(iPlotIndex, eDirection), iRiverID, iIndex);
}
}
namespace GameCore::Map::River {
inline void Manager::InsertRiverEdge(PlotCoord kCoordA, PlotCoord kCoordB, int iRiverID, int iIndex) {
    const int a = GetParent().GetPlotIndex(kCoordA);
    const int b = GetParent().GetPlotIndex(kCoordB);
    InsertRiverEdge(a, b, iRiverID, iIndex);
}
}
namespace GameCore::Map::River {
inline void Manager::RemoveRiverEdge(PlotCoord kCoordA, PlotCoord kCoordB, int iRiverID) {
    const int a = GetParent().GetPlotIndex(kCoordA);
    const int b = GetParent().GetPlotIndex(kCoordB);
    RemoveRiverEdge(a, b, iRiverID);
}
}
namespace GameCore::Map::River {
inline void Manager::AddRiverEdge(PlotCoord kCoord, DirectionTypes eDirection, int iRiverID) {
    AddRiverEdge(kCoord, GetParent().GetAdjacentPlotLocation(kCoord, eDirection), iRiverID);
}
}
