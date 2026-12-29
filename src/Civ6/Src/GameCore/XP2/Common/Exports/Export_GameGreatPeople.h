#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Game { class GreatPeople; }
namespace GameCore::GameGreatPeople::Reflection { struct TimelineEntry1; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IGameGreatPeople.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Exports {

class GameGreatPeople : public GameCore::Interfaces::IGameGreatPeople1 {
protected:
    GameCore::Game::GreatPeople * m_pkGameGreatPeople;
private:
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c88320
    GameGreatPeople(GameCore::Game::GreatPeople * pkGameGreatPeople);
    // XP2 declaration 0x2c88350
    ~GameGreatPeople();
    // XP2 declaration 0x2c88360
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c883d0
    virtual int GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);
    // XP2 declaration 0x2c883e0
    virtual bool CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);
    // XP2 declaration 0x2c883f0
    virtual int GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);
    // XP2 declaration 0x2c88400
    virtual bool CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);
    // XP2 declaration 0x2c88410
    virtual int GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2c88420
    virtual bool CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield);
    // XP2 declaration 0x2c88430
    virtual uint GetTimelineSize();
    // XP2 declaration 0x2c88440
    virtual void GetTimeline(GameCore::GameGreatPeople::Reflection::TimelineEntry1 * pkBuffer, uint uiBufferSize);
protected:
    // XP2 declaration 0x2c883c0
    virtual void Destroy();
    // XP2 declaration 0x2c88490
    unsigned int IncrementReference();
    // XP2 declaration 0x2c884a0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88300
    static void operator delete(void * p);
    // XP2 declaration 0x2c88310
    static void * operator new(size_t bytes);
};

inline unsigned int GameGreatPeople::IncrementReference() {
    return ++m_uiRefCount;
}
}
namespace GameCore::Exports {
inline unsigned int GameGreatPeople::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline GameGreatPeople::~GameGreatPeople() = default;
}
