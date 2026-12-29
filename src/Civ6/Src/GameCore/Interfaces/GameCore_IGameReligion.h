#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GameReligion::Reflection { struct ReligionEntry1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
