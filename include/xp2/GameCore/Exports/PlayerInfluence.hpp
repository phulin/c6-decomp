#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerInfluence1.hpp"

namespace xp2::GameCore::Exports {

class PlayerInfluence : public GameCore::Interfaces::IPlayerInfluence1 {
public:
    // XP2 declaration 0x2c8fc30
    static void operator delete(void * p);
    // XP2 declaration 0x2c8fc40
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8fc50
    PlayerInfluence(GameCore::Player::Influence * pkInfluence);
    // XP2 declaration 0x2c8fc90
    PlayerInfluence(const GameCore::Cache::Player::Influence * pkInfluence);
    // XP2 declaration 0x2c8fcd0
    ~PlayerInfluence();
    // XP2 declaration 0x2c8fce0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8fd40
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8fd50
    virtual bool CanGiveInfluence() const;
    // XP2 declaration 0x2c8fd70
    virtual GameCore::FixedPoint GetPointsEarned() const;
    // XP2 declaration 0x2c8fda0
    virtual GameCore::FixedPoint GetPointsPerTurn() const;
    // XP2 declaration 0x2c8fdd0
    virtual int GetPointsThreshold() const;
    // XP2 declaration 0x2c8fdf0
    virtual int GetTokensPerThreshold() const;
    // XP2 declaration 0x2c8fe10
    virtual int GetTokensToGive() const;
    // XP2 declaration 0x2c8fe30
    virtual bool CanReceiveInfluence() const;
    // XP2 declaration 0x2c8fe50
    virtual GameCore::PlayerTypes GetSuzerain() const;
    // XP2 declaration 0x2c8fe70
    virtual int GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const;
    // XP2 declaration 0x2c8fe90
    virtual int GetMostTokensReceived() const;
    // XP2 declaration 0x2c8feb0
    virtual void FillCache(GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer);
protected:
    // XP2 declaration 0x2c8ff00
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8ff10
    unsigned int DecrementReference();
private:
    GameCore::Player::Influence * m_pkPlayerInfluence;  // 0x8
    const GameCore::Cache::Player::Influence * m_pkCachePlayerInfluence;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
