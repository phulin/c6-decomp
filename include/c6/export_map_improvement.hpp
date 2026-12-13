#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::MapImprovement
namespace GameCore::Exports {
class MapImprovement : public GameCore::Interfaces::IMapImprovement1 {
public:
    // XP2 declaration 0x2c8b550
    MapImprovement(GameCore::Map::Improvement::Instance kImprovement);
    // XP2 declaration 0x2c8b580
    ~MapImprovement();
    // XP2 declaration 0x2c8b590
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8b600
    virtual GameCore::ImprovementTypes GetType() const;  // virtual slot 2
    // XP2 declaration 0x2c8b630
    virtual GameCore::PlayerTypes GetOwner() const;  // virtual slot 3
    // XP2 declaration 0x2c8b660
    virtual GameCore::Player::ComponentID GetID() const;  // virtual slot 4
    // XP2 declaration 0x2c8b6a0
    virtual bool HasDirection(GameCore::DirectionTypes eDirection) const;  // virtual slot 5
    // XP2 declaration 0x2c8b6e0
    virtual uint GetDirections() const;  // virtual slot 6
    // XP2 declaration 0x2c8b710
    virtual bool IsPillaged() const;  // virtual slot 7
    // XP2 declaration 0x2c8b740
    virtual const GameCore::Interfaces::IMapImprovement1::PropertyMap & GetProperties() const;  // virtual slot 8
private:
    GameCore::Map::Improvement::Instance m_kImprovement;  // offset 0x8
    // XP2 declaration 0x2c8b5f0
    virtual void Destroy();  // virtual slot 1
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c8b7b0
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8b7c0
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8b530
    static void operator delete(void * p);
    // XP2 declaration 0x2c8b540
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
