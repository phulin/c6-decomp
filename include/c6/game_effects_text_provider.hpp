#pragma once

#if 0 // XP2 scaffold
// GameEffects::TextProvider
namespace GameEffects {
class TextProvider {
public:
    // XP2 declaration 0x233b940
    TextProvider(GameEffects::Instance & gameEffects);
    // No separate body
    ~TextProvider();
    // No separate body
    TextProvider(const GameEffects::TextProvider &);
    // No separate body
    TextProvider(GameEffects::TextProvider &&);
    // No separate body
    GameEffects::TextProvider & operator=(const GameEffects::TextProvider &);
    // No separate body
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
    GameEffects::LocalizedString GetText(GameEffects::ModifierId modifierId, const std::__1::string & key) const;
    // XP2 declaration 0x233bbb0
    GameEffects::LocalizedString GetText(GameEffects::ModifierReference modifier, const std::__1::string & key, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x233c1d0
    GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementId requirementId, const std::__1::string & key) const;
    // XP2 declaration 0x233c060
    GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementReference requirement, const std::__1::string & key) const;
    // XP2 declaration 0x233c700
    GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierId modifierId, const std::__1::string & context) const;
    // XP2 declaration 0x233c7b0
    GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierReference modifier, const std::__1::string & context, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x233c8d0
    GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementId requirementId, const std::__1::string & context) const;
    // XP2 declaration 0x233c980
    GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementReference requirement, const std::__1::string & context) const;
    // XP2 declaration 0x233ba90
    std::__1::string GetTextKeyByContext(GameEffects::ModifierId modifierId, const std::__1::string & context) const;
    // XP2 declaration 0x233bf40
    std::__1::string GetRequirementTextKeyByContext(GameEffects::RequirementId requirementId, const std::__1::string & context) const;
private:
    // XP2 declaration 0x233c460
    void PushKnownArguments(const GameEffects::ModifierDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const;
    // XP2 declaration 0x233c5b0
    void PushKnownArguments(const GameEffects::RequirementDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const;
    GameEffects::Instance & m_GameEffects;  // offset 0x0
};
}
#endif // XP2 scaffold
