#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IMapFeature1
namespace GameCore::Interfaces {
class IMapFeature1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8af10
    IMapFeature1();
private:
    using PropertyMap = Data::TypedVariantKeyedContainer;
public:
    // XP2 declaration 0x2c8af30
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::FeatureTypes GetType() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::DirectionTypes GetDirection() const = 0;  // virtual slot 3
    // No separate body
    virtual const GameCore::Interfaces::IFeatureLayout1 * GetFeatureLayout() const = 0;  // virtual slot 4
    // No separate body
    virtual const GameCore::Interfaces::IMapFeature1::PropertyMap & GetProperties() const = 0;  // virtual slot 5
};
}
#endif // XP2 scaffold
