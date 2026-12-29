#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace Localization { class String; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IMapFeatureManager1 : public GameCore::Interfaces::ICvUnknown {
public:
    using NamedVolcanoTypesVector = eastl::vector<GameCore::NamedVolcanoTypes, eastl::allocator>;
    // XP2 declaration 0x2c8a850
    static ::Types::GUID GetInterfaceId();
    virtual bool IsVolcano(int) const = 0;
    virtual uint GetNumVolcanoes() const = 0;
    virtual GameCore::NamedVolcanoTypes GetVolcanoTypeAtIndex(uint) const = 0;
    virtual GameCore::NamedVolcanoTypes GetVolcanoType(int) const = 0;
    virtual GameCore::Interfaces::IMapFeatureManager1::NamedVolcanoTypesVector GetVolcanosEffecting(int) const = 0;
    virtual Localization::String GetVolcanoName(int) const = 0;
    virtual Localization::String GetVolcanoName(GameCore::NamedVolcanoTypes) const = 0;
    virtual GameCore::PlotCoord GetVolcanoLocation(GameCore::NamedVolcanoTypes) const = 0;
    virtual int GetPercentVolcanoesActive() const = 0;
    virtual int GetNumActiveVolcanoes() const = 0;
    virtual int GetTotalVolcanoes() const = 0;
    virtual int GetNumNormalVolcanoes(bool) const = 0;
    virtual int GetNumEruptions() const = 0;
    virtual bool CanSufferEruption(int) const = 0;
    virtual bool IsActive(int) const = 0;
    virtual bool IsErupting(int, GameCore::RandomEventSeverityTypes *, int *) const = 0;
    virtual bool IsAffectedByEruption(int, GameCore::RandomEventSeverityTypes *, int *) const = 0;
    virtual GameCore::FixedPoint GetVolcanicPeriod(int, int) const = 0;
};

} // namespace GameCore::Interfaces

#include "Reconstruction/inc/Localization/String.hpp"
namespace GameCore::Interfaces {
inline ::Types::GUID IMapFeatureManager1::GetInterfaceId() {
    static const ::Types::GUID id = {0x9ac1e6dd, 0x06bd, 0x4a3b,
            {0xb8, 0x8c, 0x20, 0xe1, 0x31, 0x66, 0x31, 0x73}};
    return id;
}
}
