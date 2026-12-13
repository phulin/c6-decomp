#pragma once

#if 0 // XP2 scaffold
// GameEffects::MetaDataProvider
namespace GameEffects {
class MetaDataProvider {
public:
    // XP2 declaration 0x232eab0
    MetaDataProvider(GameEffects::Instance & gameEffects);
    // No separate body
    ~MetaDataProvider();
    // No separate body
    MetaDataProvider(const GameEffects::MetaDataProvider &);
    // No separate body
    MetaDataProvider(GameEffects::MetaDataProvider &&);
    // No separate body
    GameEffects::MetaDataProvider & operator=(const GameEffects::MetaDataProvider &);
    // No separate body
    GameEffects::MetaDataProvider & operator=(GameEffects::MetaDataProvider &&);
    // XP2 declaration 0x232eac0
    bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, GameCore::FixedPoint & value);
    // XP2 declaration 0x232eb10
    bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, std::__1::string & value);
    // XP2 declaration 0x232eb60
    bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value);
    // XP2 declaration 0x232ebd0
    bool GetValue(GameEffects::ModifierReference & modifier, const std::__1::string & fieldName, const GameEffects::ModifierObjectReference & subject, std::__1::string & value);
private:
    GameEffects::Instance & m_GameEffects;  // offset 0x0
};
}
#endif // XP2 scaffold
