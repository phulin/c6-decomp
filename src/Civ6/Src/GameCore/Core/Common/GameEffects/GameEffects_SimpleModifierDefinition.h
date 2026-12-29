#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects {

struct ModifierFlags {
    bool Permanent : 1;
    bool RunOnce : 1;
    bool NewOnly : 1;
    bool Repeatable : 1;
    // XP2 declaration 0x233b150
    ModifierFlags();
    ~ModifierFlags() = default;
};

} // namespace GameEffects

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"

namespace GameEffects {

class SimpleModifierDefinition final : public GameEffects::IModifierDefinition {
    GameEffects::ModifierId m_Id;
    GameEffects::ModifierTypeId m_TypeId;
    GameEffects::ModifierFlags m_Flags;
    GameEffects::ArgumentList m_Arguments;
    GameEffects::RequirementSetId m_OwnerRequirementSetId;
    GameEffects::RequirementSetId m_SubjectRequirementSetId;
    uint16_t m_OwnerStackLimit;
    uint16_t m_SubjectStackLimit;
public:
    // XP2 declaration 0x233b160
    SimpleModifierDefinition(GameEffects::ModifierId && id, GameEffects::ModifierTypeId typeId, const GameEffects::ModifierFlags & flags, GameEffects::ArgumentList && arguments, GameEffects::RequirementSetId && ownerRequirementSetId, GameEffects::RequirementSetId && subjectRequirementSetId, uint16_t ownerStackingLimit, uint16_t subjectStackingLimit);
    // XP2 declaration 0x233b240
    SimpleModifierDefinition(GameEffects::IModifierDefinition & baseDefinition, GameEffects::ArgumentList extendedArguments);
    SimpleModifierDefinition(const GameEffects::SimpleModifierDefinition &);
    SimpleModifierDefinition(GameEffects::SimpleModifierDefinition &&);
    GameEffects::SimpleModifierDefinition & operator=(const GameEffects::SimpleModifierDefinition &);
    GameEffects::SimpleModifierDefinition & operator=(GameEffects::SimpleModifierDefinition &&);
    // XP2 declaration 0x2430c20
    // XP2 declaration 0x2430c60
    virtual ~SimpleModifierDefinition() = default;
    // XP2 declaration 0x233b500
    virtual const GameEffects::ModifierId & GetId() const;
    // XP2 declaration 0x233b510
    virtual GameEffects::ModifierTypeId GetTypeId() const;
    // XP2 declaration 0x233b520
    virtual bool IsPermanent() const;
    // XP2 declaration 0x233b530
    virtual bool IsRunOnce() const;
    // XP2 declaration 0x233b540
    virtual bool IsNewOnly() const;
    // XP2 declaration 0x233b550
    virtual bool IsRepeatable() const;
    // XP2 declaration 0x233b560
    virtual uint16_t GetOwnerStackLimit() const;
    // XP2 declaration 0x233b570
    virtual uint16_t GetSubjectStackLimit() const;
    // XP2 declaration 0x233b580
    virtual const GameEffects::ArgumentList & GetArguments() const;
    // XP2 declaration 0x233b590
    virtual GameEffects::ArgumentList & EditArguments();
    // XP2 declaration 0x233b5a0
    virtual const GameEffects::RequirementSetId & GetOwnerRequirementSetId() const;
    // XP2 declaration 0x233b5b0
    virtual const GameEffects::RequirementSetId & GetSubjectRequirementSetId() const;
};

inline ModifierFlags::ModifierFlags()
    : Permanent(false), RunOnce(false), NewOnly(false), Repeatable(false) {}
}
