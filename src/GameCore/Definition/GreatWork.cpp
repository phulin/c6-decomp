#include "GameCore/Definition/GreatWorkIndex.inl"
#include "GameCore/Definition/GreatWorkHash.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/GreatWork.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/GreatWork.cpp.h"









namespace GameCore::Definition {

// Linux XP2 RVA 0x21fd440
void GreatWork::SetAudio(const char * audio) {
    if (audio) m_Audio = audio;
    else m_Audio.Clear();
}

// Linux XP2 RVA 0x21fd4a0
void GreatWork::SetEraType(const char * eraType) {
    if (eraType) m_EraType = eraType;
    else m_EraType.Clear();
}

// Linux XP2 RVA 0x21fd500
void GreatWork::SetGreatPersonIndividualType(const char * greatPersonIndividualType) {
    if (greatPersonIndividualType) m_GreatPersonIndividualType = greatPersonIndividualType;
    else m_GreatPersonIndividualType.Clear();
}

// Linux XP2 RVA 0x21fd560
void GreatWork::SetGreatWorkObjectType(const char * greatWorkObjectType) {
    if (greatWorkObjectType) {
        m_GreatWorkObjectType = greatWorkObjectType;
        m_GreatWorkObjectTypeHash = GameCore::Utilities::MakeHash(greatWorkObjectType);
    } else {
        m_GreatWorkObjectType.Empty();
        m_GreatWorkObjectTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fd5a0
void GreatWork::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
        m_GreatWorkTypeHash = GameCore::Utilities::MakeHash(greatWorkType);
    } else {
        m_GreatWorkType.Empty();
        m_GreatWorkTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fd5e0
void GreatWork::SetImage(const char * image) {
    if (image) m_Image = image;
    else m_Image.Clear();
}



// Linux XP2 RVA 0x21fd660
void GreatWork::SetQuote(const char * quote) {
    if (quote) m_Quote = quote;
    else m_Quote.Clear();
}

















// Linux XP2 RVA 0x2869c90
const char * GreatWork::GetGreatPersonIndividualType() const { return m_GreatPersonIndividualType.IsValid() ? m_GreatPersonIndividualType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x227cdb0
// Linux XP2 RVA 0x227ce30
GreatWork::~GreatWork() = default;





} // namespace GameCore::Definition
