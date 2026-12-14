#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IPlayerInfluence1.hpp"

namespace GameCore::Exports {

class PlayerInfluence : public GameCore::Interfaces::IPlayerInfluence1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerInfluence(GameCore::Player::Influence * pkInfluence);
    PlayerInfluence(const GameCore::Cache::Player::Influence * pkInfluence);
    ~PlayerInfluence();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8fd50
    bool CanGiveInfluence() const override;
    // XP2 declaration 0x2c8fd70
    GameCore::FixedPoint GetPointsEarned() const override;
    // XP2 declaration 0x2c8fda0
    GameCore::FixedPoint GetPointsPerTurn() const override;
    // XP2 declaration 0x2c8fdd0
    int GetPointsThreshold() const override;
    // XP2 declaration 0x2c8fdf0
    int GetTokensPerThreshold() const override;
    // XP2 declaration 0x2c8fe10
    int GetTokensToGive() const override;
    // XP2 declaration 0x2c8fe30
    bool CanReceiveInfluence() const override;
    // XP2 declaration 0x2c8fe50
    GameCore::PlayerTypes GetSuzerain() const override;
    // XP2 declaration 0x2c8fe70
    int GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const override;
    // XP2 declaration 0x2c8fe90
    int GetMostTokensReceived() const override;
    // XP2 declaration 0x2c8feb0
    void FillCache(GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer) override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::Influence * m_pkPlayerInfluence;  // 0x8
    const GameCore::Cache::Player::Influence * m_pkCachePlayerInfluence;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
