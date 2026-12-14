#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerUnits1.hpp"

namespace xp2::GameCore::Exports {

class PlayerUnits : public GameCore::Interfaces::IPlayerUnits1 {
public:
    // XP2 declaration 0x2c910f0
    static void operator delete(void * p);
    // XP2 declaration 0x2c91100
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c91110
    PlayerUnits(GameCore::Player::Units * pkPlayerUnits);
    // XP2 declaration 0x2c91150
    PlayerUnits(const GameCore::Cache::Player::Units * pkPlayerUnits);
    // XP2 declaration 0x2c91190
    ~PlayerUnits();
    // XP2 declaration 0x2c911a0
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c91200
    virtual void Destroy();
public:
    // XP2 declaration 0x2c91210
    virtual GameCore::Interfaces::IUnit1 * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2c912a0
    virtual unsigned int GetSize() const;
    // XP2 declaration 0x2c912d0
    // DWARF: virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Begin() const;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> Begin() const;
    // XP2 declaration 0x2c91310
    // DWARF: virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator End() const;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> End() const;
    // XP2 declaration 0x2c91350
    // DWARF: virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Next(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> Next(xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> kIter) const;
    // XP2 declaration 0x2c913a0
    // DWARF: virtual GameCore::Interfaces::IUnit1 * Get(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const;
    virtual GameCore::Interfaces::IUnit1 * Get(xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> kIter) const;
protected:
    // XP2 declaration 0x2c91470
    unsigned int IncrementReference();
    // XP2 declaration 0x2c91480
    unsigned int DecrementReference();
private:
    GameCore::Player::Units * m_pkPlayerUnits;  // 0x8
    const GameCore::Cache::Player::Units * m_pkCachePlayerUnits;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
