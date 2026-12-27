#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class MomentIllustrationType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_MomentIllustrationTypeHash;
    ::String::Basic m_MomentIllustrationType;
public:
    // XP2 declaration 0x223f430
    MomentIllustrationType() = default;
    // XP2 declaration 0x227e0e0
    // XP2 declaration 0x227e110
    virtual ~MomentIllustrationType();
    MomentIllustrationType(const GameCore::Definition::MomentIllustrationType &);
    MomentIllustrationType(GameCore::Definition::MomentIllustrationType &&);
    GameCore::Definition::MomentIllustrationType & operator=(const GameCore::Definition::MomentIllustrationType &);
    GameCore::Definition::MomentIllustrationType & operator=(GameCore::Definition::MomentIllustrationType &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223f470
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e77f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e7d20
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d060
    const char * GetTypeName() const;
    const char * GetMomentIllustrationType() const;
    uint32 GetMomentIllustrationTypeHash() const;
    // XP2 declaration 0x2203300
    void SetMomentIllustrationType(const char * momentIllustrationType);
    // XP2 declaration 0x231d030
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
