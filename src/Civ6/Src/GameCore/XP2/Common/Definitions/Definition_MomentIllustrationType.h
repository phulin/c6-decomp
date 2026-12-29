#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MomentIllustrationType; }

namespace GameCore::Definition {

class MomentIllustrationTypeCollectionBuilder {
public:
    // XP2 declaration 0x2203340
    static GameCore::Definition::MomentIllustrationType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22033c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22033d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::MomentIllustrationType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MomentIllustrationType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::MomentIllustrationType::GetTypeHash() const {
    return m_MomentIllustrationTypeHash;
}
namespace GameCore::Definition {
inline void MomentIllustrationType::SetMomentIllustrationType(const char * momentIllustrationType) {
    if (momentIllustrationType) {
        m_MomentIllustrationType = momentIllustrationType;
        m_MomentIllustrationTypeHash = GameCore::Utilities::MakeHash(momentIllustrationType);
    } else {
        m_MomentIllustrationType.Empty();
        m_MomentIllustrationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void MomentIllustrationType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * MomentIllustrationTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentIllustrationTypes";
}
}
namespace GameCore::Definition {
inline const char * MomentIllustrationTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MomentIllustrationType FROM MomentIllustrationTypes ORDER BY rowid";
}
}
