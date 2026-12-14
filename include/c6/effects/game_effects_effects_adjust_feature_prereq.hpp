#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustFeaturePrereq
namespace GameEffects::Effects {
class AdjustFeaturePrereq : public GameEffects::Effects::PlayerEffect {
public:
    // XP2 declaration 0x2431c30
    virtual ~AdjustFeaturePrereq();  // virtual slot 0
    // XP2 declaration 0x2489a40
    AdjustFeaturePrereq();
    // XP2 declaration 0x234c170
    static const char * GetTypeName();
    // XP2 declaration 0x234c180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    GameCore::CivicTypes m_eCivic;  // offset 0x8
    GameCore::FeatureTypes m_eFeature;  // offset 0xc
};
}
#endif // XP2 scaffold
