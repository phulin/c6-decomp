#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "Types/guid_t.hpp"

#include "GameEffects/IBeliefInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/ICombatResultsInterface.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IGovernorInterface.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/IProposedCombatInterface.hpp"
#include "GameEffects/ITeamInterface.hpp"
#include "GameEffects/IUnitInterface.hpp"

#include "Platform/String.hpp"
#include <cstring>

// Linux XP2 RVA 0x233cdc0
static void AssignOrClear(std::string& field, const char* text) {
    if (text) field.assign(text);
    else field.clear();
}

namespace GameEffects {

// Linux XP2 RVA 0x2456880
// TypeInfoArgument uses its implicit copy constructor.

// Linux XP2 RVA 0x233ccc0
TypeInfoArgument::TypeInfoArgument(const char* name) : m_Required(false) {
    AssignOrClear(m_Name, name);
}

// Clang emits both the complete and deleting virtual destructors.
// Linux XP2 RVA 0x2438e00
// Linux XP2 RVA 0x2438e70
TypeInfoArgument::~TypeInfoArgument() = default;

// Linux XP2 RVA 0x233ce20
TypeInfoArgument& TypeInfoArgument::Name(const char* value) {
    AssignOrClear(m_Name, value);
    return *this;
}

// Linux XP2 RVA 0x2327b90
const char* TypeInfoArgument::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x233ce40
bool TypeInfoArgument::HasName() const { return !m_Name.empty(); }

// Linux XP2 RVA 0x233ce60
TypeInfoArgument& TypeInfoArgument::CommonName(const char* value) {
    AssignOrClear(m_CommonName, value);
    return *this;
}

// Linux XP2 RVA 0x2327bb0
const char* TypeInfoArgument::GetCommonName() const { return m_CommonName.c_str(); }

// Linux XP2 RVA 0x233ce80
bool TypeInfoArgument::HasCommonName() const { return !m_CommonName.empty(); }

// Linux XP2 RVA 0x233cea0
TypeInfoArgument& TypeInfoArgument::Description(const char* value) {
    AssignOrClear(m_Description, value);
    return *this;
}

// Linux XP2 RVA 0x2327cb0
const char* TypeInfoArgument::GetDescription() const { return m_Description.c_str(); }

// Linux XP2 RVA 0x233cec0
bool TypeInfoArgument::HasDescription() const { return !m_Description.empty(); }

// Linux XP2 RVA 0x233cee0
TypeInfoArgument& TypeInfoArgument::ArgumentType(const char* value) {
    AssignOrClear(m_ArgumentType, value);
    return *this;
}

// Linux XP2 RVA 0x2327bd0
const char* TypeInfoArgument::GetArgumentType() const { return m_ArgumentType.c_str(); }

// Linux XP2 RVA 0x233cf00
bool TypeInfoArgument::HasArgumentType() const { return !m_ArgumentType.empty(); }

// Linux XP2 RVA 0x233cf20
TypeInfoArgument& TypeInfoArgument::DefaultValue(const char* value) {
    AssignOrClear(m_DefaultValue, value);
    return *this;
}

// Linux XP2 RVA 0x2327bf0
const char* TypeInfoArgument::GetDefaultValue() const { return m_DefaultValue.c_str(); }

// Linux XP2 RVA 0x2328250
bool TypeInfoArgument::HasDefaultValue() const { return !m_DefaultValue.empty(); }

// Linux XP2 RVA 0x233cf40
TypeInfoArgument& TypeInfoArgument::IsRequired() { m_Required = true; return *this; }

// Linux XP2 RVA 0x2327c10
bool TypeInfoArgument::GetIsRequired() const { return m_Required; }

// Linux XP2 RVA 0x233cf50
TypeInfoArgument& TypeInfoArgument::MinValue(const char* value) {
    AssignOrClear(m_MinValue, value);
    return *this;
}

// Linux XP2 RVA 0x2327c20
const char* TypeInfoArgument::GetMinValue() const { return m_MinValue.c_str(); }

// Linux XP2 RVA 0x233cf70
bool TypeInfoArgument::HasMinValue() const { return !m_MinValue.empty(); }

// Linux XP2 RVA 0x233cf90
TypeInfoArgument& TypeInfoArgument::MaxValue(const char* value) {
    AssignOrClear(m_MaxValue, value);
    return *this;
}

// Linux XP2 RVA 0x2327c50
const char* TypeInfoArgument::GetMaxValue() const { return m_MaxValue.c_str(); }

// Linux XP2 RVA 0x233cfb0
bool TypeInfoArgument::HasMaxValue() const { return !m_MaxValue.empty(); }

// Linux XP2 RVA 0x233cfd0
TypeInfoArgument& TypeInfoArgument::DatabaseKind(const char* value) {
    AssignOrClear(m_DatabaseKind, value);
    return *this;
}

// Linux XP2 RVA 0x2327c80
const char* TypeInfoArgument::GetDatabaseKind() const { return m_DatabaseKind.c_str(); }

// Linux XP2 RVA 0x233cff0
bool TypeInfoArgument::HasDatabaseKind() const { return !m_DatabaseKind.empty(); }

// Linux XP2 RVA 0x241b550
// TypeInfo uses its implicit default constructor.

// Linux XP2 RVA 0x241b5a0
// TypeInfo uses its implicit destructor.

// Linux XP2 RVA 0x23376f0
TypeInfo& TypeInfo::CommonName(const char* value) {
    AssignOrClear(m_CommonName, value);
    return *this;
}

// Linux XP2 RVA 0x2327990
const char* TypeInfo::GetCommonName() const { return m_CommonName.c_str(); }

// Linux XP2 RVA 0x233d010
bool TypeInfo::HasCommonName() const { return !m_CommonName.empty(); }

// Linux XP2 RVA 0x2337700
TypeInfo& TypeInfo::Description(const char* value) {
    AssignOrClear(m_Description, value);
    return *this;
}

// Linux XP2 RVA 0x23279b0
const char* TypeInfo::GetDescription() const { return m_Description.c_str(); }

// Linux XP2 RVA 0x233d030
bool TypeInfo::HasDescription() const { return !m_Description.empty(); }

// Linux XP2 RVA 0x233d050
TypeInfo& TypeInfo::Tag(const char* value) {
    if (value) {
        if (!m_Tags.empty()) m_Tags.append(",");
        m_Tags.append(value);
    }
    return *this;
}

// Linux XP2 RVA 0x23279d0
const char* TypeInfo::GetTags() const { return m_Tags.c_str(); }

// Linux XP2 RVA 0x233d0a0
bool TypeInfo::HasTags() const { return !m_Tags.empty(); }

// Linux XP2 RVA 0x233d0c0
TypeInfo& TypeInfo::GameCapability(const char* value) {
    if (value) {
        if (!m_GameCapabilities.empty()) m_GameCapabilities.append(",");
        m_GameCapabilities.append(value);
    }
    return *this;
}

// Linux XP2 RVA 0x23279f0
const char* TypeInfo::GetGameCapabilities() const { return m_GameCapabilities.c_str(); }

// Linux XP2 RVA 0x233d110
bool TypeInfo::HasGameCapabilities() const { return !m_GameCapabilities.empty(); }

// Linux XP2 RVA 0x233d130
TypeInfo& TypeInfo::ContextInterface(const ModifierObjectTypeId& id) {
    const auto& b = id.data4;
    char text[64] = {};
    Platform::sprintf(text,
        "{%08lX-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX}",
        static_cast<unsigned long long>(id.data1), id.data2, id.data3, b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7]);
    return ContextInterface(text);
}

