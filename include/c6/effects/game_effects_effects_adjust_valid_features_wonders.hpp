#pragma once

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustValidFeaturesWonders
namespace GameEffects::Effects {
class AdjustValidFeaturesWonders : public GameEffects::Effects::CityEffect {
public:
    // XP2 declaration 0x2433860
    virtual ~AdjustValidFeaturesWonders();  // virtual slot 0
    // XP2 declaration 0x24cc640
    AdjustValidFeaturesWonders();
    // XP2 declaration 0x235c370
    static const char * GetTypeName();
    // XP2 declaration 0x235c380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235c390
    virtual bool Initialize(const GameEffects::EffectParameters & parameters);  // virtual slot 0
    // XP2 declaration 0x235c400
    virtual bool Apply(GameEffects::CityReference object);  // virtual slot 13
    // XP2 declaration 0x235c420
    virtual bool Remove(GameEffects::CityReference object);  // virtual slot 14
private:
    GameCore::FeatureTypes m_Feature;  // offset 0x8
};
}
#endif // XP2 scaffold
