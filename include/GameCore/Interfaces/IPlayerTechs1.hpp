#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/ICvUnknown.hpp"

namespace GameCore::Interfaces {

class IPlayerTechs1 : public GameCore::Interfaces::ICvUnknown {
public:
    IPlayerTechs1();
    static ::Types::GUID GetInterfaceId();

    virtual int GetTurnsLeft(GameCore::TechTypes eTech) const = 0;
    virtual int CanResearch(GameCore::TechTypes eTech) const = 0;
    virtual int GetResearchCost(GameCore::TechTypes eTech) const = 0;
    virtual unsigned int GetResearchQueueSize() const = 0;
    virtual void GetResearchQueue(GameCore::TechTypes * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual bool HasTech(GameCore::TechTypes eType) const = 0;
    virtual unsigned int GetBoostListSize() const = 0;
    virtual void GetBoostList(bool * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual void GetCanTriggerBoostList(bool * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual unsigned int GetResearchedListSize() const = 0;
    virtual void GetResearchedList(bool * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual unsigned int GetResearchProgressListSize() const = 0;
    virtual void GetResearchProgressList(GameCore::FixedPoint * pkBuffer, unsigned int uiBufferSize) const = 0;
    virtual void FillCache(GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer) const = 0;
};

} // namespace GameCore::Interfaces
