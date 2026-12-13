#pragma once

#if 0 // XP2 scaffold
// GameCore::GameCulture::Reflection::CivicNode1
namespace GameCore::GameCulture::Reflection {
struct CivicNode1 {
public:
    // XP2 declaration 0x2746870
    ~CivicNode1();
    // XP2 declaration 0x2746a00
    CivicNode1();
    // XP2 declaration 0x2746ca0
    CivicNode1(const GameCore::GameCulture::Reflection::CivicNode1 &);
    // XP2 declaration 0x2746f20
    CivicNode1(GameCore::GameCulture::Reflection::CivicNode1 &&);
    // XP2 declaration 0x2746fe0
    GameCore::GameCulture::Reflection::CivicNode1 & operator=(GameCore::GameCulture::Reflection::CivicNode1 &&);
    // XP2 declaration 0x2747060
    GameCore::GameCulture::Reflection::CivicNode1 & operator=(const GameCore::GameCulture::Reflection::CivicNode1 &);
    GameCore::CivicTypes m_eType;  // offset 0x0
    GameCore::FixedPoint m_xCost;  // offset 0x4
    eastl::vector<GameCore::CivicTypes, eastl::allocator> m_vPrereqs;  // offset 0x8
    // XP2 declaration 0x2746910
    bool operator==(const GameCore::GameCulture::Reflection::CivicNode1 & rhs) const;
    // No separate body
    bool operator!=(const GameCore::GameCulture::Reflection::CivicNode1 &) const;
};
}
#endif // XP2 scaffold
