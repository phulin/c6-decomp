#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitDistrictPercent
namespace GameEffects::Effects {
class AdjustPlayerUnitDistrictPercent : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x24325b0
    virtual ~AdjustPlayerUnitDistrictPercent();  // virtual slot 0
    // XP2 declaration 0x24a2220
    AdjustPlayerUnitDistrictPercent();
    // XP2 declaration 0x2351db0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    int m_iAmount;  // offset 0x8
};
}
#endif // XP2 scaffold
