#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustration.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::MomentIllustration::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::MomentIllustration::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void MomentIllustration::SetGameDataType(const char * gameDataType) {
    if (gameDataType) {
        m_GameDataType = gameDataType;
    } else {
        m_GameDataType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MomentIllustration::SetMomentDataType(const char * momentDataType) {
    if (momentDataType) {
        m_MomentDataType = momentDataType;
    } else {
        m_MomentDataType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MomentIllustration::SetMomentIllustrationType(const char * momentIllustrationType) {
    if (momentIllustrationType) {
        m_MomentIllustrationType = momentIllustrationType;
    } else {
        m_MomentIllustrationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MomentIllustration::SetTexture(const char * texture) {
    if (texture) {
        m_Texture = texture;
    } else {
        m_Texture.Empty();
    }
}
}
namespace GameCore::Definition {
inline void MomentIllustration::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}
