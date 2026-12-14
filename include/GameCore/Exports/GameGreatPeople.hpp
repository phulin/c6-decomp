#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IGameGreatPeople1.hpp"

namespace GameCore::Exports {

class GameGreatPeople : public GameCore::Interfaces::IGameGreatPeople1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    GameGreatPeople(GameCore::Game::GreatPeople * pkGameGreatPeople);
    ~GameGreatPeople();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c883d0
    int GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) override;
    // XP2 declaration 0x2c883e0
    bool CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) override;
    // XP2 declaration 0x2c883f0
    int GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) override;
    // XP2 declaration 0x2c88400
    bool CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual) override;
    // XP2 declaration 0x2c88410
    int GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) override;
    // XP2 declaration 0x2c88420
    bool CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) override;
    // XP2 declaration 0x2c88430
    unsigned int GetTimelineSize() override;
    // XP2 declaration 0x2c88440
    void GetTimeline(GameCore::GameGreatPeople::Reflection::TimelineEntry1 * pkBuffer, unsigned int uiBufferSize) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Game::GreatPeople * m_pkGameGreatPeople;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
