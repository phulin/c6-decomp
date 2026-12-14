#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IGameReligion1 : public GameCore::Interfaces::ICvUnknown {
public:
    IGameReligion1();
    static ::Types::GUID GetInterfaceId();

    virtual unsigned int GetReligionsSize() = 0;
    virtual void GetReligions(GameCore::GameReligion::Reflection::ReligionEntry1 * pkBuffer, unsigned int uiBufferSize) = 0;
    virtual bool HasBeenFounded(GameCore::ReligionTypes eReligion) const = 0;
    virtual bool HasBeliefEachType(GameCore::ReligionTypes eReligion, GameCore::PlayerTypes ePlayer) const = 0;
    virtual bool IsInSomePantheon(GameCore::BeliefTypes eBelief) const = 0;
    virtual bool IsInSomeReligion(GameCore::BeliefTypes eBelief) const = 0;
    virtual bool IsNewTypeForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const = 0;
    virtual bool IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const = 0;
};

} // namespace GameCore::Interfaces
