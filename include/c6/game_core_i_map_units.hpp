#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IMapUnits1
namespace GameCore::Interfaces {
class IMapUnits1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8c250
    IMapUnits1();
    // XP2 declaration 0x2c8c270
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual int GetLayerCount() const = 0;  // virtual slot 2
    // No separate body
    virtual int GetLayerIDIndex(uint) const = 0;  // virtual slot 3
    // No separate body
    virtual uint GetLayerIndexID(int) const = 0;  // virtual slot 4
    // No separate body
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int, int, uint) const = 0;  // virtual slot 5
    // No separate body
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnitsByIndex(int, int, int) const = 0;  // virtual slot 6
    // No separate body
    virtual uint GetUnitLayer(const GameCore::Player::ComponentID &, int, int) const = 0;  // virtual slot 7
    // No separate body
    virtual int GetUnitCount(int, int, uint) const = 0;  // virtual slot 8
    // No separate body
    virtual int GetUnitCountByIndex(int, int, int) const = 0;  // virtual slot 9
};
}
#endif // XP2 scaffold
