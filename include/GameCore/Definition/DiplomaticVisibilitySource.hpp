#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class DiplomaticVisibilitySource : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_VisibilitySourceTypeHash{};
    std::int32_t m_LevelRequired{};
    std::string m_ActionDescription{};
    std::string m_Description{};
    std::string m_GossipString{};
    std::string m_VisibilitySourceType{};
    std::optional<std::string> m_GreatPersonIndividualType{};
    std::optional<std::string> m_PrereqTech{};
    std::optional<std::string> m_TraitType{};
    bool m_Ally{};
    bool m_Delegate{};
    bool m_FromCitizen{};
    bool m_Spy{};
    bool m_Trader{};
    const GreatPersonIndividual* m_GreatPersonIndividualReference{};
    const Technology* m_PrereqTechReference{};
    const Trait* m_TraitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsAlly(bool ally);
    void SetIsDelegate(bool delegate);
    [[nodiscard]] bool IsFromCitizen() const;
    void SetIsFromCitizen(bool fromCitizen);
    void SetLevelRequired(std::int32_t levelRequired);
    void SetIsSpy(bool spy);
    void SetIsTrader(bool trader);
    void SetGreatPersonIndividualReference(const GreatPersonIndividual* greatPersonIndividualReference);
    void SetPrereqTechReference(const Technology* prereqTechReference);
    void SetTraitReference(const Trait* traitReference);

    [[nodiscard]] const GreatPersonIndividual* GetGreatPersonIndividualReference() const;
    [[nodiscard]] const Technology* GetPrereqTechReference() const;
    [[nodiscard]] const Trait* GetTraitReference() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsAlly() const;
    [[nodiscard]] bool IsDelegate() const;
    [[nodiscard]] bool IsSpy() const;
    [[nodiscard]] bool IsTrader() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetLevelRequired() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetActionDescription(const char * actionDescription);
    void SetDescription(const char * description);
    void SetGossipString(const char * gossipString);
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    void SetPrereqTech(const char * prereqTech);
    void SetTraitType(const char * traitType);
    void SetVisibilitySourceType(const char * visibilitySourceType);
    DiplomaticVisibilitySource();
    ~DiplomaticVisibilitySource() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetGossipString() const;
};
}
