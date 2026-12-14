#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IMapUnits1 : public GameCore::Interfaces::ICvUnknown {
public:
    IMapUnits1();
    static ::Types::GUID GetInterfaceId();

    virtual int GetLayerCount() const = 0;
    virtual int GetLayerIDIndex(unsigned int uiLayerID) const = 0;
    virtual unsigned int GetLayerIndexID(int iLayerIndex) const = 0;
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnits(int iX, int iY, unsigned int uiLayerID) const = 0;
    virtual const GameCore::Map::ComponentIDFixedVector & GetUnitsByIndex(int iX, int iY, int iLayerIndex) const = 0;
    virtual unsigned int GetUnitLayer(const GameCore::Player::ComponentID & kID, int iX, int iY) const = 0;
    virtual int GetUnitCount(int iX, int iY, unsigned int uiLayerID) const = 0;
    virtual int GetUnitCountByIndex(int iX, int iY, int iLayerIndex) const = 0;
};

} // namespace GameCore::Interfaces
