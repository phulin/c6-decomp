#pragma once

#include "Libraries.hpp"

namespace GameCore::GameReligion::Reflection { struct ReligionEntry1; }

#include "GameCore/BeliefTypes.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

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
