#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Interfaces {

using CivicList = eastl::vector<GameCore::CivicTypes, eastl::allocator>;

} // namespace GameCore::Interfaces

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IGameCulture1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c86b40
    static ::Types::GUID GetInterfaceId();
    virtual bool HasCivic(GameCore::CivicTypes) const = 0;
    virtual uint GetNumCivics() const = 0;
    virtual int GetCivicCost(GameCore::CivicTypes) const = 0;
    virtual int GetActiveCivics(GameCore::Interfaces::CivicList *) const = 0;
    virtual int GetCivicPrerequisites(GameCore::CivicTypes, GameCore::Interfaces::CivicList *) const = 0;
};

} // namespace GameCore::Interfaces

namespace GameCore::Interfaces {

// Linux XP2 RVA 0x2c86b40
inline ::Types::GUID IGameCulture1::GetInterfaceId() {
    static const ::Types::GUID id = {0xce708324, 0xe3ae, 0x47a8, {0xac, 0x39, 0x6a, 0x32, 0x97, 0xb2, 0x77, 0xcd}};
    return id;
}

} // namespace GameCore::Interfaces
