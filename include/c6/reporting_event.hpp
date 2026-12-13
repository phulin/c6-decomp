#pragma once

#if 0 // XP2 scaffold
// GameCore::Reporting::Event::Type
namespace GameCore::Reporting::Event {
struct Type {
public:
    // XP2 declaration 0x2021020
    Type(uint hType);
    // XP2 declaration 0x206dd00
    Type(uint hType, uint hSubType);
    uint m_hType;  // offset 0x0
    uint m_hSubType;  // offset 0x4
};
}
#endif // XP2 scaffold
