#pragma once

#include "Libraries.hpp"

namespace GameEffects { class Instance; }

#include "GameCore/FixedPoint.hpp"
#include "GameEffects/ModifierObjectReference.hpp"
#include "GameEffects/ModifierReference.hpp"

namespace GameEffects {

class MetaDataProvider {
    GameEffects::Instance & m_GameEffects;
public:
    // XP2 declaration 0x232eab0
    MetaDataProvider(GameEffects::Instance & gameEffects);
    ~MetaDataProvider() = default;
    MetaDataProvider(const GameEffects::MetaDataProvider &);
    MetaDataProvider(GameEffects::MetaDataProvider &&);
    GameEffects::MetaDataProvider & operator=(const GameEffects::MetaDataProvider &);
    GameEffects::MetaDataProvider & operator=(GameEffects::MetaDataProvider &&);
    // XP2 declaration 0x232eac0
    bool GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, GameCore::FixedPoint & value);
    // XP2 declaration 0x232eb10
    bool GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, std::string & value);
    // XP2 declaration 0x232eb60
    bool GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, const GameEffects::ModifierObjectReference & subject, GameCore::FixedPoint & value);
    // XP2 declaration 0x232ebd0
    bool GetValue(GameEffects::ModifierReference & modifier, const std::string & fieldName, const GameEffects::ModifierObjectReference & subject, std::string & value);
};

} // namespace GameEffects
