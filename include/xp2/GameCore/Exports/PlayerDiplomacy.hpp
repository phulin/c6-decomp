#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerDiplomacy1.hpp"
#include "xp2/GameCore/Interfaces/IPlayerDiplomacy2.hpp"

namespace xp2::GameCore::Exports {

class PlayerDiplomacy : public GameCore::Interfaces::IPlayerDiplomacy1, public GameCore::Interfaces::IPlayerDiplomacy2 {
public:
    // XP2 declaration 0x2c8ec80
    static void operator delete(void * p);
    // XP2 declaration 0x2c8ec90
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8eca0
    PlayerDiplomacy(GameCore::Player::Diplomacy * pkDiplomacy);
    // XP2 declaration 0x2c8ecf0
    PlayerDiplomacy(const GameCore::Cache::Player::Diplomacy * pkDiplomacy);
    // XP2 declaration 0x2c8ed40
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8edd0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8edf0
    virtual bool IsAtWarWith(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c8ee10
    virtual bool IsEnforcingBorders(GameCore::PlayerTypes ePlayer) const;
    // XP2 declaration 0x2c8ee30
    virtual void FillCache(GameCore::PlayerDiplomacy::Reflection::Variants1 * pkBuffer);
    // XP2 declaration 0x2c8ee40
    virtual int GetMinAllianceLevel() const;
    // XP2 declaration 0x2c8ef30
    virtual int GetMaxAllianceLevel() const;
    // XP2 declaration 0x2c8f020
    virtual float GetAverageAllianceLevel() const;
protected:
    // XP2 declaration 0x2c8f190
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8f1c0
    unsigned int DecrementReference();
private:
    GameCore::Player::Diplomacy * m_pkPlayerDiplomacy;  // 0x10
    const GameCore::Cache::Player::Diplomacy * m_pkCachePlayerDiplomacy;  // 0x18
    unsigned int m_uiRefCount;  // 0x20
};

} // namespace xp2::GameCore::Exports
