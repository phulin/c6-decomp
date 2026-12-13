#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerTechs
namespace GameCore::Exports {
class PlayerTechs : public GameCore::Interfaces::IPlayerTechs1 {
public:
    // XP2 declaration 0x2c905f0
    PlayerTechs(GameCore::Player::Techs * pkTechs);
    // XP2 declaration 0x2c90630
    PlayerTechs(const GameCore::Cache::Player::Techs * pkTechs);
    // XP2 declaration 0x2c90670
    ~PlayerTechs();
    // XP2 declaration 0x2c90680
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c906f0
    virtual int GetTurnsLeft(GameCore::TechTypes eTech) const;  // virtual slot 2
    // XP2 declaration 0x2c90710
    virtual int CanResearch(GameCore::TechTypes eTech) const;  // virtual slot 3
    // XP2 declaration 0x2c90740
    virtual int GetResearchCost(GameCore::TechTypes eTech) const;  // virtual slot 4
    // XP2 declaration 0x2c90760
    virtual uint GetResearchQueueSize() const;  // virtual slot 5
    // XP2 declaration 0x2c90790
    virtual void GetResearchQueue(GameCore::TechTypes * pkBuffer, uint uiBufferSize) const;  // virtual slot 6
    // XP2 declaration 0x2c90850
    virtual bool HasTech(GameCore::TechTypes eType) const;  // virtual slot 7
    // XP2 declaration 0x2c90820
    virtual uint GetBoostListSize() const;  // virtual slot 8
    // XP2 declaration 0x2c90870
    virtual void GetBoostList(bool * pkBuffer, uint uiBufferSize) const;  // virtual slot 9
    // XP2 declaration 0x2c90900
    virtual void GetCanTriggerBoostList(bool * pkBuffer, uint uiBufferSize) const;  // virtual slot 10
    // XP2 declaration 0x2c909c0
    virtual uint GetResearchedListSize() const;  // virtual slot 11
    // XP2 declaration 0x2c909f0
    virtual void GetResearchedList(bool * pkBuffer, uint uiBufferSize) const;  // virtual slot 12
    // XP2 declaration 0x2c90a80
    virtual uint GetResearchProgressListSize() const;  // virtual slot 13
    // XP2 declaration 0x2c90ab0
    virtual void GetResearchProgressList(GameCore::FixedPoint * pkBuffer, uint uiBufferSize) const;  // virtual slot 14
    // XP2 declaration 0x2c90b40
    virtual void FillCache(GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer) const;  // virtual slot 15
protected:
    GameCore::Player::Techs * m_pkPlayerTechs;  // offset 0x8
    const GameCore::Cache::Player::Techs * m_pkCachePlayerTechs;  // offset 0x10
    // XP2 declaration 0x2c906e0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c90b90
    unsigned int IncrementReference();
    // XP2 declaration 0x2c90ba0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c905d0
    static void operator delete(void * p);
    // XP2 declaration 0x2c905e0
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
