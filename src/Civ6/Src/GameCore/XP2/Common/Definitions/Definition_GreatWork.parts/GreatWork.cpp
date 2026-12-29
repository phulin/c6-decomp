#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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

} // namespace GameCore::Definition
