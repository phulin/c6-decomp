#pragma once

#include "xp2/types.hpp"

namespace xp2::GameEffects {

class TextProvider {
public:
    // XP2 declaration 0x233b950
    GameEffects::LocalizedString GetDescription(GameEffects::ModifierReference modifier) const;
    // XP2 declaration 0x233ba90
    // DWARF: std::__1::string GetTextKeyByContext(GameEffects::ModifierId modifierId, const std::__1::string & context) const;
    xp2::Type<"std::__1::string"> GetTextKeyByContext(GameEffects::ModifierId modifierId, const xp2::Type<"std::__1::string"> & context) const;
    // XP2 declaration 0x233bbb0
    // DWARF: GameEffects::LocalizedString GetText(GameEffects::ModifierReference modifier, const std::__1::string & key, GameEffects::ModifierObjectReference subject) const;
    GameEffects::LocalizedString GetText(GameEffects::ModifierReference modifier, const xp2::Type<"std::__1::string"> & key, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x233bc70
    GameEffects::LocalizedString GetSummary(GameEffects::ModifierId modifierId) const;
    // XP2 declaration 0x233bd70
    // DWARF: GameEffects::LocalizedString GetText(GameEffects::ModifierId modifierId, const std::__1::string & key) const;
    GameEffects::LocalizedString GetText(GameEffects::ModifierId modifierId, const xp2::Type<"std::__1::string"> & key) const;
    // XP2 declaration 0x233be20
    GameEffects::LocalizedString GetRequirementDescription(GameEffects::RequirementReference requirement) const;
    // XP2 declaration 0x233bf40
    // DWARF: std::__1::string GetRequirementTextKeyByContext(GameEffects::RequirementId requirementId, const std::__1::string & context) const;
    xp2::Type<"std::__1::string"> GetRequirementTextKeyByContext(GameEffects::RequirementId requirementId, const xp2::Type<"std::__1::string"> & context) const;
    // XP2 declaration 0x233c060
    // DWARF: GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementReference requirement, const std::__1::string & key) const;
    GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementReference requirement, const xp2::Type<"std::__1::string"> & key) const;
    // XP2 declaration 0x233c0d0
    GameEffects::LocalizedString GetRequirementSummary(GameEffects::RequirementId requirementId) const;
    // XP2 declaration 0x233c1d0
    // DWARF: GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementId requirementId, const std::__1::string & key) const;
    GameEffects::LocalizedString GetRequirementText(GameEffects::RequirementId requirementId, const xp2::Type<"std::__1::string"> & key) const;
    // XP2 declaration 0x233c280
    GameEffects::LocalizedString GetEffectDescription(GameEffects::ModifierReference modifier) const;
    // XP2 declaration 0x233c360
    GameEffects::LocalizedString GetEffectDescriptionWithSource(GameEffects::ModifierReference modifier) const;
private:
    // XP2 declaration 0x233c460
    void PushKnownArguments(const GameEffects::ModifierDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const;
    // XP2 declaration 0x233c5b0
    void PushKnownArguments(const GameEffects::RequirementDefinitionReference & definition, GameEffects::LocalizedString & str, const GameEffects::ModifierObjectReference & owner) const;
public:
    // XP2 declaration 0x233c700
    // DWARF: GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierId modifierId, const std::__1::string & context) const;
    GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierId modifierId, const xp2::Type<"std::__1::string"> & context) const;
    // XP2 declaration 0x233c7b0
    // DWARF: GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierReference modifier, const std::__1::string & context, GameEffects::ModifierObjectReference subject) const;
    GameEffects::LocalizedString GetTextByContext(GameEffects::ModifierReference modifier, const xp2::Type<"std::__1::string"> & context, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x233c8d0
    // DWARF: GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementId requirementId, const std::__1::string & context) const;
    GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementId requirementId, const xp2::Type<"std::__1::string"> & context) const;
    // XP2 declaration 0x233c980
    // DWARF: GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementReference requirement, const std::__1::string & context) const;
    GameEffects::LocalizedString GetRequirementTextByContext(GameEffects::RequirementReference requirement, const xp2::Type<"std::__1::string"> & context) const;
private:
    xp2::Type<"GameEffects::Instance &"> m_GameEffects;  // 0x0
};

} // namespace xp2::GameEffects
