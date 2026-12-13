#pragma once

#if 0 // XP2 scaffold
// GameCore::City::IInitializationParameters
namespace GameCore::City {
struct IInitializationParameters {
public:
    GameCore::City::TemplateType m_eTemplate;  // offset 0x0
    GameCore::PlayerTypes m_eOriginalOwner;  // offset 0x4
    GameCore::CityTransferTypes m_eTransferType;  // offset 0x8
    // XP2 declaration 0x263e210
    IInitializationParameters();
};
}
#endif // XP2 scaffold
