#pragma once

#if 0 // XP2 scaffold
// GameCore::Tutorial::Instance
namespace GameCore::Tutorial {
class Instance {
public:
    // XP2 declaration 0x2c11e00
    Instance(GameCore::Context::Instance * m_pkParent);
    // XP2 declaration 0x2c11e10
    ~Instance();
    // XP2 declaration 0x2c11e20
    GameCore::Tutorial::TutorialResults OnUnitMoveTo(GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kLocation);
    // No separate body
    bool IsCombatWarned() const;
    // No separate body
    void SetCombatWarned(bool);
protected:
    bool m_bIsCombatWarned;  // offset 0x0
};
}
#endif // XP2 scaffold
