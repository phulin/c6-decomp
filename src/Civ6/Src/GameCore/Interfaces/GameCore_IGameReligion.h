#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GameReligion::Reflection { struct ReligionEntry1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Interfaces {

class IGameReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c88c20
    static ::Types::GUID GetInterfaceId();
    virtual uint GetReligionsSize() = 0;
    virtual void GetReligions(GameCore::GameReligion::Reflection::ReligionEntry1 *, uint) = 0;
    virtual bool HasBeenFounded(GameCore::ReligionTypes) const = 0;
    virtual bool HasBeliefEachType(GameCore::ReligionTypes, GameCore::PlayerTypes) const = 0;
    virtual bool IsInSomePantheon(GameCore::BeliefTypes) const = 0;
    virtual bool IsInSomeReligion(GameCore::BeliefTypes) const = 0;
    virtual bool IsNewTypeForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const = 0;
    virtual bool IsTooManyForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const = 0;
};

} // namespace GameCore::Interfaces

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameReligion_Reflection.h"
namespace GameCore::Interfaces {
inline ::Types::GUID IGameReligion1::GetInterfaceId() {
    static const ::Types::GUID id = {0x9b74f92f, 0xaa18, 0x4ee8,
            {0xa5, 0x8e, 0xbe, 0x4c, 0xa4, 0x55, 0xd5, 0x2e}};
    return id;
}
}
