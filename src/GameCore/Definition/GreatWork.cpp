#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fd440
void GreatWork::SetAudio(const char* audio) {
    if (audio) m_Audio = audio;
    else m_Audio.reset();
}

// Linux XP2 RVA 0x21fd4a0
void GreatWork::SetEraType(const char* eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.reset();
}

// Linux XP2 RVA 0x21fd500
void GreatWork::SetGreatPersonIndividualType(const char* greatPersonIndividualType) {
    if (greatPersonIndividualType) m_GreatPersonIndividualType = greatPersonIndividualType;
    else m_GreatPersonIndividualType.reset();
}

// Linux XP2 RVA 0x21fd560
void GreatWork::SetGreatWorkObjectType(const char* greatWorkObjectType) {
    m_GreatWorkObjectType = greatWorkObjectType ? greatWorkObjectType : "";
    m_GreatWorkObjectTypeHash = greatWorkObjectType ? GameCore::Utilities::MakeHash(greatWorkObjectType) : 0;
}

// Linux XP2 RVA 0x21fd5a0
void GreatWork::SetGreatWorkType(const char* greatWorkType) {
    m_GreatWorkType = greatWorkType ? greatWorkType : "";
    m_GreatWorkTypeHash = greatWorkType ? GameCore::Utilities::MakeHash(greatWorkType) : 0;
}

// Linux XP2 RVA 0x21fd5e0
void GreatWork::SetImage(const char* image) {
    if (image) m_Image = image;
    else m_Image.reset();
}

// Linux XP2 RVA 0x21fd640
void GreatWork::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21fd660
void GreatWork::SetQuote(const char* quote) {
    if (quote) m_Quote = quote;
    else m_Quote.reset();
}

// Linux XP2 RVA 0x2238860
GreatWork::GreatWork() = default;

// Linux XP2 RVA 0x227cdb0
// Linux XP2 RVA 0x227ce30
GreatWork::~GreatWork() = default;

// Linux XP2 RVA 0x231c740
void GreatWork::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x242fb70
const char* GreatWork::GetGreatWorkType() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition
