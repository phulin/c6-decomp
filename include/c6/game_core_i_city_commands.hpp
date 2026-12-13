#pragma once

#if 0 // XP2 scaffold
// GameCore::Interfaces::ICityCommands1
namespace GameCore::Interfaces {
class ICityCommands1 : public GameCore::Interfaces::ICvUnknown {
public:
    // XP2 declaration 0x2c7b550
    ICityCommands1();
    // XP2 declaration 0x2c7b570
    static Types::GUID GetInterfaceId();
    // No separate body
    virtual bool CanStart(const GameCore::Player::ComponentID &, GameCore::City::Commands::Types::TypeHash, const Data::TypedVariantMap &, bool, Data::TypedVariantMap *) = 0;  // virtual slot 2
    // No separate body
    virtual void Request(const GameCore::Player::ComponentID &, GameCore::City::Commands::Types::TypeHash, const Data::TypedVariantMap &) = 0;  // virtual slot 3
};
}
#endif // XP2 scaffold
