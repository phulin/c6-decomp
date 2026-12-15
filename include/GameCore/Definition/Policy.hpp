#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Policy : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PolicyTypeHash{};
    std::string m_GovernmentSlotType{};
    std::string m_Name{};
    std::string m_PolicyType{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    bool m_ExplicitUnlock{};
    std::optional<bool> m_RequiresGovernmentUnlock{};
    PolicyModifierReferenceCollection m_PolicyModifiers{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};
    const GovernmentSlot* m_SlotReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsExplicitUnlock(bool explicitUnlock);
    void SetIsRequiresGovernmentUnlock(const std::optional<bool>& requiresGovernmentUnlock);
    void SetPolicyModifiers(PolicyModifierReferenceCollection&& policyModifiers);
    void SetPrereqCivicReference(const Civic* prereqCivicReference);
    void SetPrereqTechReference(const Technology* prereqTechReference);
    void SetSlotReference(const GovernmentSlot* slotReference);

    [[nodiscard]] std::optional<bool> IsRequiresGovernmentUnlock() const;

    [[nodiscard]] const char* GetPolicyType() const;
    [[nodiscard]] const Civic* GetPrereqCivicReference() const;
    [[nodiscard]] const Technology* GetPrereqTechReference() const;
    [[nodiscard]] const GovernmentSlot* GetSlotReference() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] bool IsExplicitUnlock() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetPolicyTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetDescription(const char * description);
    void SetGovernmentSlotType(const char * governmentSlotType);
    void SetName(const char * name);
    void SetPolicyType(const char * policyType);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    Policy();
    ~Policy() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetGovernmentSlotType() const;
    const char * GetName() const;
};
}
