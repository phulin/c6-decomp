#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "au/GameCore/Definition/Resolution.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2214980
void Resolution::SetAILuaTargetChooser(const char * aILuaTargetChooser) {
    if (aILuaTargetChooser) m_AILuaTargetChooser = ::String::Basic(aILuaTargetChooser);
    else m_AILuaTargetChooser.Clear();
}

// Linux XP2 RVA 0x22149e0
void Resolution::SetAITargetChooser(const char * aITargetChooser) {
    if (aITargetChooser) {
        m_AITargetChooser = ::String::Basic(aITargetChooser);
        m_AITargetChooserHash = GameCore::Utilities::MakeHash(aITargetChooser);
    } else {
        m_AITargetChooser.Clear();
        m_AITargetChooserHash = 0;
    }
}

// Linux XP2 RVA 0x2214a60
void Resolution::SetEarliestEra(const char * earliestEra) {
    if (earliestEra) {
        m_EarliestEra = ::String::Basic(earliestEra);
        m_EarliestEraHash = GameCore::Utilities::MakeHash(earliestEra);
    } else {
        m_EarliestEra.Clear();
        m_EarliestEraHash = 0;
    }
}

// Linux XP2 RVA 0x280cd60
const char * Resolution::GetEffect1Description() const {
    return m_Effect1Description.IsValid() ? m_Effect1Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2214ae0
void Resolution::SetEffect1Description(const char * effect1Description) {
    if (effect1Description) m_Effect1Description = ::String::Basic(effect1Description);
    else m_Effect1Description.Clear();
}

// Linux XP2 RVA 0x280cd90
const char * Resolution::GetEffect2Description() const {
    return m_Effect2Description.IsValid() ? m_Effect2Description.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2214b40
void Resolution::SetEffect2Description(const char * effect2Description) {
    if (effect2Description) m_Effect2Description = ::String::Basic(effect2Description);
    else m_Effect2Description.Clear();
}

// Linux XP2 RVA 0x2214bb0
void Resolution::SetLatestEra(const char * latestEra) {
    if (latestEra) {
        m_LatestEra = ::String::Basic(latestEra);
        m_LatestEraHash = GameCore::Utilities::MakeHash(latestEra);
    } else {
        m_LatestEra.Clear();
        m_LatestEraHash = 0;
    }
}

// Linux XP2 RVA 0x2214cd0
void Resolution::SetValidationLua(const char * validationLua) {
    if (validationLua) m_ValidationLua = ::String::Basic(validationLua);
    else m_ValidationLua.Clear();
}

} // namespace GameCore::Definition
