#pragma once

#include "Libraries.hpp"

namespace GameEffects { class TypeInfoArgument; }

#include "GameEffects/ArgumentList.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/ModifierObjectTypeId.hpp"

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

} // namespace GameEffects

namespace GameEffects {

template<class Interface>
TypeInfo& TypeInfo::ContextInterface() {
    return ContextInterface(Interface::GetInterfaceTypeId());
}

template<class Interface>
TypeInfo& TypeInfo::SubjectInterface() {
    return SubjectInterface(Interface::GetInterfaceTypeId());
}

} // namespace GameEffects
