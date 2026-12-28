#pragma once

#include "Libraries.hpp"

namespace GameEffects {

// Shared argument type names (the Windows code reads the first character through a constant pointer)
namespace ArgumentTypes {
static const char* const DATABASE = "database";
static const char* const TEXT = "text";
}

class TypeInfoArgument {
    bool m_Required;
    std::string m_Name;
    std::string m_CommonName;
    std::string m_Description;
    std::string m_ArgumentType;
    std::string m_DefaultValue;
    std::string m_MinValue;
    std::string m_MaxValue;
    std::string m_DatabaseKind;
public:
    // XP2 declaration 0x233ccc0
    TypeInfoArgument(const char * szName);
    // XP2 declaration 0x2438e00
    // XP2 declaration 0x2438e70
    virtual ~TypeInfoArgument() = default;
    // XP2 declaration 0x233ce20
    GameEffects::TypeInfoArgument & Name(const char * szName);
    // XP2 declaration 0x2327b90
    const char * GetName() const;
    // XP2 declaration 0x233ce40
    bool HasName() const;
    // XP2 declaration 0x233ce60
    GameEffects::TypeInfoArgument & CommonName(const char * szCommonName);
    // XP2 declaration 0x2327bb0
    const char * GetCommonName() const;
    // XP2 declaration 0x233ce80
    bool HasCommonName() const;
    // XP2 declaration 0x233cea0
    GameEffects::TypeInfoArgument & Description(const char * szDescription);
    // XP2 declaration 0x2327cb0
    const char * GetDescription() const;
    // XP2 declaration 0x233cec0
    bool HasDescription() const;
    // XP2 declaration 0x233cee0
    GameEffects::TypeInfoArgument & ArgumentType(const char * szArgumentType);
    // XP2 declaration 0x2327bd0
    const char * GetArgumentType() const;
    // XP2 declaration 0x233cf00
    bool HasArgumentType() const;
    // XP2 declaration 0x233cf20
    GameEffects::TypeInfoArgument & DefaultValue(const char * szDefaultValue);
    // XP2 declaration 0x2327bf0
    const char * GetDefaultValue() const;
    // XP2 declaration 0x2328250
    bool HasDefaultValue() const;
    // XP2 declaration 0x233cf40
    GameEffects::TypeInfoArgument & IsRequired();
    // XP2 declaration 0x2327c10
    bool GetIsRequired() const;
    // XP2 declaration 0x233cf50
    GameEffects::TypeInfoArgument & MinValue(const char * szMinValue);
    // XP2 declaration 0x2327c20
    const char * GetMinValue() const;
    // XP2 declaration 0x233cf70
    bool HasMinValue() const;
    // XP2 declaration 0x233cf90
    GameEffects::TypeInfoArgument & MaxValue(const char * szMaxValue);
    // XP2 declaration 0x2327c50
    const char * GetMaxValue() const;
    // XP2 declaration 0x233cfb0
    bool HasMaxValue() const;
    // XP2 declaration 0x233cfd0
    GameEffects::TypeInfoArgument & DatabaseKind(const char * szDatabaseKind);
    // XP2 declaration 0x2327c80
    const char * GetDatabaseKind() const;
    // XP2 declaration 0x233cff0
    bool HasDatabaseKind() const;
};

} // namespace GameEffects
