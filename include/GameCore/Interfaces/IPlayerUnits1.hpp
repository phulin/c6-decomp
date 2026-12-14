#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerUnits1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerUnits1();
    static ::Types::GUID GetInterfaceId();

    virtual GameCore::Interfaces::IUnit1 * Find(GameCore::IDType id) const = 0;
    virtual unsigned int GetSize() const = 0;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> Begin() const = 0;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> Next(xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> kIter) const = 0;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> End() const = 0;
    virtual GameCore::Interfaces::IUnit1 * Get(xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> kIter) const = 0;
};

} // namespace GameCore::Interfaces
