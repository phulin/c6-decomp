#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerUnits1 : public GameCore::Interfaces::ICvUnknown {
public:
    using UnitListConstIterator = void*;

    IPlayerUnits1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::Interfaces::IUnit1 * Find(GameCore::IDType id) const = 0;
    virtual unsigned int GetSize() const = 0;
    virtual UnitListConstIterator Begin() const = 0;
    virtual UnitListConstIterator Next(UnitListConstIterator kIter) const = 0;
    virtual UnitListConstIterator End() const = 0;
    virtual GameCore::Interfaces::IUnit1 * Get(UnitListConstIterator kIter) const = 0;
};

} // namespace GameCore::Interfaces
