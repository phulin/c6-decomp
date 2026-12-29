#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "Reconstruction/inc/Data/VariantManager.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ConfigurationKeys_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Utility.h"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Reconstruction/src/String/Buffer.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include <cstddef>
#include "Reconstruction/inc/GameCore/Configuration/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"

namespace GameCore::Configuration::Map {

// Linux XP2 RVA 0x28ea2c0
Instance::Instance() : m_pkParent(nullptr), m_pkVariants(nullptr) { Reset(); }

constexpr const char* mapSource =
    C6_SRC_XP2_COMMON("Configuration_Map.cpp");

} // namespace GameCore::Configuration::Map

namespace Platform {
int wcscpy_s(wchar_t*, std::size_t, const wchar_t*);
namespace Details {
template<typename T> int impl_strcpy_s(T*, std::size_t, const T*);
}
}

namespace Path {
void GetFileExtension(const wchar_t*, wchar_t*, std::size_t);
}

namespace GameCore::Configuration::Map {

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

// Linux XP2 RVA 0x28ea3e0
bool Instance::IsRandomMapScript() const {
    return m_pkVariants->GetVariant(Key_IsRandomMapScript);
}

// Linux XP2 RVA 0x28ea400
bool Instance::HasScript() const {
    const auto& script = m_pkVariants->GetVariant(Key_MapScript);
    return script.IsArray() ? script.GetElementCount() > 0 &&
           (script.GetType() == Data::VariantValueType::dvt_char8 ||
            script.GetType() == Data::VariantValueType::dvt_char16) : false;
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

// Linux XP2 RVA 0x28ea3c0
void Instance::BindEntries() {
    Utility::SetDefaultValue(m_pkVariants, Key_MapSize, 0, false);
}

// Linux XP2 RVA 0x28ea460
bool Instance::GetScript(char16_t* pszBuffer, unsigned int uiBufferLength) const {
    const auto& script = m_pkVariants->GetVariant(Key_MapScript);
    if (const auto* wide = static_cast<const char16_t*>(script)) {
        Platform::Details::impl_strcpy_s(pszBuffer, uiBufferLength, wide);
        return true;
    }
    if (const auto* narrow = static_cast<const char*>(script)) {
        String::Buffer<260, String::UTF16> converted;
        converted.TranslateFrom<String::UTF8>(narrow);
        Platform::Details::impl_strcpy_s(pszBuffer, uiBufferLength, converted.c_str());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28ea510
bool Instance::GetScript(wchar_t* pszBuffer, unsigned int uiBufferLength) const {
    const auto& script = m_pkVariants->GetVariant(Key_MapScript);
    if (const auto* narrow = static_cast<const char*>(script)) {
        String::Buffer<260, String::WIDE_CHAR> converted;
        converted.TranslateFrom<String::UTF8>(narrow);
        Platform::wcscpy_s(pszBuffer, uiBufferLength, converted.c_str());
        return true;
    }
    if (const auto* wide = static_cast<const char16_t*>(script)) {
        String::Buffer<260, String::WIDE_CHAR> converted;
        converted.TranslateFrom<String::UTF16>(wide);
        Platform::wcscpy_s(pszBuffer, uiBufferLength, converted.c_str());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28ea600
bool Instance::GetScript(char* pszBuffer, unsigned int uiBufferLength) const {
    const auto& script = m_pkVariants->GetVariant(Key_MapScript);
    if (const auto* narrow = static_cast<const char*>(script)) {
        Platform::strcpy_s(pszBuffer, uiBufferLength, narrow);
        return true;
    }
    if (const auto* wide = static_cast<const char16_t*>(script)) {
        String::Buffer<260, String::UTF8> converted;
        converted.TranslateFrom<String::UTF16>(wide);
        Platform::strcpy_s(pszBuffer, uiBufferLength, converted.c_str());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28ea6c0
void Instance::SetScript(const char16_t* pszBuffer) {
    m_pkVariants->SetVariant(Key_MapScript, pszBuffer);
}

// Linux XP2 RVA 0x28ea700
bool Instance::GetMapImportFilename(char* pszBuffer, unsigned int uiBufferLength) const {
    const auto& filename = m_pkVariants->GetVariant(Key_MapImportFilename);
    if (const auto* narrow = static_cast<const char*>(filename)) {
        Platform::strcpy_s(pszBuffer, uiBufferLength, narrow);
        return true;
    }
    if (const auto* wide = static_cast<const char16_t*>(filename)) {
        String::Buffer<260, String::UTF8> converted;
        converted.TranslateFrom<String::UTF16>(wide);
        Platform::strcpy_s(pszBuffer, uiBufferLength, converted.c_str());
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28ea7c0
void Instance::SetMapImportFilename(const char16_t* pszBuffer) {
    m_pkVariants->SetVariant(Key_MapImportFilename, pszBuffer);
}

// Linux XP2 RVA 0x28ea800
void Instance::SetMapWorldWrap(bool bNewValue) {
    m_pkVariants->SetVariant(Key_IsWrapOn, bNewValue);
}

// Linux XP2 RVA 0x28ea840
bool Instance::IsWorldBuilder() const {
    if (m_pkVariants->GetVariant(Key_IsWorldBuilder)) return true;
    if (!HasScript()) return false;
    ::Path::FixedBuffer scriptPath;
    GetScript(scriptPath.GetBufferWriter(), scriptPath.GetBufferSize());
    ::Path::FixedBuffer extension;
    ::Path::GetFileExtension(scriptPath.c_str(), extension.GetBufferWriter(), extension.GetBufferSize());
    if (extension.CompareNoCase(L".Civ6Map") == 0) return true;
    return false;
}

// Linux XP2 RVA 0x28ea9d0
GameCore::MapSizeTypes Instance::GetMapSize() const {
    return static_cast<GameCore::MapSizeTypes>(static_cast<int>(m_pkVariants->GetVariant(Key_MapSize)));
}

// Linux XP2 RVA 0x28ea9f0
void Instance::SetMapSize(GameCore::MapSizeTypes eMapSize) {
    m_pkVariants->SetVariant(Key_MapSize, static_cast<int>(eMapSize));
}

// Linux XP2 RVA 0x28eaa10
unsigned int Instance::GetRandomSeed() const {
    return m_pkVariants->GetVariant(Key_RandomSeed);
}

// Linux XP2 RVA 0x28eaa30
const Instance& GetInstance() {
    return Context::Globals::GetConfiguration()->GetMapConfiguration();
}

// Linux XP2 RVA 0x28eaa40
Instance& EditInstance() {
    return Context::Globals::EditConfiguration()->EditMapConfiguration();
}

// Linux XP2 RVA 0x28ea2d0
void Instance::Reset() {
    if (!m_pkVariants) return;
    m_pkVariants->Clear(nullptr);
    BindEntries();
}

} // namespace GameCore::Configuration::Map
