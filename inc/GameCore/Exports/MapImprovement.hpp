#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }

#include "GameCore/DirectionTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Interfaces/IMapImprovement1.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/GUID.hpp"
#include "uint.hpp"

namespace GameCore::Exports {

class MapImprovement : public GameCore::Interfaces::IMapImprovement1 {
    GameCore::Map::Improvement::Instance m_kImprovement;
    uint m_uiRefCount;
public:
    // XP2 declaration 0x2c8b550
    MapImprovement(GameCore::Map::Improvement::Instance kImprovement);
    // XP2 declaration 0x2c8b580
    ~MapImprovement();
    // XP2 declaration 0x2c8b590
    virtual void * QueryInterface(::Types::GUID guidInterface);
    // XP2 declaration 0x2c8b600
    virtual GameCore::ImprovementTypes GetType() const;
    // XP2 declaration 0x2c8b630
    virtual GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2c8b660
    virtual GameCore::Player::ComponentID GetID() const;
    // XP2 declaration 0x2c8b6a0
    virtual bool HasDirection(GameCore::DirectionTypes eDirection) const;
    // XP2 declaration 0x2c8b6e0
    virtual uint GetDirections() const;
    // XP2 declaration 0x2c8b710
    virtual bool IsPillaged() const;
    // XP2 declaration 0x2c8b740
    virtual const GameCore::Interfaces::IMapImprovement1::PropertyMap & GetProperties() const;
private:
    // XP2 declaration 0x2c8b5f0
    virtual void Destroy();
protected:
    // XP2 declaration 0x2c8b7b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8b7c0
    unsigned int DecrementReference();
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8b530
    static void operator delete(void * p);
    // XP2 declaration 0x2c8b540
    static void * operator new(size_t bytes);
};

} // namespace GameCore::Exports
