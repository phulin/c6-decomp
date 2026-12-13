#pragma once

#if 0 // XP2 scaffold
// GameCore::Exports::MapFeature
namespace GameCore::Exports {
class MapFeature : public GameCore::Interfaces::IMapFeature1 {
public:
    // XP2 declaration 0x2c8ad60
    MapFeature(GameCore::Map::Feature::Instance kFeature);
    // XP2 declaration 0x2c8ad90
    ~MapFeature();
    // XP2 declaration 0x2c8ada0
    virtual void * QueryInterface(Types::GUID guidInterface);  // virtual slot 0
    // XP2 declaration 0x2c8ae10
    virtual GameCore::FeatureTypes GetType() const;  // virtual slot 2
    // XP2 declaration 0x2c8ae40
    virtual GameCore::DirectionTypes GetDirection() const;  // virtual slot 3
    // XP2 declaration 0x2c8ae70
    virtual const GameCore::Interfaces::IFeatureLayout1 * GetFeatureLayout() const;  // virtual slot 4
    // XP2 declaration 0x2c8aee0
    virtual const GameCore::Interfaces::IMapFeature1::PropertyMap & GetProperties() const;  // virtual slot 5
private:
    GameCore::Map::Feature::Instance m_kFeature;  // offset 0x8
    // XP2 declaration 0x2c8ae00
    virtual void Destroy();  // virtual slot 1
    uint m_uiRefCount;  // offset 0x10
protected:
    // XP2 declaration 0x2c8af50
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8af60
    unsigned int DecrementReference();
    // No separate body
    unsigned int GetReferenceCount() const;
public:
    // XP2 declaration 0x2c8ad40
    static void operator delete(void * p);
    // XP2 declaration 0x2c8ad50
    static void * operator new(size_t bytes);
};
}
#endif // XP2 scaffold
