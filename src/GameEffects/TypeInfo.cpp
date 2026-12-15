#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <cstdio>
#include <cstring>

namespace GameEffects {
namespace {

// Linux XP2 RVA 0x233cdc0
void AssignOrClear(std::string& field, const char* text) {
    if (text) field.assign(text);
    else field.clear();
}

void Append(std::string& field, const char* text) {
    if (!text) return;
    if (!field.empty()) field += ',';
    field += text;
}

std::string GuidString(const ObjectTypeId& id) {
    const auto& b = id.bytes;
    char text[39];
    std::snprintf(text, sizeof text,
        "{%02X%02X%02X%02X-%02X%02X-%02X%02X-%02X%02X-%02X%02X%02X%02X%02X%02X}",
        b[3], b[2], b[1], b[0], b[5], b[4], b[7], b[6], b[8], b[9], b[10], b[11], b[12], b[13], b[14], b[15]);
    return text;
}
} // namespace

// Linux XP2 RVA 0x2456880
TypeInfoArgument::TypeInfoArgument(const TypeInfoArgument&) = default;

// Linux XP2 RVA 0x233ccc0
TypeInfoArgument::TypeInfoArgument(const char* name) { AssignOrClear(m_Name, name); }

// Linux XP2 RVA 0x2438e00
TypeInfoArgument::~TypeInfoArgument() = default;

// Linux XP2 RVA 0x2438e70
void TypeInfoArgument::operator delete(TypeInfoArgument* value, std::destroying_delete_t) noexcept {
    value->~TypeInfoArgument();
    ::operator delete(value);
}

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
TypeInfo::TypeInfo() = default;

// Linux XP2 RVA 0x241b5a0
TypeInfo::~TypeInfo() = default;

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
    Append(m_Tags, value);
    return *this;
}

// Linux XP2 RVA 0x23279d0
const char* TypeInfo::GetTags() const { return m_Tags.c_str(); }

// Linux XP2 RVA 0x233d0a0
bool TypeInfo::HasTags() const { return !m_Tags.empty(); }

// Linux XP2 RVA 0x233d0c0
TypeInfo& TypeInfo::GameCapability(const char* value) {
    Append(m_GameCapabilities, value);
    return *this;
}

// Linux XP2 RVA 0x23279f0
const char* TypeInfo::GetGameCapabilities() const { return m_GameCapabilities.c_str(); }

// Linux XP2 RVA 0x233d110
bool TypeInfo::HasGameCapabilities() const { return !m_GameCapabilities.empty(); }

// Linux XP2 RVA 0x233d130
TypeInfo& TypeInfo::ContextInterface(const ObjectTypeId& id) {
    return ContextInterface(GuidString(id).c_str());
}

// Linux XP2 RVA 0x233d1d0
TypeInfo& TypeInfo::ContextInterface(const char* value) {
    Append(m_ContextInterfaces, value);
    return *this;
}

// Linux XP2 RVA 0x2327a10
const char* TypeInfo::GetContextInterfaces() const { return m_ContextInterfaces.c_str(); }

// Linux XP2 RVA 0x233d220
bool TypeInfo::HasContextInterfaces() const { return !m_ContextInterfaces.empty(); }

// Linux XP2 RVA 0x233d2e0
TypeInfo& TypeInfo::SubjectInterface(const char* value) {
    Append(m_SubjectInterfaces, value);
    return *this;
}

// Linux XP2 RVA 0x233d240
TypeInfo& TypeInfo::SubjectInterface(const ObjectTypeId& id) {
    return SubjectInterface(GuidString(id).c_str());
}

// Linux XP2 RVA 0x2327a30
const char* TypeInfo::GetSubjectInterfaces() const { return m_SubjectInterfaces.c_str(); }

// Linux XP2 RVA 0x233d340
bool TypeInfo::HasSubjectInterfaces() const { return !m_SubjectInterfaces.empty(); }

// Linux XP2 RVA 0x233d360
TypeInfoArgument& TypeInfo::Argument(const char* value) {
    for (auto& argument : m_Arguments)
        if (std::strcmp(value, argument.GetName()) == 0) return argument;
    return m_Arguments.emplace_back(value);
}

// Linux XP2 RVA 0x2327a50
const std::vector<TypeInfoArgument>& TypeInfo::GetArguments() const { return m_Arguments; }

// Linux XP2 RVA 0x2426070
template<>
TypeInfo& TypeInfo::ContextInterface<IBeliefInterface>() { return ContextInterface(IBeliefInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x2422990
template<>
TypeInfo& TypeInfo::SubjectInterface<IUnitInterface>() { return SubjectInterface(IUnitInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x2424f20
template<>
TypeInfo& TypeInfo::SubjectInterface<ICityInterface>() { return SubjectInterface(ICityInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x24268e0
template<>
TypeInfo& TypeInfo::SubjectInterface<IPlotInterface>() { return SubjectInterface(IPlotInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x2428950
template<>
TypeInfo& TypeInfo::SubjectInterface<IGovernorInterface>() { return SubjectInterface(IGovernorInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x2429da0
template<>
TypeInfo& TypeInfo::SubjectInterface<IProposedCombatInterface>() { return SubjectInterface(IProposedCombatInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x2429dd0
template<>
TypeInfo& TypeInfo::SubjectInterface<IGameInterface>() { return SubjectInterface(IGameInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x241f070
template<>
TypeInfo& TypeInfo::ContextInterface<IGameInterface>() { return ContextInterface(IGameInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x241f210
template<>
TypeInfo& TypeInfo::ContextInterface<ITeamInterface>() { return ContextInterface(ITeamInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x241f330
template<>
TypeInfo& TypeInfo::ContextInterface<ICityInterface>() { return ContextInterface(ICityInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x241f370
template<>
TypeInfo& TypeInfo::ContextInterface<IPlayerInterface>() { return ContextInterface(IPlayerInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x241f3f0
template<>
TypeInfo& TypeInfo::ContextInterface<IUnitInterface>() { return ContextInterface(IUnitInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x241f0a0
template<>
TypeInfo& TypeInfo::SubjectInterface<IPlotYieldsInterface>() { return SubjectInterface(IPlotYieldsInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x241f1d0
template<>
TypeInfo& TypeInfo::SubjectInterface<ICombatResultsInterface>() { return SubjectInterface(ICombatResultsInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x241f240
template<>
TypeInfo& TypeInfo::SubjectInterface<IPlayerInterface>() { return SubjectInterface(IPlayerInterface::GetInterfaceTypeId()); }

// Linux XP2 RVA 0x241f2c0
template<>
TypeInfo& TypeInfo::SubjectInterface<ITeamInterface>() { return SubjectInterface(ITeamInterface::GetInterfaceTypeId()); }

} // namespace GameEffects
