#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustration.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203200
GameCore::Definition::MomentIllustration * MomentIllustrationCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f390
    auto* row = new MomentIllustration();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGameDataType(query->GetText(1));
    row->SetMomentDataType(query->GetText(2));
    row->SetMomentIllustrationType(query->GetText(3));
    row->SetTexture(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x2203180
void MomentIllustration::SetGameDataType(const char * gameDataType) {
    if (gameDataType) {
        m_GameDataType = gameDataType;
    } else {
        m_GameDataType.Empty();
    }
}

// Linux XP2 RVA 0x22031a0
void MomentIllustration::SetMomentDataType(const char * momentDataType) {
    if (momentDataType) {
        m_MomentDataType = momentDataType;
    } else {
        m_MomentDataType.Empty();
    }
}

// Linux XP2 RVA 0x22031c0
void MomentIllustration::SetMomentIllustrationType(const char * momentIllustrationType) {
    if (momentIllustrationType) {
        m_MomentIllustrationType = momentIllustrationType;
    } else {
        m_MomentIllustrationType.Empty();
    }
}

// Linux XP2 RVA 0x22031e0
void MomentIllustration::SetTexture(const char * texture) {
    if (texture) {
        m_Texture = texture;
    } else {
        m_Texture.Empty();
    }
}

// Linux XP2 RVA 0x22032e0
const char * MomentIllustrationCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentIllustrations";
}

// Linux XP2 RVA 0x22032f0
const char * MomentIllustrationCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GameDataType, MomentDataType, MomentIllustrationType, Texture FROM MomentIllustrations"
           " ORDER BY rowid";
}

} // namespace GameCore::Definition
