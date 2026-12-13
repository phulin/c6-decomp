#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::PlayerDiplomacy
namespace GameCore::Exports {
class PlayerDiplomacy : public GameCore::Interfaces::IPlayerDiplomacy1, public GameCore::Interfaces::IPlayerDiplomacy2 {
public:
    // XP2 declaration 0x2c8eca0
    PlayerDiplomacy(GameCore::Player::Diplomacy * pkDiplomacy);
    // XP2 declaration 0x2c8ecf0
    PlayerDiplomacy(const GameCore::Cache::Player::Diplomacy * pkDiplomacy);
    // No separate body
    ~PlayerDiplomacy();
    // XP2 declaration 0x2c8ed40
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8edf0
    virtual bool IsAtWarWith(GameCore::PlayerTypes ePlayer) const;  // virtual slot 2
    // XP2 declaration 0x2c8ee10
    virtual bool IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const;  // virtual slot 3
    // XP2 declaration 0x2c8ee30
    virtual void FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 * pkBuffer);  // virtual slot 4
    // XP2 declaration 0x2c8ee40
    virtual int GetMinAllianceLevel() const;  // virtual slot 5
    // XP2 declaration 0x2c8ef30
    virtual int GetMaxAllianceLevel() const;  // virtual slot 6
    // XP2 declaration 0x2c8f020
    virtual float GetAverageAllianceLevel() const;  // virtual slot 7
protected:
    GameCore::Player::Diplomacy * m_pkPlayerDiplomacy;  // offset 0x10
    const GameCore::Cache::Player::Diplomacy * m_pkCachePlayerDiplomacy;  // offset 0x18
    // XP2 declaration 0x2c8edd0
    virtual void Destroy();  // virtual slot 1
private:
    uint m_uiRefCount;  // offset 0x20
protected:
    // XP2 declaration 0x2c8f190
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8f1c0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8ec80
    static void operator delete(void * p);
    // XP2 declaration 0x2c8ec90
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
