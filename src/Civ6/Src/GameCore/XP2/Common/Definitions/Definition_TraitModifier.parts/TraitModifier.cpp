#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TraitModifier.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/TraitModifier.cpp.h"

// Linux XP2 RVA 0x29156b0
uint32 GameCore::Definition::TraitModifier::GetModifierIdHash() const {
    return m_ModifierIdHash;
}

namespace GameCore::Definition {

} // namespace GameCore::Definition
