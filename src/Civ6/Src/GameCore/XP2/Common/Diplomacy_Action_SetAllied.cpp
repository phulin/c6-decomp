#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetAllied.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290e9a0
bool SetAllied::IsValid() const { return true; }

// Linux XP2 RVA 0x290e9b0
Instance* SetAllied::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetAllied.cpp"),
        99, 51, 0) SetAllied(eStatementTypeID);
}

// Linux XP2 RVA 0x290ea20
SetAllied* SetAllied::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, bool bState) {
    auto* action = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Action_SetAllied.cpp"),
        107, 51, 0) SetAllied(Types::Type::ALLY);
    action->SetFromPlayer(eFromPlayer);
    action->SetToPlayer(eToPlayer);
    action->m_bState = bState;
    return action;
}

// Linux XP2 RVA 0x290eac0
void SetAllied::Register() {
    Manager::RegisterName("ALLY");
    Manager::Register(Types::Type::ALLY, &SetAllied::Create);
}

// Linux XP2 RVA 0x290e920
void SetAllied::ToVariants(::Data::TypedVariantMap & fields) const {
    Instance::ToVariants(fields);
    fields.SetVariant(0x0a653b30u, m_bState);
}

// Linux XP2 RVA 0x290e950
void SetAllied::FromVariants(const ::Data::TypedVariantMap & fields) {
    Instance::FromVariants(fields);
    if (const auto* state = fields.FindVariant(0x0a653b30u))
        m_bState = static_cast<bool>(*state);
}

// Linux XP2 RVA 0x290e900
SetAllied::SetAllied(Types::Type eType)
    : Instance(eType), m_bState(false) {}

// Linux XP2 RVA 0x290e990
void SetAllied::Process() {}

} // namespace GameCore::Diplomacy::Action
