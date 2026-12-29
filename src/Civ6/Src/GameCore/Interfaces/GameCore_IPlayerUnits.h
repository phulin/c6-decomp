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

#include "Civ6/Src/GameCore/Interfaces/GameCore_IUnit.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerUnits1::GetInterfaceId() {
    static const ::Types::GUID id = {0xac276894, 0xeece, 0x407e,
            {0x9f, 0x05, 0x7b, 0xb6, 0x16, 0x49, 0x0b, 0x7b}};
    return id;
}
}
