#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IPlayerUnits1.hpp"

namespace GameCore::Exports {

class PlayerUnits : public GameCore::Interfaces::IPlayerUnits1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerUnits(GameCore::Player::Units * pkPlayerUnits);
    PlayerUnits(const GameCore::Cache::Player::Units * pkPlayerUnits);
    ~PlayerUnits();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c91210
    GameCore::Interfaces::IUnit1 * Find(GameCore::IDType id) const override;
    // XP2 declaration 0x2c912a0
    unsigned int GetSize() const override;
    // XP2 declaration 0x2c912d0
    // DWARF: virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Begin() const;
    xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> Begin() const override;
    // XP2 declaration 0x2c91310
    // DWARF: virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator End() const;
    xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> End() const override;
    // XP2 declaration 0x2c91350
    // DWARF: virtual GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator Next(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const;
    xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> Next(xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> kIter) const override;
    // XP2 declaration 0x2c913a0
    // DWARF: virtual GameCore::Interfaces::IUnit1 * Get(GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator kIter) const;
    GameCore::Interfaces::IUnit1 * Get(xp2::Type<"GameCore::Interfaces::IPlayerUnits1::UnitListConstIterator"> kIter) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::Units * m_pkPlayerUnits;  // 0x8
    const GameCore::Cache::Player::Units * m_pkCachePlayerUnits;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
