#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityOperations1
namespace GameCore::Interfaces {
class ICityOperations1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7c100
    ICityOperations1();
    // XP2 declaration 0x2c7c120
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::City::Operations::Types::TypeHash, const Data::TypedVariantMap &, bool, Data::TypedVariantMap *) = 0;  // virtual slot 2
    // No separate body
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::City::Operations::Types::TypeHash, const Data::TypedVariantMap &) = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
