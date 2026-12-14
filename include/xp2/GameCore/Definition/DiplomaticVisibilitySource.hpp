#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class DiplomaticVisibilitySource : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f3fc0
    void SetActionDescription(const char * actionDescription);
    // XP2 declaration 0x21f3fe0
    void SetDescription(const char * description);
    // XP2 declaration 0x21f4000
    void SetGossipString(const char * gossipString);
    // XP2 declaration 0x21f4020
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    // XP2 declaration 0x21f4080
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x21f40e0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x21f4140
    void SetVisibilitySourceType(const char * visibilitySourceType);
    // XP2 declaration 0x222db90
    DiplomaticVisibilitySource();
    // XP2 declaration 0x222dc90
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x222dca0
    void SetIsAlly(bool ally);
    // XP2 declaration 0x222dcb0
    void SetIsDelegate(bool delegate);
    // XP2 declaration 0x222dcc0
    void SetIsFromCitizen(bool fromCitizen);
    // XP2 declaration 0x222dcd0
    void SetLevelRequired(int32_t levelRequired);
    // XP2 declaration 0x222dce0
    void SetIsSpy(bool spy);
    // XP2 declaration 0x222dcf0
    void SetIsTrader(bool trader);
    // XP2 declaration 0x227aae0
    // XP2 declaration 0x227ab40
    virtual ~DiplomaticVisibilitySource();
    // XP2 declaration 0x228cc70
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x228ccf0
    void SetGreatPersonIndividualReference(const GameCore::Definition::GreatPersonIndividual * greatPersonIndividualReference);
    // XP2 declaration 0x228cd20
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x228cd50
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x22c1310
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b970
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x29b36c0
    const char * GetGossipString() const;
    // XP2 declaration 0x29b36d0
    bool IsFromCitizen() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_VisibilitySourceTypeHash;  // 0x18
    int32_t m_LevelRequired;  // 0x1c
    String::Basic m_ActionDescription;  // 0x20
    String::Basic m_Description;  // 0x28
    String::Basic m_GossipString;  // 0x30
    String::Basic m_VisibilitySourceType;  // 0x38
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_GreatPersonIndividualType;  // 0x40
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x50
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TraitType;  // 0x60
    bool m_Ally;  // 0x70
    bool m_Delegate;  // 0x70
    bool m_FromCitizen;  // 0x70
    bool m_Spy;  // 0x70
    bool m_Trader;  // 0x70
    const GameCore::Definition::GreatPersonIndividual * m_GreatPersonIndividualReference;  // 0x78
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x80
    const GameCore::Definition::Trait * m_TraitReference;  // 0x88
};

} // namespace xp2::GameCore::Definition