// Linux XP2 RVA 0x233d1d0
TypeInfo& TypeInfo::ContextInterface(const char* value) {
    if (value) {
        if (!m_ContextInterfaces.empty()) m_ContextInterfaces.append(",");
        m_ContextInterfaces.append(value);
    }
    return *this;
}

// Linux XP2 RVA 0x2327a10
const char* TypeInfo::GetContextInterfaces() const { return m_ContextInterfaces.c_str(); }

// Linux XP2 RVA 0x233d220
bool TypeInfo::HasContextInterfaces() const { return !m_ContextInterfaces.empty(); }

// Linux XP2 RVA 0x233d2e0
TypeInfo& TypeInfo::SubjectInterface(const char* value) {
    if (value) {
        if (!m_SubjectInterfaces.empty()) m_SubjectInterfaces.append(",");
        m_SubjectInterfaces.append(value);
    }
    return *this;
}

// Linux XP2 RVA 0x233d240
TypeInfo& TypeInfo::SubjectInterface(const ModifierObjectTypeId& id) {
    const auto& b = id.data4;
    char text[64] = {};
    Platform::sprintf(text,
        "{%08lX-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX}",
        static_cast<unsigned long long>(id.data1), id.data2, id.data3, b[0], b[1], b[2], b[3], b[4], b[5], b[6], b[7]);
    return SubjectInterface(text);
}

