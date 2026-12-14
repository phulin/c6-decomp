#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class DiplomaticVisibilitySource : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    bool m_FromCitizen{};

    // Linux XP2 RVA 0x228cc70
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x222dc90
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22c1310
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x222dca0
    void SetIsAlly(bool ally) { m_Ally = ally; }
    // Linux XP2 RVA 0x222dcb0
    void SetIsDelegate(bool delegate) { m_Delegate = delegate; }
    // Linux XP2 RVA 0x29b36d0
    [[nodiscard]] bool IsFromCitizen() const { return m_FromCitizen; }
    // Linux XP2 RVA 0x222dcc0
    void SetIsFromCitizen(bool fromCitizen) { m_FromCitizen = fromCitizen; }
    // Linux XP2 RVA 0x222dcd0
    void SetLevelRequired(std::int32_t levelRequired) { m_LevelRequired = levelRequired; }
    // Linux XP2 RVA 0x222dce0
    void SetIsSpy(bool spy) { m_Spy = spy; }
    // Linux XP2 RVA 0x222dcf0
    void SetIsTrader(bool trader) { m_Trader = trader; }
    // Linux XP2 RVA 0x228ccf0
    void SetGreatPersonIndividualReference(const GreatPersonIndividual* greatPersonIndividualReference) { m_GreatPersonIndividualReference = greatPersonIndividualReference; }
    // Linux XP2 RVA 0x228cd20
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
    // Linux XP2 RVA 0x228cd50
    void SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    std::string m_VisibilitySourceType{};
    bool m_Spy{};
    bool m_Trader{};
    bool m_Delegate{};
    bool m_Ally{};
    const GreatPersonIndividual* m_GreatPersonIndividualReference{};
    const Technology* m_PrereqTechReference{};
    const Trait* m_TraitReference{};

    // Linux XP2 RVA 0x2ab76c0
    [[nodiscard]] const GreatPersonIndividual* GetGreatPersonIndividualReference() const { return m_GreatPersonIndividualReference; }
    // Linux XP2 RVA 0x29b34b0
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x29b34c0
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }
    // Linux XP2 RVA 0x231b9a0
    [[nodiscard]] const char* GetTypeName() const { return m_VisibilitySourceType.c_str(); }
    // Linux XP2 RVA 0x2ab76a0
    [[nodiscard]] bool IsAlly() const { return m_Ally; }
    // Linux XP2 RVA 0x2ab7690
    [[nodiscard]] bool IsDelegate() const { return m_Delegate; }
    // Linux XP2 RVA 0x29b34a0
    [[nodiscard]] bool IsSpy() const { return m_Spy; }
    // Linux XP2 RVA 0x2ab7680
    [[nodiscard]] bool IsTrader() const { return m_Trader; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_VisibilitySourceTypeHash{};
    std::int32_t m_LevelRequired{};

    // Linux XP2 RVA 0x21b6fa0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x2ab76b0
    [[nodiscard]] std::int32_t GetLevelRequired() const { return m_LevelRequired; }
    // Linux XP2 RVA 0x21b6f80
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_VisibilitySourceTypeHash; }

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
    static void Construct();
    // XP2 declaration 0x227aae0
    // XP2 declaration 0x227ab40
    void Destruct();
    // XP2 declaration 0x231b970
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x29b36c0
    const char * GetGossipString() const;
};
}
