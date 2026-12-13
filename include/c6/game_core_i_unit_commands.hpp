#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::IUnitCommands1
namespace GameCore::Interfaces {
class IUnitCommands1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c93ed0
    IUnitCommands1();
    // XP2 declaration 0x2c93ef0
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::Unit::Commands::Types::TypeHash, const Data::TypedVariantMap &, bool, Data::TypedVariantMap *) const = 0;  // virtual slot 2
    // No separate body
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::Unit::Commands::Types::TypeHash, const Data::TypedVariantMap &) const = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
