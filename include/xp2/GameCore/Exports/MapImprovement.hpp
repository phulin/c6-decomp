#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Interfaces/IMapImprovement1.hpp"

namespace xp2::GameCore::Exports {

class MapImprovement : public GameCore::Interfaces::IMapImprovement1 {
public:
    // XP2 declaration 0x2c8b530
    static void operator delete(void * p);
    // XP2 declaration 0x2c8b540
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8b550
    MapImprovement(GameCore::Map::Improvement::Instance kImprovement);
    // XP2 declaration 0x2c8b580
    ~MapImprovement();
    // XP2 declaration 0x2c8b590
    virtual void * QueryInterface(Types::GUID guidInterface);
private:
    // XP2 declaration 0x2c8b5f0
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8b600
    virtual GameCore::ImprovementTypes GetType() const;
    // XP2 declaration 0x2c8b630
    virtual GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2c8b660
    virtual GameCore::Player::ComponentID GetID() const;
    // XP2 declaration 0x2c8b6a0
    virtual bool HasDirection(GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2c8b6e0
    virtual unsigned int GetDirections() const;
    // XP2 declaration 0x2c8b710
    virtual bool IsPillaged() const;
    // XP2 declaration 0x2c8b740
    // DWARF: virtual const GameCore::Interfaces::IMapImprovement1::PropertyMap & GetProperties() const;
    virtual const xp2::Type<"GameCore::Interfaces::IMapImprovement1::PropertyMap"> & GetProperties() const;
protected:
    // XP2 declaration 0x2c8b7b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8b7c0
    unsigned int DecrementReference();
private:
    xp2::Type<"GameCore::Map::Improvement::Instance"> m_kImprovement;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace xp2::GameCore::Exports
