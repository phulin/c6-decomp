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

#if 0 // XP2 scaffold: outside stock declarations
// XP2 declaration 0x2d4b390
// DWARF Reporting_Notification.cpp:20; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type);
// XP2 declaration 0x2d4b3e0
// DWARF Reporting_Notification.cpp:26; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&);
// XP2 declaration 0x2d4b510
// DWARF Reporting_Notification.cpp:57; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&, Localization::String&, Localization::String&)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&, Localization::String&, Localization::String&);
// XP2 declaration 0x2d4b5c0
// DWARF Reporting_Notification.cpp:82; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&, Localization::String&)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&, Localization::String&);
// XP2 declaration 0x2d4b680
// DWARF Reporting_Notification.cpp:100; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&);
// XP2 declaration 0x2d4b710
// DWARF Reporting_Notification.cpp:115; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&);
// XP2 declaration 0x2d4bc60
// DWARF Reporting_Notification.cpp:206; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, GameCore::Reporting::Value const&)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, GameCore::Reporting::Value const&);
// XP2 declaration 0x2d4bd80
// DWARF Reporting_Notification.cpp:225; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&);
// XP2 declaration 0x2d4c040
// DWARF Reporting_Notification.cpp:266; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&, GameCore::Reporting::Value const&);
// XP2 declaration 0x2d4c1e0
// DWARF Reporting_Notification.cpp:288; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Data::TypedVariantVectorMap const&)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Data::TypedVariantVectorMap const&);
// XP2 declaration 0x2d4c260
// DWARF Reporting_Notification.cpp:302; GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&)
GameCore::Player::ComponentID GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&);
#endif // XP2 scaffold: outside stock declarations
