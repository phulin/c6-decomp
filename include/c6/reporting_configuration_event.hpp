#pragma once

#if 0 // XP2 scaffold
// GameCore::Reporting::ConfigurationEvent::Type
namespace GameCore::Reporting::ConfigurationEvent {
struct Type {
public:
    // No separate body
    Type(uint);
    // XP2 declaration 0x263d870
    Type(uint hType, uint hSubType);
    uint m_hType;  // offset 0x0
    uint m_hSubType;  // offset 0x4
};
}
#endif // XP2 scaffold
