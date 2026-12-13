#pragma once

#if 0 // XP2 scaffold
// GameCore::AiDiplomatic::Reflection::Variants1
namespace GameCore::AiDiplomatic::Reflection {
struct Variants1 {
public:
    Types::StaticArray<int, 64> m_iDiplomaticStateIndex;  // offset 0x0
    Types::StaticArray<int, 64> m_iDiplomaticScore;  // offset 0x100
    Types::StaticArray<GameCore::AI::DiplomaticThreat, 64> m_iKnownThreat;  // offset 0x200
    Types::StaticArray<GameCore::AI::DiplomaticTrust, 64> m_iKnownTrust;  // offset 0x300
};
}
#endif // XP2 scaffold
