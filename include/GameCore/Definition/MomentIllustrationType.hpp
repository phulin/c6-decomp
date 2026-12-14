#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class MomentIllustrationType : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x223f470
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e77f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22e7d20
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MomentIllustrationTypeHash; }

    // XP2 declaration 0x2203300
    void SetMomentIllustrationType(const char * momentIllustrationType);
    MomentIllustrationType();
    virtual ~MomentIllustrationType();
    // XP2 declaration 0x231d030
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d060
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_MomentIllustrationTypeHash;  // 0x18
    std::string m_MomentIllustrationType;  // 0x20
};

} // namespace GameCore::Definition
