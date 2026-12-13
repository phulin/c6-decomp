#pragma once

#if 0 // XP2 scaffold
// GameCore::Player::ResolutionEffectRefund
namespace GameCore::Player {
struct ResolutionEffectRefund {
public:
    GameCore::ResolutionTypes eResolution;  // offset 0x0
    int iWhichEffect;  // offset 0x4
    int iRefundPercent;  // offset 0x8
    // XP2 declaration 0x2a67840
    AutoVariableString toString() const;
};
}
#endif // XP2 scaffold
