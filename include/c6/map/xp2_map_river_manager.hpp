#pragma once

#if 0 // XP2 scaffold
// GameCore::Map::River::Flood
namespace GameCore::Map::River {
struct Flood : public GameCore::Map::River::FloodInfo {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::River::IRiverDataModel
namespace GameCore::Map::River {
class IRiverDataModel {
public:
    // XP2 declaration 0x2815750
    IRiverDataModel();
    // XP2 declaration 0x28156e0
    // XP2 declaration 0x2815760
    virtual ~IRiverDataModel();  // virtual slot 0
    // No separate body
    virtual uint GetNumRivers() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint) const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::Map::River::RiverID GetRiverIDAtIndex(uint) const = 0;  // virtual slot 4
    // No separate body
    virtual int GetRiverIndexByID(GameCore::Map::River::RiverID) const = 0;  // virtual slot 5
    // No separate body
    virtual GameCore::Map::River::NamedRiverTypesVector GetRiverTypes(int) const = 0;  // virtual slot 6
    // No separate body
    virtual const GameCore::Map::River::RiverIDVector & GetRiverIDs(int) const = 0;  // virtual slot 7
    // No separate body
    virtual GameCore::Map::River::RiverID GetRiverIDAtEdge(int, GameCore::DirectionTypes) const = 0;  // virtual slot 8
    // No separate body
    virtual Localization::String GetRiverNameString(int) const = 0;  // virtual slot 9
    // No separate body
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes) const = 0;  // virtual slot 10
    // No separate body
    virtual GameCore::Map::River::PlotIndexPairVectorPtr GetRiverEdges(GameCore::NamedRiverTypes) const = 0;  // virtual slot 11
    // No separate body
    virtual GameCore::Map::River::PlotIndexPairVectorPtr GetRiverEdgesAtIndex(uint) const = 0;  // virtual slot 12
    // No separate body
    virtual GameCore::Map::River::PlotIndexVectorPtr GetRiverPlotsAtIndex(uint) const = 0;  // virtual slot 13
    // No separate body
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes) const = 0;  // virtual slot 14
    // No separate body
    virtual GameCore::Map::River::PlotIndexVectorPtr GetFloodplainPlots(GameCore::NamedRiverTypes) const = 0;  // virtual slot 15
    // No separate body
    virtual GameCore::Map::River::PlotIndexVectorPtr GetFloodplainPlotsAtIndex(uint) const = 0;  // virtual slot 16
    // No separate body
    virtual int GetNumFloodableRivers() const = 0;  // virtual slot 17
    // No separate body
    virtual int GetNumFloods() const = 0;  // virtual slot 18
    // No separate body
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int) const = 0;  // virtual slot 19
    // No separate body
    virtual bool CanBeFlooded(int) const = 0;  // virtual slot 20
    // No separate body
    virtual bool IsFlooded(int, GameCore::Map::River::FloodInfo *) const = 0;  // virtual slot 21
    // No separate body
    virtual bool HasDistrictOnFloodplain(GameCore::DistrictTypes, GameCore::NamedRiverTypes, bool, GameCore::PlayerTypes, GameCore::PlayerTypes &) const = 0;  // virtual slot 22
    // No separate body
    virtual bool HasWonderOnFloodplain(GameCore::BuildingTypes, GameCore::NamedRiverTypes, bool, GameCore::PlayerTypes, GameCore::PlayerTypes &) const = 0;  // virtual slot 23
    // No separate body
    virtual bool AvoidsRandomEvent(int, GameCore::RandomEventTypes) const = 0;  // virtual slot 24
};
}
#endif // XP2 scaffold
