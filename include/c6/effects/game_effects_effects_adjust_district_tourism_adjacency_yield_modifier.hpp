#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDistrictTourismAdjacencyYieldModifier
namespace GameEffects::Effects {
class AdjustDistrictTourismAdjacencyYieldModifier : public GameEffects::Effects::DistrictEffect {
public:
    // XP2 declaration 0x24319a0
    virtual ~AdjustDistrictTourismAdjacencyYieldModifier();  // virtual slot 0
    // XP2 declaration 0x2484410
    AdjustDistrictTourismAdjacencyYieldModifier();
    // XP2 declaration 0x234abd0
    static const char * GetTypeName();
    // XP2 declaration 0x234abe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    int m_Amount;  // offset 0x8
    GameCore::YieldTypes m_YieldType;  // offset 0xc
};
}
#endif // XP2 scaffold
