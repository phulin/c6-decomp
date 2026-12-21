#include "String/BasicT.inl"
#include "GameCore/Definition/MomentIllustration.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x223f420
void GameCore::Definition::MomentIllustration::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22e74d0
void GameCore::Definition::MomentIllustration::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x231d000
void MomentIllustration::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x223f390
MomentIllustration::MomentIllustration() = default;

// Linux XP2 RVA 0x227e080
// Linux XP2 RVA 0x227e0c0
MomentIllustration::~MomentIllustration() = default;

} // namespace GameCore::Definition
