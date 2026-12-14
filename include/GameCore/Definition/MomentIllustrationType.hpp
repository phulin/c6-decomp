#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class MomentIllustrationType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2203300
    void SetMomentIllustrationType(const char * momentIllustrationType);
    // XP2 declaration 0x223f430
    MomentIllustrationType();
    // XP2 declaration 0x223f470
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e0e0
    // XP2 declaration 0x227e110
    virtual ~MomentIllustrationType();
    // XP2 declaration 0x22e77f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22e7d20
    uint32_t GetTypeHash() const;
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
