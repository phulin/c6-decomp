#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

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
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_MomentIllustrationTypeHash;  // 0x18
    String::Basic m_MomentIllustrationType;  // 0x20
};

} // namespace xp2::GameCore::Definition
