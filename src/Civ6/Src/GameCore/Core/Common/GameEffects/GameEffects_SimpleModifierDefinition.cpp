#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_SimpleModifierDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

#include <algorithm>

#include <iterator>

// Linux XP2 RVA 0x233b160
GameEffects::SimpleModifierDefinition::SimpleModifierDefinition(
    GameEffects::ModifierId&& id, GameEffects::ModifierTypeId typeId,
    const GameEffects::ModifierFlags& flags, GameEffects::ArgumentList&& arguments,
    GameEffects::RequirementSetId&& ownerRequirementSetId,
    GameEffects::RequirementSetId&& subjectRequirementSetId,
    std::uint16_t ownerStackingLimit, std::uint16_t subjectStackingLimit)
    : m_Id(id), m_TypeId(typeId), m_Flags(flags), m_Arguments(arguments),
      m_OwnerRequirementSetId(ownerRequirementSetId),
      m_SubjectRequirementSetId(subjectRequirementSetId),
      m_OwnerStackLimit(ownerStackingLimit), m_SubjectStackLimit(subjectStackingLimit) {}

// Linux XP2 RVA 0x233b240
GameEffects::SimpleModifierDefinition::SimpleModifierDefinition(
    GameEffects::IModifierDefinition& baseDefinition,
    GameEffects::ArgumentList extendedArguments)
    : m_Id(baseDefinition.GetId()), m_TypeId(baseDefinition.GetTypeId()), m_Flags(),
      m_Arguments(baseDefinition.GetArguments()),
      m_OwnerRequirementSetId(baseDefinition.GetOwnerRequirementSetId()),
      m_SubjectRequirementSetId(baseDefinition.GetSubjectRequirementSetId()),
      m_OwnerStackLimit(baseDefinition.GetOwnerStackLimit()),
      m_SubjectStackLimit(baseDefinition.GetSubjectStackLimit()) {
    m_Flags.NewOnly = baseDefinition.IsNewOnly();
    m_Flags.Permanent = baseDefinition.IsPermanent();
    m_Flags.RunOnce = baseDefinition.IsRunOnce();

    std::MSVC2012::unordered_set<
        GameEffects::ArgumentString, std::MSVC2012::hash<GameEffects::ArgumentString>,
        std::equal_to<GameEffects::ArgumentString>, std::allocator<GameEffects::ArgumentString>> names;
    for (const auto& argument : extendedArguments) names.insert(argument.Name);
    const auto newEnd = std::remove_if(
        m_Arguments.begin(), m_Arguments.end(),
        // Linux XP2 RVA 0x23f9d40
        [&names](const GameEffects::ArgumentDefinition& argument) {
            return names.find(argument.Name) != names.end();
        });
    m_Arguments.erase(newEnd, m_Arguments.end());
    m_Arguments.insert(m_Arguments.end(), std::make_move_iterator(extendedArguments.begin()),
                       std::make_move_iterator(extendedArguments.end()));
}

// Linux XP2 RVA 0x233b500
const GameEffects::ModifierId & GameEffects::SimpleModifierDefinition::GetId() const { return m_Id; }

// Linux XP2 RVA 0x233b510
GameEffects::ModifierTypeId GameEffects::SimpleModifierDefinition::GetTypeId() const {
    return m_TypeId;
}

// Linux XP2 RVA 0x233b520
bool GameEffects::SimpleModifierDefinition::IsPermanent() const { return m_Flags.Permanent; }

// Linux XP2 RVA 0x233b530
bool GameEffects::SimpleModifierDefinition::IsRunOnce() const { return m_Flags.RunOnce; }

// Linux XP2 RVA 0x233b540
bool GameEffects::SimpleModifierDefinition::IsNewOnly() const { return m_Flags.NewOnly; }

// Linux XP2 RVA 0x233b550
bool GameEffects::SimpleModifierDefinition::IsRepeatable() const {
    return m_Flags.Permanent && m_Flags.Repeatable;
}

// Linux XP2 RVA 0x233b560
std::uint16_t GameEffects::SimpleModifierDefinition::GetOwnerStackLimit() const {
    return m_OwnerStackLimit;
}

// Linux XP2 RVA 0x233b570
std::uint16_t GameEffects::SimpleModifierDefinition::GetSubjectStackLimit() const {
    return m_SubjectStackLimit;
}

// Linux XP2 RVA 0x233b580
const GameEffects::ArgumentList & GameEffects::SimpleModifierDefinition::GetArguments() const { return m_Arguments; }

// Linux XP2 RVA 0x233b590
GameEffects::ArgumentList & GameEffects::SimpleModifierDefinition::EditArguments() { return m_Arguments; }

// Linux XP2 RVA 0x233b5a0
const GameEffects::RequirementSetId & GameEffects::SimpleModifierDefinition::GetOwnerRequirementSetId() const { return m_OwnerRequirementSetId; }

// Linux XP2 RVA 0x233b5b0
const GameEffects::RequirementSetId & GameEffects::SimpleModifierDefinition::GetSubjectRequirementSetId() const { return m_SubjectRequirementSetId; }

namespace GameEffects {

ModifierFlags::ModifierFlags()
    : Permanent(false), RunOnce(false), NewOnly(false), Repeatable(false) {}

} // namespace GameEffects
