#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerTechs1.hpp"

namespace xp2::GameCore::Exports {

class PlayerTechs : public GameCore::Interfaces::IPlayerTechs1 {
public:
    // XP2 declaration 0x2c905d0
    static void operator delete(void * p);
    // XP2 declaration 0x2c905e0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c905f0
    PlayerTechs(GameCore::Player::Techs * pkTechs);
    // XP2 declaration 0x2c90630
    PlayerTechs(const GameCore::Cache::Player::Techs * pkTechs);
    // XP2 declaration 0x2c90670
    ~PlayerTechs();
    // XP2 declaration 0x2c90680
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c906e0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c906f0
    virtual int GetTurnsLeft(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c90710
    virtual int CanResearch(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c90740
    virtual int GetResearchCost(GameCore::TechTypes eTech) const;
    // XP2 declaration 0x2c90760
    virtual unsigned int GetResearchQueueSize() const;
    // XP2 declaration 0x2c90790
    virtual void GetResearchQueue(GameCore::TechTypes * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c90820
    virtual unsigned int GetBoostListSize() const;
    // XP2 declaration 0x2c90850
    virtual bool HasTech(GameCore::TechTypes eType) const;
    // XP2 declaration 0x2c90870
    virtual void GetBoostList(bool * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c90900
    virtual void GetCanTriggerBoostList(bool * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c909c0
    virtual unsigned int GetResearchedListSize() const;
    // XP2 declaration 0x2c909f0
    virtual void GetResearchedList(bool * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c90a80
    virtual unsigned int GetResearchProgressListSize() const;
    // XP2 declaration 0x2c90ab0
    virtual void GetResearchProgressList(GameCore::FixedPoint * pkBuffer, unsigned int uiBufferSize) const;
    // XP2 declaration 0x2c90b40
    virtual void FillCache(GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer) const;
protected:
    // XP2 declaration 0x2c90b90
    unsigned int IncrementReference();
    // XP2 declaration 0x2c90ba0
    unsigned int DecrementReference();
private:
    GameCore::Player::Techs * m_pkPlayerTechs;  // 0x8
    const GameCore::Cache::Player::Techs * m_pkCachePlayerTechs;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
