#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IUnitOperations1
namespace GameCore::Interfaces {
class IUnitOperations1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c94360
    IUnitOperations1();
    // XP2 declaration 0x2c94380
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::Unit::Operations::Types::TypeHash, const Data::TypedVariantMap &, bool, Data::TypedVariantMap *) const = 0;  // virtual slot 2
    // No separate body
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::Unit::Operations::Types::TypeHash, const Data::TypedVariantMap &) const = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
