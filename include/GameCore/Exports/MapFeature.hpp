#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Interfaces/IMapFeature1.hpp"
#include "GameCore/Map/Feature/Instance.hpp"

namespace GameCore::Exports {

class MapFeature : public GameCore::Interfaces::IMapFeature1 {
public:
    // XP2 declaration 0x2c8ad40
    static void operator delete(void * p);
    // XP2 declaration 0x2c8ad50
    static void* operator new(size_t bytes);
    // XP2 declaration 0x2c8ad60
    MapFeature(GameCore::Map::Feature::Instance kFeature);
    // XP2 declaration 0x2c8ad90
    ~MapFeature();
    // XP2 declaration 0x2c8ada0
    virtual void * QueryInterface(::Types::GUID guidInterface);
private:
    // XP2 declaration 0x2c8ae00
    virtual void Destroy();
public:
    // XP2 declaration 0x2c8ae10
    virtual GameCore::FeatureTypes GetType() const;
    // XP2 declaration 0x2c8ae40
    virtual GameCore::DirectionTypes GetDirection() const;
    // XP2 declaration 0x2c8ae70
    virtual const GameCore::Interfaces::IFeatureLayout1 * GetFeatureLayout() const;
    // XP2 declaration 0x2c8aee0
    // DWARF: virtual const GameCore::Interfaces::IMapFeature1::PropertyMap & GetProperties() const;
    virtual const ::Data::TypedVariantKeyedContainer & GetProperties() const;
protected:
    // XP2 declaration 0x2c8af50
    unsigned int IncrementReference();
    // XP2 declaration 0x2c8af60
    unsigned int DecrementReference();
private:
    GameCore::Map::Feature::Instance m_kFeature;  // 0x8
    unsigned int m_uiRefCount;  // 0x10
};

} // namespace GameCore::Exports
