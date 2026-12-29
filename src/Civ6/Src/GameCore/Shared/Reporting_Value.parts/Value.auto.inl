#pragma once
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
namespace GameCore::Reporting {
inline Value::Value(uint key, int64 iValue) : m_uiKey(key) {
    m_kVariant.Set(iValue);
}
}
namespace GameCore::Reporting {
inline Value::Value(uint key, uint64 uiValue) : m_uiKey(key) {
    m_kVariant.Set(uiValue);
}
}
namespace GameCore::Reporting {
inline Value::Value(uint key, const char16* pszString) : m_uiKey(key) {
    m_kVariant.Set(pszString != nullptr);
}
}
namespace GameCore::Reporting {
inline Value::Value(uint key, const bool* pbValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, pbValue, uiElementCount);
}
}
namespace GameCore::Reporting {
inline Value::Value(uint key, const int32* piValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, piValue, uiElementCount);
}
}
namespace GameCore::Reporting {
inline Value::Value(uint key, const uint32* puiValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, puiValue, uiElementCount);
}
}
namespace GameCore::Reporting {
inline Value::Value(uint key, const int64* piValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, piValue, uiElementCount);
}
}
namespace GameCore::Reporting {
inline Value::Value(uint key, const uint64* puiValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, puiValue, uiElementCount);
}
}
namespace GameCore::Reporting {
inline Value::Value(uint key, const float* pfValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, pfValue, uiElementCount);
}
}
namespace GameCore::Reporting {
inline Value::Value(uint key, const ::Data::TypedVariant& kVariant) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, kVariant);
}
}
namespace GameCore::Reporting {
inline Value::Value(uint key, ::Data::TypedVariant* pkVariant) : m_uiKey(key) {
    if (pkVariant) m_kVariant = std::move(*pkVariant);
}
}
