#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustrationType.h"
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
