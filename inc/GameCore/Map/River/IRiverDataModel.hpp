#pragma once

#include "Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/Map/River/FloodInfo.hpp"
#include "GameCore/Map/River/NamedRiverTypesVector.hpp"
#include "GameCore/Map/River/PlotIndexPairVectorPtr.hpp"
#include "GameCore/Map/River/PlotIndexVectorPtr.hpp"
#include "GameCore/Map/River/RiverID.hpp"
#include "GameCore/Map/River/RiverIDVector.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "uint.hpp"

namespace GameCore::Map::River {

class IRiverDataModel {
public:
    // XP2 declaration 0x28156e0
    // XP2 declaration 0x2815760
    virtual ~IRiverDataModel() = default;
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
