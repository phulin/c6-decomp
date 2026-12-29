#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Interfaces { class IUnit1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IPlayerUnits1 : public GameCore::Interfaces::ICvUnknown {
public:
    using UnitListConstIterator = void *;
    // XP2 declaration 0x2c91450
    static ::Types::GUID GetInterfaceId();
    virtual GameCore::Interfaces::IUnit1 * Find(GameCore::IDType) const = 0;
    virtual uint GetSize() const = 0;
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Begin() const = 0;
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Next(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator) const = 0;
    virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator End() const = 0;
    virtual GameCore::Interfaces::IUnit1 * Get(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator) const = 0;
};

} // namespace GameCore::Interfaces
