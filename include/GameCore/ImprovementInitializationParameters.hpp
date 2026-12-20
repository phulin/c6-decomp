#pragma once

namespace GameCore {

enum class ImprovementTypes : int;
enum class PlayerTypes : int;
enum class DirectionTypes : int;

struct ImprovementInitializationParameters {
    ImprovementTypes m_eType;
    PlayerTypes m_eBuilder;
    DirectionTypes m_eDirection;
    bool m_bFromCityTransfer;

    // XP2 declaration 0x28bcf70
    ImprovementInitializationParameters();
    explicit ImprovementInitializationParameters(int type);
    ImprovementInitializationParameters(int type, int owner, int direction, bool flag);
};

} // namespace GameCore
