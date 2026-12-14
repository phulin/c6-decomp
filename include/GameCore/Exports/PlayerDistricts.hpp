#pragma once

#include "xp2/types.hpp"
#include "GameCore/Interfaces/IPlayerDistricts1.hpp"

namespace GameCore::Exports {

class PlayerDistricts : public GameCore::Interfaces::IPlayerDistricts1 {
public:
    static void operator delete(void * p);
    static void* operator new(size_t bytes);
    PlayerDistricts(GameCore::Player::Districts * pkPlayerDistricts);
    PlayerDistricts(const GameCore::Cache::Player::Districts * pkPlayerDistricts);
    ~PlayerDistricts();
    void * QueryInterface(::Types::GUID guidInterface) override;
protected:
    void Destroy() override;
public:
    // XP2 declaration 0x2c8f300
    unsigned int GetSize() const override;
    // XP2 declaration 0x2c8f330
    GameCore::Interfaces::IDistrict1 * Find(GameCore::IDType id) const override;
    // XP2 declaration 0x2c8f3c0
    // DWARF: virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Begin() const;
    xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> Begin() const override;
    // XP2 declaration 0x2c8f400
    // DWARF: virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator End() const;
    xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> End() const override;
    // XP2 declaration 0x2c8f440
    // DWARF: virtual GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator Next(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const;
    xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> Next(xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> kIter) const override;
    // XP2 declaration 0x2c8f490
    // DWARF: virtual GameCore::Interfaces::IDistrict1 * Get(GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator kIter) const;
    GameCore::Interfaces::IDistrict1 * Get(xp2::Type<"GameCore::Interfaces::IPlayerDistricts1::DistrictListConstIterator"> kIter) const override;
protected:
    unsigned int IncrementReference();
    unsigned int DecrementReference();
private:
    GameCore::Player::Districts * m_pkPlayerDistricts;  // 0x8
    const GameCore::Cache::Player::Districts * m_pkCachePlayerDistricts;  // 0x10
    unsigned int m_uiRefCount;  // 0x18
};

} // namespace GameCore::Exports
