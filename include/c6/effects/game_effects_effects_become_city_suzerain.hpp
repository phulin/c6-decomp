#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::BecomeCitySuzerain
namespace GameEffects::Effects {
class BecomeCitySuzerain : public GameEffects::Effects::UnitEffect {
public:
    // XP2 declaration 0x2433b40
    virtual ~BecomeCitySuzerain();  // virtual slot 0
    // XP2 declaration 0x24d14d0
    BecomeCitySuzerain();
    // XP2 declaration 0x235e720
    static const char * GetTypeName();
    // XP2 declaration 0x235e730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    bool m_bRemoveOthers;  // offset 0x8
};
}
#endif // XP2 scaffold
