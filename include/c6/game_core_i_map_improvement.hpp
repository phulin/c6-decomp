#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IMapImprovement1
namespace GameCore::Interfaces {
class IMapImprovement1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c8b770
    IMapImprovement1();
private:
    using PropertyMap = Data::TypedVariantKeyedContainer;
public:
    // XP2 declaration 0x2c8b790
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual GameCore::ImprovementTypes GetType() const = 0;  // virtual slot 2
    // No separate body
    virtual GameCore::PlayerTypes GetOwner() const = 0;  // virtual slot 3
    // No separate body
    virtual GameCore::Player::ComponentID GetID() const = 0;  // virtual slot 4
    // No separate body
    virtual bool HasDirection(GameCore::DirectionTypes) const = 0;  // virtual slot 5
    // No separate body
    virtual uint GetDirections() const = 0;  // virtual slot 6
    // No separate body
    virtual bool IsPillaged() const = 0;  // virtual slot 7
    // No separate body
    virtual const GameCore::Interfaces::IMapImprovement1::PropertyMap & GetProperties() const = 0;  // virtual slot 8
};
}
#endif // XP2 scaffold
