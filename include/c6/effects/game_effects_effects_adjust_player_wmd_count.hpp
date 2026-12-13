#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerWMDCount
namespace GameEffects::Effects {
class AdjustPlayerWMDCount : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x24326a0
    virtual ~AdjustPlayerWMDCount();  // virtual slot 0
    // XP2 declaration 0x24a4490
    AdjustPlayerWMDCount();
    // XP2 declaration 0x23523d0
    static const char * GetTypeName();
    // XP2 declaration 0x23523e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23523f0
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x23524b0
    virtual bool Apply(GameEffects::PlayerReference object);  // virtual slot 13
    // XP2 declaration 0x2352500
    virtual bool Remove(GameEffects::PlayerReference object);  // virtual slot 14
    // XP2 declaration 0x2352510
    virtual bool SupportsRemove() const;  // virtual slot 7
private:
    GameCore::WMDTypes m_eType;  // offset 0x8
    int m_iAmount;  // offset 0xc
};
}
#endif // XP2 scaffold
