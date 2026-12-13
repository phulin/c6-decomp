#pragma once

#if 0 // XP2 scaffold
// GameEffects::TypeInfo
namespace GameEffects {
class TypeInfo {
public:
    // XP2 declaration 0x241b550
    TypeInfo();
    // XP2 declaration 0x241b5a0
    ~TypeInfo();
private:
    using ArgumentList = std::__1::vector<GameEffects::TypeInfoArgument, GameEffects::Memory::Allocator<GameEffects::TypeInfoArgument> >;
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
private:
    std::__1::string m_CommonName;  // offset 0x0
    std::__1::string m_Description;  // offset 0x18
    std::__1::string m_Tags;  // offset 0x30
    std::__1::string m_GameCapabilities;  // offset 0x48
    std::__1::string m_ContextInterfaces;  // offset 0x60
    std::__1::string m_SubjectInterfaces;  // offset 0x78
    GameEffects::TypeInfo::ArgumentList m_Arguments;  // offset 0x90
public:
    // XP2 declaration 0x241f070
    GameEffects::TypeInfo & ContextInterface<GameEffects::IGameInterface>();
    // XP2 declaration 0x241f210
    GameEffects::TypeInfo & ContextInterface<GameEffects::ITeamInterface>();
    // XP2 declaration 0x241f330
    GameEffects::TypeInfo & ContextInterface<GameEffects::ICityInterface>();
    // XP2 declaration 0x241f370
    GameEffects::TypeInfo & ContextInterface<GameEffects::IPlayerInterface>();
    // XP2 declaration 0x241f3f0
    GameEffects::TypeInfo & ContextInterface<GameEffects::IUnitInterface>();
    // XP2 declaration 0x2426070
    GameEffects::TypeInfo & ContextInterface<GameEffects::IBeliefInterface>();
    // XP2 declaration 0x241f0a0
    GameEffects::TypeInfo & SubjectInterface<GameEffects::IPlotYieldsInterface>();
    // XP2 declaration 0x241f1d0
    GameEffects::TypeInfo & SubjectInterface<GameEffects::ICombatResultsInterface>();
    // XP2 declaration 0x241f240
    GameEffects::TypeInfo & SubjectInterface<GameEffects::IPlayerInterface>();
    // XP2 declaration 0x241f2c0
    GameEffects::TypeInfo & SubjectInterface<GameEffects::ITeamInterface>();
    // XP2 declaration 0x2422990
    GameEffects::TypeInfo & SubjectInterface<GameEffects::IUnitInterface>();
    // XP2 declaration 0x2424f20
    GameEffects::TypeInfo & SubjectInterface<GameEffects::ICityInterface>();
    // XP2 declaration 0x24268e0
    GameEffects::TypeInfo & SubjectInterface<GameEffects::IPlotInterface>();
    // XP2 declaration 0x2428950
    GameEffects::TypeInfo & SubjectInterface<GameEffects::IGovernorInterface>();
    // XP2 declaration 0x2429da0
    GameEffects::TypeInfo & SubjectInterface<GameEffects::IProposedCombatInterface>();
    // XP2 declaration 0x2429dd0
    GameEffects::TypeInfo & SubjectInterface<GameEffects::IGameInterface>();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::TypeInfoArgument
namespace GameEffects {
class TypeInfoArgument {
public:
    // XP2 declaration 0x2456880
    TypeInfoArgument(const GameEffects::TypeInfoArgument &);
    // XP2 declaration 0x233ccc0
    TypeInfoArgument(const char * szName);
    // XP2 declaration 0x2438e00
    // XP2 declaration 0x2438e70
    virtual ~TypeInfoArgument();  // virtual slot 0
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
private:
    bool m_Required;  // offset 0x8
    std::__1::string m_Name;  // offset 0x10
    std::__1::string m_CommonName;  // offset 0x28
    std::__1::string m_Description;  // offset 0x40
    std::__1::string m_ArgumentType;  // offset 0x58
    std::__1::string m_DefaultValue;  // offset 0x70
    std::__1::string m_MinValue;  // offset 0x88
    std::__1::string m_MaxValue;  // offset 0xa0
    std::__1::string m_DatabaseKind;  // offset 0xb8
};
}
#endif // XP2 scaffold
