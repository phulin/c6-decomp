#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IGameGreatPeople1 : public GameCore::Interfaces::ICvUnknown {
public:
    IGameGreatPeople1();
    static ::Types::GUID GetInterfaceId();

    virtual int GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) = 0;
    virtual bool CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) = 0;
    virtual int GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) = 0;
    virtual bool CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) = 0;
    virtual int GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) = 0;
    virtual bool CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) = 0;
    virtual unsigned int GetTimelineSize() = 0;
    virtual void GetTimeline(GameCore::GameGreatPeople::Reflection::TimelineEntry1 * pkBuffer, unsigned int uiBufferSize) = 0;
};

} // namespace GameCore::Interfaces
