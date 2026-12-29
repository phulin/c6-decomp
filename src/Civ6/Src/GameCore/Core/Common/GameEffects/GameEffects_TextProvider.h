#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class Instance; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects {

class TextProvider {
    GameEffects::Instance & m_GameEffects;
public:
    // XP2 declaration 0x233b940
    TextProvider(GameEffects::Instance & gameEffects);
    ~TextProvider() = default;
    TextProvider(const GameEffects::TextProvider &);
    TextProvider(GameEffects::TextProvider &&);
    GameEffects::TextProvider & operator=(const GameEffects::TextProvider &);
    GameEffects::TextProvider & operator=(GameEffects::TextProvider &&);
    // XP2 declaration 0x233b950
    GameEffects::LocalizedString GetDescription(GameEffects::ModifierReference modifier) const;
    // XP2 declaration 0x233be20
    GameEffects::LocalizedString GetRequirementDescription(GameEffects::RequirementReference requirement) const;
    // XP2 declaration 0x233bc70
    GameEffects::LocalizedString GetSummary(GameEffects::ModifierId modifierId) const;
    // XP2 declaration 0x233c0d0
    GameEffects::LocalizedString GetRequirementSummary(GameEffects::RequirementId requirementId) const;
    // XP2 declaration 0x233c280
    GameEffects::LocalizedString GetEffectDescription(GameEffects::ModifierReference modifier) const;
    // XP2 declaration 0x233c360
    GameEffects::LocalizedString GetEffectDescriptionWithSource(GameEffects::ModifierReference modifier) const;
    // XP2 declaration 0x233bd70
    GameEffects::LocalizedString GetText(GameEffects::ModifierId modifierId, const std::string & key) const;
    // XP2 declaration 0x233bbb0
    GameEffects::LocalizedString GetText(GameEffects::ModifierReference modifier, const std::string & key, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x233c1d0
    GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementId requirementId, const std::string & key) const;
    // XP2 declaration 0x233c060
    GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementReference requirement, const std::string & key) const;
    // XP2 declaration 0x233c700
    GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierId modifierId, const std::string & context) const;
    // XP2 declaration 0x233c7b0
    GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierReference modifier, const std::string & context, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x233c8d0
    GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementId requirementId, const std::string & context) const;
    // XP2 declaration 0x233c980
    GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementReference requirement, const std::string & context) const;
    // XP2 declaration 0x233ba90
    std::string GetTextKeyByContext(GameEffects::ModifierId modifierId, const std::string & context) const;
    // XP2 declaration 0x233bf40
    std::string GetRequirementTextKeyByContext(GameEffects::RequirementId requirementId, const std::string & context) const;
private:
    // XP2 declaration 0x233c460
    void PushKnownArguments(const GameEffects::ModifierDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const;
    // XP2 declaration 0x233c5b0
    void PushKnownArguments(const GameEffects::RequirementDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const;
};

} // namespace GameEffects