// Linux XP2 RVA 0x2327a30
const char* TypeInfo::GetSubjectInterfaces() const { return m_SubjectInterfaces.c_str(); }

// Linux XP2 RVA 0x233d340
bool TypeInfo::HasSubjectInterfaces() const { return !m_SubjectInterfaces.empty(); }

// Linux XP2 RVA 0x233d360
TypeInfoArgument& TypeInfo::Argument(const char* value) {
    for (auto& argument : m_Arguments)
        if (std::strcmp(value, argument.GetName()) == 0) return argument;
    m_Arguments.emplace_back(value);
    return m_Arguments.back();
}

// Linux XP2 RVA 0x2327a50
const TypeInfo::ArgumentList& TypeInfo::GetArguments() const { return m_Arguments; }

template<class Interface>
TypeInfo& TypeInfo::ContextInterface() {
    return ContextInterface(Interface::GetInterfaceTypeId());
}

template<class Interface>
TypeInfo& TypeInfo::SubjectInterface() {
    return SubjectInterface(Interface::GetInterfaceTypeId());
}

// Linux XP2 RVA 0x2426070
template TypeInfo& TypeInfo::ContextInterface<IBeliefInterface>();

// Linux XP2 RVA 0x2422990
template TypeInfo& TypeInfo::SubjectInterface<IUnitInterface>();

// Linux XP2 RVA 0x2424f20
template TypeInfo& TypeInfo::SubjectInterface<ICityInterface>();

// Linux XP2 RVA 0x24268e0
template TypeInfo& TypeInfo::SubjectInterface<IPlotInterface>();

// Linux XP2 RVA 0x2428950
template TypeInfo& TypeInfo::SubjectInterface<IGovernorInterface>();

// Linux XP2 RVA 0x2429da0
template TypeInfo& TypeInfo::SubjectInterface<IProposedCombatInterface>();

// Linux XP2 RVA 0x2429dd0
template TypeInfo& TypeInfo::SubjectInterface<IGameInterface>();

// Linux XP2 RVA 0x241f070
template TypeInfo& TypeInfo::ContextInterface<IGameInterface>();

// Linux XP2 RVA 0x241f210
template TypeInfo& TypeInfo::ContextInterface<ITeamInterface>();

// Linux XP2 RVA 0x241f330
template TypeInfo& TypeInfo::ContextInterface<ICityInterface>();

// Linux XP2 RVA 0x241f370
template TypeInfo& TypeInfo::ContextInterface<IPlayerInterface>();

// Linux XP2 RVA 0x241f3f0
template TypeInfo& TypeInfo::ContextInterface<IUnitInterface>();

// Linux XP2 RVA 0x241f0a0
template TypeInfo& TypeInfo::SubjectInterface<IPlotYieldsInterface>();

// Linux XP2 RVA 0x241f1d0
template TypeInfo& TypeInfo::SubjectInterface<ICombatResultsInterface>();

// Linux XP2 RVA 0x241f240
template TypeInfo& TypeInfo::SubjectInterface<IPlayerInterface>();

// Linux XP2 RVA 0x241f2c0
template TypeInfo& TypeInfo::SubjectInterface<ITeamInterface>();

} // namespace GameEffects
