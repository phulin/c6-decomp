#pragma once
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Map/River/Manager.inl"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Context/Instance.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Instance.inl"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/Map/River/RiverDataModel.hpp"
#include "GameCore/Player/Manager.hpp"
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
#include "GameCore/Map/IInstance.inl"
#include "Localization/String.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Player/AliveIDs.inl"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "FAutoVariableCopy.inl"
#include "FAutoArchiveClassContainer.inl"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Game/Climate/AtmosphereModel.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/PlayerRandomDamageArray.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/RandomEvent.inl"
#include "GameCore/Definition/Building_XP2.hpp"
#include "GameCore/Definition/District_XP2.hpp"
#include "GameCore/Definition/Civilization.inl"
#include "GameCore/Definition/NamedRiver.inl"
#include "GameCore/Definition/NamedRiverCivilization.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Feature_Floodplain.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/RandomEvent_Damage.inl"
#include "GameCore/Definition/RandomEvent_Yield.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/PossibleEvent.inl"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Types/Functions.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Map/River/Flood.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "GameCore/Map/Functions.hpp"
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
