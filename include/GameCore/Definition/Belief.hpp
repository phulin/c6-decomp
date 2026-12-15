#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Belief : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_BeliefClassTypeHash{};
    std::uint32_t m_BeliefTypeHash{};
    std::string m_BeliefClassType{};
    std::string m_BeliefType{};
    std::string m_Description{};
    std::string m_Name{};
    const BeliefClass* m_BeliefClassTypeReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    [[nodiscard]] const BeliefClass* GetBeliefClassTypeReference() const;
    void SetBeliefClassTypeReference(const BeliefClass* beliefClassTypeReference);

    [[nodiscard]] const char* GetBeliefType() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const char* GetTypeName() const;

    [[nodiscard]] std::uint32_t GetBeliefClassTypeHash() const;
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetBeliefClassType(const char * beliefClassType);
    void SetBeliefType(const char * beliefType);
    void SetDescription(const char * description);
    void SetName(const char * name);
    Belief();
    ~Belief() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
