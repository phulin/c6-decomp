#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.auto.inl"

namespace GameCore::Reporting {

// Linux XP2 RVA 0x2d4c920
Value::~Value() {
    ::Data::TypedVariantManager::GetDefault().DestroyVariant(m_kVariant);
}

// Linux XP2 RVA 0x2d4c970
Value::Value(uint key, bool bValue) : m_uiKey(key) {
    m_kVariant.Set(bValue);
}

// Linux XP2 RVA 0x2d4c9b0
Value::Value(uint key, int32 iValue) : m_uiKey(key) {
    m_kVariant.Set(iValue);
}

// Linux XP2 RVA 0x2d4c9f0
Value::Value(uint key, uint32 uiValue) : m_uiKey(key) {
    m_kVariant.Set(uiValue);
}

// Linux XP2 RVA 0x2d4ca30
Value::Value(uint key, float fValue) : m_uiKey(key) {
    m_kVariant.Set(fValue);
}

// Linux XP2 RVA 0x2d4cb00
Value::Value(uint key, const char* pszString) : m_uiKey(key) {
    m_kVariant.Set(pszString);
}

// Linux XP2 RVA 0x2d4cd70
Value::Value(uint key, const Player::ComponentID& kValue) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(
        m_kVariant, ::Data::VariantValueType(0x400), &kValue, sizeof(kValue), 1, 0x1000000);
}

// Linux XP2 RVA 0x2d4cdd0
Value::Value(uint key, const PlotCoord& kValue) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(
        m_kVariant, ::Data::VariantValueType(0xd), &kValue, sizeof(kValue), 1, 0x1000000);
}

// Linux XP2 RVA 0x2d4ca80
Value::Value(uint key, int64 iValue) : m_uiKey(key) {
    m_kVariant.Set(iValue);
}

// Linux XP2 RVA 0x2d4cac0
Value::Value(uint key, uint64 uiValue) : m_uiKey(key) {
    m_kVariant.Set(uiValue);
}

// Linux XP2 RVA 0x2d4cb40
Value::Value(uint key, const char16* pszString) : m_uiKey(key) {
    m_kVariant.Set(pszString != nullptr);
}

// Linux XP2 RVA 0x2d4cb90
Value::Value(uint key, const bool* pbValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, pbValue, uiElementCount);
}

// Linux XP2 RVA 0x2d4cbe0
Value::Value(uint key, const int32* piValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, piValue, uiElementCount);
}

// Linux XP2 RVA 0x2d4cc30
Value::Value(uint key, const uint32* puiValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, puiValue, uiElementCount);
}

// Linux XP2 RVA 0x2d4cc80
Value::Value(uint key, const int64* piValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, piValue, uiElementCount);
}

// Linux XP2 RVA 0x2d4ccd0
Value::Value(uint key, const uint64* puiValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, puiValue, uiElementCount);
}

// Linux XP2 RVA 0x2d4cd20
Value::Value(uint key, const float* pfValue, uint uiElementCount) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, pfValue, uiElementCount);
}

// Linux XP2 RVA 0x2d4ce30
Value::Value(uint key, const ::Data::TypedVariant& kVariant) : m_uiKey(key) {
    ::Data::TypedVariantManager::GetDefault().CreateVariant(m_kVariant, kVariant);
}

// Linux XP2 RVA 0x2d4ce80
Value::Value(uint key, ::Data::TypedVariant* pkVariant) : m_uiKey(key) {
    if (pkVariant) m_kVariant = std::move(*pkVariant);
}

} // namespace GameCore::Reporting
