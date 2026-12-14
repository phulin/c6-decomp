#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IPlayerTechs1.hpp"

namespace GameCore::Exports {

class PlayerTechs : public GameCore::Interfaces::IPlayerTechs1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerTechs(GameCore::Player::Techs * pkTechs);
    PlayerTechs(const GameCore::Cache::Player::Techs * pkTechs);
    ~PlayerTechs();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c906f0
    int GetTurnsLeft(GameCore::TechTypes eTech) const override;
    // XP2 declaration 0x2c90710
    int CanResearch(GameCore::TechTypes eTech) const override;
    // XP2 declaration 0x2c90740
    int GetResearchCost(GameCore::TechTypes eTech) const override;
    // XP2 declaration 0x2c90760
    unsigned int GetResearchQueueSize() const override;
    // XP2 declaration 0x2c90790
    void GetResearchQueue(GameCore::TechTypes * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c90820
    unsigned int GetBoostListSize() const override;
    // XP2 declaration 0x2c90850
    bool HasTech(GameCore::TechTypes eType) const override;
    // XP2 declaration 0x2c90870
    void GetBoostList(bool * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c90900
    void GetCanTriggerBoostList(bool * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c909c0
    unsigned int GetResearchedListSize() const override;
    // XP2 declaration 0x2c909f0
    void GetResearchedList(bool * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c90a80
    unsigned int GetResearchProgressListSize() const override;
    // XP2 declaration 0x2c90ab0
    void GetResearchProgressList(GameCore::FixedPoint * pkBuffer, unsigned int uiBufferSize) const override;
    // XP2 declaration 0x2c90b40
    void FillCache(GameCore::PlayerTechs::Reflection::Variants1 * pkBuffer) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::Techs * m_pkPlayerTechs;  // 0x8
    const GameCore::Cache::Player::Techs * m_pkCachePlayerTechs;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
