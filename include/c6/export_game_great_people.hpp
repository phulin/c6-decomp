#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::GameGreatPeople
namespace GameCore::Exports {
class GameGreatPeople : public GameCore::Interfaces::IGameGreatPeople1 {
public:
    // XP2 declaration 0x2c88320
    GameGreatPeople(GameCore::Game::GreatPeople * pkGameGreatPeople);
    // XP2 declaration 0x2c88350
    ~GameGreatPeople();
    // XP2 declaration 0x2c88360
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c883d0
    virtual int GetRecruitCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);  // virtual slot 2
    // XP2 declaration 0x2c883e0
    virtual bool CanRecruitPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);  // virtual slot 3
    // XP2 declaration 0x2c883f0
    virtual int GetRejectCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);  // virtual slot 4
    // XP2 declaration 0x2c88400
    virtual bool CanRejectPerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual);  // virtual slot 5
    // XP2 declaration 0x2c88410
    virtual int GetPatronizeCost(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield);  // virtual slot 6
    // XP2 declaration 0x2c88420
    virtual bool CanPatronizePerson(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield);  // virtual slot 7
    // XP2 declaration 0x2c88430
    virtual uint GetTimelineSize();  // virtual slot 8
    // XP2 declaration 0x2c88440
    virtual void GetTimeline(GameCore::GameGreatPeople::Reflection::TimelineEntry1 * pkBuffer, uint uiBufferSize);  // virtual slot 9
protected:
    GameCore::Game::GreatPeople * m_pkGameGreatPeople;  // offset 0x8
    // XP2 declaration 0x2c883c0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c88490
    unsigned int IncrementReference();
    // XP2 declaration 0x2c884a0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c88300
    static void operator delete(void * p);
    // XP2 declaration 0x2c88310
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
