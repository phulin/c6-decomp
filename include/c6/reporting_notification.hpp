#pragma once

#if 0 // XP2 scaffold
// GameCore::Reporting::Notification::Type
namespace GameCore::Reporting::Notification {
struct Type {
public:
    // XP2 declaration 0x242b880
    Type(uint hType);
    // No separate body
    Type(uint, uint);
    uint m_hType;  // offset 0x0
    uint m_hSubType;  // offset 0x4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Free functions and template instantiations
    // XP2 declaration 0x2d4b390  stock notification
    // DWARF Reporting_Notification.cpp:20
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type);
    // XP2 declaration 0x2d4b3e0  stock notification
    // DWARF Reporting_Notification.cpp:26
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&);
    // XP2 declaration 0x2d4b510  stock notification
    // DWARF Reporting_Notification.cpp:57
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&, Localization::String&, Localization::String&);
    // XP2 declaration 0x2d4b5c0  stock notification
    // DWARF Reporting_Notification.cpp:82
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&, Localization::String&);
    // XP2 declaration 0x2d4b680  stock notification
    // DWARF Reporting_Notification.cpp:100
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&);
    // XP2 declaration 0x2d4b710  stock notification
    // DWARF Reporting_Notification.cpp:115
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&);
    // XP2 declaration 0x2d4bc60  stock notification
    // DWARF Reporting_Notification.cpp:206
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, GameCore::Reporting::Value const&);
    // XP2 declaration 0x2d4bd80  stock notification
    // DWARF Reporting_Notification.cpp:225
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&);
    // XP2 declaration 0x2d4c040  stock notification
    // DWARF Reporting_Notification.cpp:266
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&);
    // XP2 declaration 0x2d4c1e0  stock notification
    // DWARF Reporting_Notification.cpp:288
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Data::TypedVariantVectorMap const&);
    // XP2 declaration 0x2d4c260  stock notification
    // DWARF Reporting_Notification.cpp:302
    GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&);
#endif // XP2 scaffold
