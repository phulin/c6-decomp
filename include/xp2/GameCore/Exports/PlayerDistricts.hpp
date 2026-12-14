#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IPlayerDistricts1.hpp"

namespace xp2::GameCore::Exports {

class PlayerDistricts : public GameCore::Interfaces::IPlayerDistricts1 {
public:
    // XP2 declaration 0x2c8f1e0
    static void operator delete(void * p);
    // XP2 declaration 0x2c8f1f0
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8f200
    PlayerDistricts(GameCore::Player::Districts * pkPlayerDistricts);
    // XP2 declaration 0x2c8f240
    PlayerDistricts(const GameCore::Cache::Player::Districts * pkPlayerDistricts);
    // XP2 declaration 0x2c8f280
    ~PlayerDistricts();
    // XP2 declaration 0x2c8f290
    virtual void * QueryInterface(Types::GUID guidInterface);
protected:
    // XP2 declaration 0x2c8f2f0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8f300
    virtual unsigned int GetSize() const;
    // XP2 declaration 0x2c8f330
    virtual GameCore::Interfaces::IDistrict1 * Find(GameCore::IDType id) const;
    // XP2 declaration 0x2c8f3c0
    // DWARF: virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Begin() const;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> Begin() const;
    // XP2 declaration 0x2c8f400
    // DWARF: virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator End() const;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> End() const;
    // XP2 declaration 0x2c8f440
    // DWARF: virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Next(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const;
    virtual xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> Next(xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> kIter) const;
    // XP2 declaration 0x2c8f490
    // DWARF: virtual GameCore::Interfaces::IDistrict1 * Get(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const;
    virtual GameCore::Interfaces::IDistrict1 * Get(xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> kIter) const;
protected:
    // XP2 declaration 0x2c8f560
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8f570
    unsigned int DecrementReference();
private:
    GameCore::Player::Districts * m_pkPlayerDistricts;  // 0x8
    const GameCore::Cache::Player::Districts * m_pkCachePlayerDistricts;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace xp2::GameCore::Exports
