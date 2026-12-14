#pragma once

#include "c6/modifiers/events/interfaces_objects.hpp"

#include <new>
#include <string>
#include <vector>

namespace GameEffects {
using ObjectTypeId = c6::modifiers::ObjectTypeId;

class TypeInfoArgument {
    bool m_Required = false;
    std::string m_Name;
    std::string m_CommonName;
    std::string m_Description;
    std::string m_ArgumentType;
    std::string m_DefaultValue;
    std::string m_MinValue;
    std::string m_MaxValue;
    std::string m_DatabaseKind;

public:
    TypeInfoArgument(const TypeInfoArgument&);
    TypeInfoArgument(const char* name);
    virtual ~TypeInfoArgument();
    static void operator delete(TypeInfoArgument* value, std::destroying_delete_t) noexcept;
    TypeInfoArgument& Name(const char* value);
    const char* GetName() const;
    bool HasName() const;
    TypeInfoArgument& CommonName(const char* value);
    const char* GetCommonName() const;
    bool HasCommonName() const;
    TypeInfoArgument& Description(const char* value);
    const char* GetDescription() const;
    bool HasDescription() const;
    TypeInfoArgument& ArgumentType(const char* value);
    const char* GetArgumentType() const;
    bool HasArgumentType() const;
    TypeInfoArgument& DefaultValue(const char* value);
    const char* GetDefaultValue() const;
    bool HasDefaultValue() const;
    TypeInfoArgument& IsRequired();
    bool GetIsRequired() const;
    TypeInfoArgument& MinValue(const char* value);
    const char* GetMinValue() const;
    bool HasMinValue() const;
    TypeInfoArgument& MaxValue(const char* value);
    const char* GetMaxValue() const;
    bool HasMaxValue() const;
    TypeInfoArgument& DatabaseKind(const char* value);
    const char* GetDatabaseKind() const;
    bool HasDatabaseKind() const;
};

class TypeInfo {
    std::string m_CommonName;
    std::string m_Description;
    std::string m_Tags;
    std::string m_GameCapabilities;
    std::string m_ContextInterfaces;
    std::string m_SubjectInterfaces;
    std::vector<TypeInfoArgument> m_Arguments;

public:
    TypeInfo();
    ~TypeInfo();
    TypeInfo& CommonName(const char* value);
    const char* GetCommonName() const;
    bool HasCommonName() const;
    TypeInfo& Description(const char* value);
    const char* GetDescription() const;
    bool HasDescription() const;
    TypeInfo& Tag(const char* value);
    const char* GetTags() const;
    bool HasTags() const;
    TypeInfo& GameCapability(const char* value);
    const char* GetGameCapabilities() const;
    bool HasGameCapabilities() const;
    TypeInfo& ContextInterface(const ObjectTypeId& id);
    TypeInfo& ContextInterface(const char* value);
    const char* GetContextInterfaces() const;
    bool HasContextInterfaces() const;
    TypeInfo& SubjectInterface(const char* value);
    TypeInfo& SubjectInterface(const ObjectTypeId& id);
    const char* GetSubjectInterfaces() const;
    bool HasSubjectInterfaces() const;
    TypeInfoArgument& Argument(const char* value);
    const std::vector<TypeInfoArgument>& GetArguments() const;
    template<class Interface> TypeInfo& ContextInterface();
    template<class Interface> TypeInfo& SubjectInterface();
};

template<> TypeInfo& TypeInfo::ContextInterface<c6::modifiers::events::IBeliefInterface>();
template<> TypeInfo& TypeInfo::SubjectInterface<c6::modifiers::events::IUnitInterface>();
template<> TypeInfo& TypeInfo::SubjectInterface<c6::modifiers::events::ICityInterface>();
template<> TypeInfo& TypeInfo::SubjectInterface<c6::modifiers::events::IPlotInterface>();
template<> TypeInfo& TypeInfo::SubjectInterface<c6::modifiers::events::IGovernorInterface>();
template<> TypeInfo& TypeInfo::SubjectInterface<c6::modifiers::events::IProposedCombatInterface>();
template<> TypeInfo& TypeInfo::SubjectInterface<c6::modifiers::events::IGameInterface>();
template<> TypeInfo& TypeInfo::ContextInterface<c6::modifiers::events::IGameInterface>();
template<> TypeInfo& TypeInfo::ContextInterface<c6::modifiers::events::ITeamInterface>();
template<> TypeInfo& TypeInfo::ContextInterface<c6::modifiers::events::ICityInterface>();
template<> TypeInfo& TypeInfo::ContextInterface<c6::modifiers::events::IPlayerInterface>();
template<> TypeInfo& TypeInfo::ContextInterface<c6::modifiers::events::IUnitInterface>();
template<> TypeInfo& TypeInfo::SubjectInterface<c6::modifiers::events::IPlotYieldsInterface>();
template<> TypeInfo& TypeInfo::SubjectInterface<c6::modifiers::events::ICombatResultsInterface>();
template<> TypeInfo& TypeInfo::SubjectInterface<c6::modifiers::events::IPlayerInterface>();
template<> TypeInfo& TypeInfo::SubjectInterface<c6::modifiers::events::ITeamInterface>();

} // namespace GameEffects
