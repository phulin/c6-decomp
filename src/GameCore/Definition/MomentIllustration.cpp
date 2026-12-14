#include "GameCore/Definition/MomentIllustration.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203180
void MomentIllustration::SetGameDataType(const char* gameDataType) {
    m_GameDataType = gameDataType ? gameDataType : "";
}

// Linux XP2 RVA 0x22031a0
void MomentIllustration::SetMomentDataType(const char* momentDataType) {
    m_MomentDataType = momentDataType ? momentDataType : "";
}

// Linux XP2 RVA 0x22031c0
void MomentIllustration::SetMomentIllustrationType(const char* momentIllustrationType) {
    m_MomentIllustrationType = momentIllustrationType ? momentIllustrationType : "";
}

// Linux XP2 RVA 0x22031e0
void MomentIllustration::SetTexture(const char* texture) {
    m_Texture = texture ? texture : "";
}

// Linux XP2 RVA 0x223f390
MomentIllustration::MomentIllustration() = default;

// Linux XP2 RVA 0x227e080
// Linux XP2 RVA 0x227e0c0
MomentIllustration::~MomentIllustration() = default;

// XP2 pending 0x231d000
void MomentIllustration::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d000: ret
    */
    xp2::unimplemented(0x231d000);
}

} // namespace GameCore::Definition
