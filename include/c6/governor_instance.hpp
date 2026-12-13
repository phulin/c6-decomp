#pragma once

#if 0 // XP2 scaffold
// GameCore::Governor::GrievenceScoreModifier
namespace GameCore::Governor {
struct GrievenceScoreModifier {
public:
    // No separate body
    AutoVariableString toString() const;
    int m_iScore;  // offset 0x0
    int m_iTurns;  // offset 0x4
};
}
#endif // XP2 scaffold
