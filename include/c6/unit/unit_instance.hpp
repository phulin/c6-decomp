#pragma once

#if 0 // XP2 scaffold
// GameCore::Unit::InitializationParameters
namespace GameCore::Unit {
struct InitializationParameters {
public:
    GameCore::Unit::TemplateType m_eTemplate;  // offset 0x0
    uint m_eUnitTypeHash;  // offset 0x4
    GameCore::IDType m_uiID;  // offset 0x8
    uint m_uiFormationID;  // offset 0xc
    GameCore::Player::CityID m_CityID;  // offset 0x10
    bool m_bDoNotName;  // offset 0x18
    bool m_StartsLevied;  // offset 0x19
    // XP2 declaration 0x21c0fb0
    InitializationParameters();
};
}
#endif // XP2 scaffold
