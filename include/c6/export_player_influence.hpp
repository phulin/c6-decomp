#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerInfluence
namespace GameCore::Exports {
class PlayerInfluence : public GameCore::Interfaces::IPlayerInfluence1 {
public:
    // XP2 declaration 0x2c8fc50
    PlayerInfluence(GameCore::Player::Influence * pkInfluence);
    // XP2 declaration 0x2c8fc90
    PlayerInfluence(const GameCore::Cache::Player::Influence * pkInfluence);
    // XP2 declaration 0x2c8fcd0
    ~PlayerInfluence();
    // XP2 declaration 0x2c8fce0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8fd50
    virtual bool CanGiveInfluence() const;  // virtual slot 2
    // XP2 declaration 0x2c8fd70
    virtual GameCore::FixedPoint GetPointsEarned() const;  // virtual slot 3
    // XP2 declaration 0x2c8fda0
    virtual GameCore::FixedPoint GetPointsPerTurn() const;  // virtual slot 4
    // XP2 declaration 0x2c8fdd0
    virtual int GetPointsThreshold() const;  // virtual slot 5
    // XP2 declaration 0x2c8fdf0
    virtual int GetTokensPerThreshold() const;  // virtual slot 6
    // XP2 declaration 0x2c8fe10
    virtual int GetTokensToGive() const;  // virtual slot 7
    // XP2 declaration 0x2c8fe30
    virtual bool CanReceiveInfluence() const;  // virtual slot 8
    // XP2 declaration 0x2c8fe50
    virtual GameCore::PlayerTypes GetSuzerain() const;  // virtual slot 9
    // XP2 declaration 0x2c8fe70
    virtual int GetTokensReceived(GameCore::PlayerTypes eFromPlayer) const;  // virtual slot 10
    // XP2 declaration 0x2c8fe90
    virtual int GetMostTokensReceived() const;  // virtual slot 11
    // XP2 declaration 0x2c8feb0
    virtual void FillCache(GameCore::PlayerInfluence::Reflection::Variants1 * pkBuffer);  // virtual slot 12
protected:
    GameCore::Player::Influence * m_pkPlayerInfluence;  // offset 0x8
    const GameCore::Cache::Player::Influence * m_pkCachePlayerInfluence;  // offset 0x10
    // XP2 declaration 0x2c8fd40
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x18
protected:
    // XP2 declaration 0x2c8ff00
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8ff10
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8fc30
    static void operator delete(void * p);
    // XP2 declaration 0x2c8fc40
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
