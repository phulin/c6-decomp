#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IMapRiverManager1
namespace GameCore::Interfaces {
class IMapRiverManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8bc90
    IMapRiverManager1();
    // XP2 declaration 0x2c8a810
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual uint GetNumRivers() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::NamedRiverTypes GetRiverTypeAtIndex(uint) const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::Interfaces::NamedRiverTypesVector GetRiverTypes(int) const = 0;  // virtual slot 4
    // No separate body
    virtual Localization::String GetRiverNameString(int) const = 0;  // virtual slot 5
    // No separate body
    virtual Localization::String GetRiverName(GameCore::NamedRiverTypes) const = 0;  // virtual slot 6
    // No separate body
    virtual GameCore::PlotCoord GetFloodplainLocation(GameCore::NamedRiverTypes) const = 0;  // virtual slot 7
    // No separate body
    virtual int GetNumFloodableRivers() const = 0;  // virtual slot 8
    // No separate body
    virtual int GetNumFloods() const = 0;  // virtual slot 9
    // No separate body
    virtual GameCore::NamedRiverTypes GetRiverForFloodplain(int) const = 0;  // virtual slot 10
    // No separate body
    virtual bool CanBeFlooded(int) const = 0;  // virtual slot 11
    // No separate body
    virtual bool IsFlooded(int, GameCore::Map::Reflection::RiverFlood1 *) const = 0;  // virtual slot 12
};
}
#endif // XP2 scaffold
