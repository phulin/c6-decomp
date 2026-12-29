#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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

namespace GameEffects { class TypeInfoArgument; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

namespace GameEffects {

class TypeInfo {
    using ArgumentList = std::vector<GameEffects::TypeInfoArgument, GameEffects::Memory::Allocator<GameEffects::TypeInfoArgument> >;
    std::string m_CommonName;
    std::string m_Description;
    std::string m_Tags;
    std::string m_GameCapabilities;
    std::string m_ContextInterfaces;
    std::string m_SubjectInterfaces;
    GameEffects::TypeInfo::ArgumentList m_Arguments;
public:
    // XP2 declaration 0x23376f0
    GameEffects::TypeInfo & CommonName(const char * szName);
    // XP2 declaration 0x2327990
    const char * GetCommonName() const;
    // XP2 declaration 0x233d010
    bool HasCommonName() const;
    // XP2 declaration 0x2337700
    GameEffects::TypeInfo & Description(const char * szDescription);
    // XP2 declaration 0x23279b0
    const char * GetDescription() const;
    // XP2 declaration 0x233d030
    bool HasDescription() const;
    // XP2 declaration 0x233d050
    GameEffects::TypeInfo & Tag(const char * szTag);
    // XP2 declaration 0x23279d0
    const char * GetTags() const;
    // XP2 declaration 0x233d0a0
    bool HasTags() const;
    // XP2 declaration 0x233d0c0
    GameEffects::TypeInfo & GameCapability(const char * szCapability);
    // XP2 declaration 0x23279f0
    const char * GetGameCapabilities() const;
    // XP2 declaration 0x233d110
    bool HasGameCapabilities() const;
    // XP2 declaration 0x233d130
    GameEffects::TypeInfo & ContextInterface(const GameEffects::ModifierObjectTypeId & typeId);
    // XP2 declaration 0x233d1d0
    GameEffects::TypeInfo & ContextInterface(const char * szContextInterface);
    // XP2 declaration 0x2327a10
    const char * GetContextInterfaces() const;
    // XP2 declaration 0x233d220
    bool HasContextInterfaces() const;
    // XP2 declaration 0x233d2e0
    GameEffects::TypeInfo & SubjectInterface(const char * szSubjectInterface);
    // XP2 declaration 0x233d240
    GameEffects::TypeInfo & SubjectInterface(const GameEffects::ModifierObjectTypeId & typeId);
    // XP2 declaration 0x2327a30
    const char * GetSubjectInterfaces() const;
    // XP2 declaration 0x233d340
    bool HasSubjectInterfaces() const;
    // XP2 declaration 0x233d360
    GameEffects::TypeInfoArgument & Argument(const char * szName);
    // XP2 declaration 0x2327a50
    const GameEffects::TypeInfo::ArgumentList & GetArguments() const;
    // XP2 declaration 0x241f070
    // XP2 declaration 0x241f210
    // XP2 declaration 0x241f330
    // XP2 declaration 0x241f370
    // XP2 declaration 0x241f3f0
    // XP2 declaration 0x2426070
    template<class MethodT0>
    GameEffects::TypeInfo & ContextInterface();
    // XP2 declaration 0x241f0a0
    // XP2 declaration 0x241f1d0
    // XP2 declaration 0x241f240
    // XP2 declaration 0x241f2c0
    // XP2 declaration 0x2422990
    // XP2 declaration 0x2424f20
    // XP2 declaration 0x24268e0
    // XP2 declaration 0x2428950
    // XP2 declaration 0x2429da0
    // XP2 declaration 0x2429dd0
    template<class MethodT0>
    GameEffects::TypeInfo & SubjectInterface();
};

template<class Interface>
TypeInfo& TypeInfo::ContextInterface() {
    return ContextInterface(Interface::GetInterfaceTypeId());
}

template<class Interface>
TypeInfo& TypeInfo::SubjectInterface() {
    return SubjectInterface(Interface::GetInterfaceTypeId());
}

inline const char* TypeInfoArgument::GetName() const { return m_Name.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetCommonName() const { return m_CommonName.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetDescription() const { return m_Description.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetArgumentType() const { return m_ArgumentType.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetDefaultValue() const { return m_DefaultValue.c_str(); }
}
namespace GameEffects {
inline bool TypeInfoArgument::HasDefaultValue() const { return !m_DefaultValue.empty(); }
}
namespace GameEffects {
inline TypeInfoArgument& TypeInfoArgument::IsRequired() { m_Required = true; return *this; }
}
namespace GameEffects {
inline bool TypeInfoArgument::GetIsRequired() const { return m_Required; }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetMinValue() const { return m_MinValue.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetMaxValue() const { return m_MaxValue.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfoArgument::GetDatabaseKind() const { return m_DatabaseKind.c_str(); }
}

namespace GameEffects {
inline const char* TypeInfo::GetCommonName() const { return m_CommonName.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfo::GetDescription() const { return m_Description.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfo::GetTags() const { return m_Tags.c_str(); }
}
namespace GameEffects {
inline TypeInfo& TypeInfo::GameCapability(const char* value) {
    if (value) {
        if (!m_GameCapabilities.empty()) m_GameCapabilities.append(",");
        m_GameCapabilities.append(value);
    }
    return *this;
}
}
namespace GameEffects {
inline const char* TypeInfo::GetGameCapabilities() const { return m_GameCapabilities.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfo::GetContextInterfaces() const { return m_ContextInterfaces.c_str(); }
}
namespace GameEffects {
inline const char* TypeInfo::GetSubjectInterfaces() const { return m_SubjectInterfaces.c_str(); }
}
namespace GameEffects {
inline const TypeInfo::ArgumentList& TypeInfo::GetArguments() const { return m_Arguments; }
}
