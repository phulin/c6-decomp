#pragma once
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Definition/CoastalLowland.hpp"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Player/CityID.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "Localization/Functions.hpp"
#include "String/Functions.hpp"
#include "GameCore/Message/Signal.inl"
namespace GameCore::Map {
inline Terrain::CoastalLowlandDataHandler::CoastalLowlandDataHandler(GameCore::Map::IInstance * pkParent, FAutoArchive & kParentArchive) : CoastalLowlandDataModel(pkParent, kParentArchive) {}
}
namespace GameCore::Map::Terrain {
inline CoastalLowland * CoastalLowlandDataHandler::EditCoastalLowLand(int iPlotIndex) {
    for (auto& plot : m_aCoastalLowlands.edit())
        if (plot.m_iPlotIndex == iPlotIndex) return &plot;
    return nullptr;
}
}
namespace GameCore::Map {
inline const GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & Terrain::CoastalLowlandDataHandler::GetParent() const {
    return *static_cast<HandlerParentType*>(m_pkParent);
}
}
namespace GameCore::Map {
inline GameCore::Map::Terrain::CoastalLowlandDataHandler::HandlerParentType & Terrain::CoastalLowlandDataHandler::EditParent() {
    return *static_cast<HandlerParentType*>(m_pkParent);
}
}
