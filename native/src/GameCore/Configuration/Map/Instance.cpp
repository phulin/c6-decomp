#include "GameCore/Configuration/Map/Instance.hpp"
#include "Data/TypedVariantMap.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Utility.hpp"
#include "Data/VariantKey.hpp"
#include "GameCore/Configuration/Allocation.hpp"

namespace GameCore::Configuration::Map {

// Linux XP2 RVA 0x28ea2c0
Instance::Instance() : m_pkParent(nullptr), m_pkVariants(nullptr) { Reset(); }

} // namespace GameCore::Configuration::Map

namespace GameCore::Configuration::Map {

constexpr char mapSource[] =
    "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Configuration_Map.cpp";

extern Data::VariantKey Key_IsRandomMapScript;
extern Data::VariantKey Key_IsRandomMapSize;
extern Data::VariantKey Key_IsWorldBuilder;
extern Data::VariantKey Key_IsWrapOn;
extern Data::VariantKey Key_Map;
extern Data::VariantKey Key_MapScript;
extern Data::VariantKey Key_MapSize;

// Linux XP2 RVA 0x28ea300
void Instance::Initialize(Data::TypedVariantMap& kParent) {
    m_pkParent = &kParent;
    if (auto* map = m_pkParent->FindVariant(Key_Map)) {
        m_pkVariants = *map;
    } else {
        m_pkVariants = new (Platform::GetMemBlockType(), mapSource, 38, 51, 0) Data::TypedVariantMap;
        m_pkParent->SetVariant(Key_Map, m_pkVariants);
    }
    BindEntries();
}

// Linux XP2 RVA 0x28ea2d0
void Instance::Reset() {
    if (!m_pkVariants) return;
    m_pkVariants->Clear(nullptr);
    BindEntries();
}

// Linux XP2 RVA 0x28ea3e0
bool Instance::IsRandomMapScript() const {
    return m_pkVariants->GetVariant(Key_IsRandomMapScript);
}

// Linux XP2 RVA 0x28ea400
bool Instance::HasScript() const {
    const auto& script = m_pkVariants->GetVariant(Key_MapScript);
    return script.IsArray() && script.GetElementCount() &&
           (script.GetType() == Data::VariantValueType::dvt_char8 ||
            script.GetType() == Data::VariantValueType::dvt_char16);
}

// Linux XP2 RVA 0x28ea6e0
void Instance::SetScript(const char* pszBuffer) {
    m_pkVariants->SetVariant(Key_MapScript, pszBuffer);
}

// Linux XP2 RVA 0x28ea7e0
bool Instance::GetMapWorldWrap() const {
    return m_pkVariants->GetVariant(Key_IsWrapOn);
}

// Linux XP2 RVA 0x28ea820
bool Instance::IsRandomMapSize() const {
    return m_pkVariants->GetVariant(Key_IsRandomMapSize);
}

// Linux XP2 RVA 0x28ea9b0
void Instance::SetWorldBuilder(bool bState) {
    m_pkVariants->SetVariant(Key_IsWorldBuilder, bState);
}

// Linux XP2 RVA 0x2973e40
const Data::TypedVariantMap& Instance::GetValues() const {
    return *m_pkVariants;
}

// Linux XP2 RVA 0x28ea3c0
void Instance::BindEntries() {
    Utility::SetDefaultValue(m_pkVariants, Key_MapSize, 0, false);
}

} // namespace GameCore::Configuration::Map
