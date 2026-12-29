#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::PlayerDiplomacy::Reflection { struct Variants1; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"

namespace GameCore::Interfaces {

class IPlayerDiplomacy1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f170
    static ::Types::GUID GetInterfaceId();
    virtual bool IsAtWarWith(GameCore::PlayerTypes) const = 0;
    virtual bool IsEnforcingBorders(GameCore::PlayerTypes) const = 0;
    virtual void FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 *) = 0;
};

class IPlayerDiplomacy2 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8f1a0
    static ::Types::GUID GetInterfaceId();
    virtual int GetMinAllianceLevel() const = 0;
    virtual int GetMaxAllianceLevel() const = 0;
    virtual float GetAverageAllianceLevel() const = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerDiplomacy_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerDiplomacy1::GetInterfaceId() {
    static const ::Types::GUID id = {0x3cb43b23, 0x5f6e, 0x4a5d,
            {0x80, 0x0d, 0x4f, 0x6f, 0xf3, 0x53, 0x81, 0x02}};
    return id;
}
}

namespace GameCore::Interfaces {
inline ::Types::GUID IPlayerDiplomacy2::GetInterfaceId() {
    static const ::Types::GUID id = {0xc11f2e25, 0x23c0, 0x43ff,
            {0x99, 0x2e, 0x67, 0x27, 0xc0, 0xfd, 0xcb, 0x6e}};
    return id;
}
}
