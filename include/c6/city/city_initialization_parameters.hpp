#pragma once

#if 0 // XP2 scaffold
// GameCore::City::InitializationParameters
namespace GameCore::City {
struct InitializationParameters : public GameCore::City::IInitializationParameters {
public:
    // XP2 declaration 0x263da80
    ~InitializationParameters();
    GameCore::LocalizationString m_szName;  // offset 0x10
    bool m_bCapital;  // offset 0x18
    bool m_bOriginalCapital;  // offset 0x19
    int m_iTurnCityFounded;  // offset 0x1c
    // XP2 declaration 0x263d980
    InitializationParameters();
};
}
#endif // XP2 scaffold
