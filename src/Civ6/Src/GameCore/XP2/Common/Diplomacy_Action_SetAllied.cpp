#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetAllied.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

static constexpr const char* kSourceFile = C6_GAME_FILE(R"(XP2\Common\Diplomacy_Action_SetAllied.cpp)", "XP2/Common/Diplomacy_Action_SetAllied.cpp");

#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"

namespace GameCore::Diplomacy::Action {

// Linux XP2 RVA 0x290e9a0
bool SetAllied::IsValid() const { return true; }

// Linux XP2 RVA 0x290e9b0
Instance* SetAllied::Create(Types::Type eStatementTypeID) {
    return new (Platform::GetMemBlockType(),
        kSourceFile,
        99, 51, 0) SetAllied(eStatementTypeID);
}

// Linux XP2 RVA 0x290ea20
SetAllied* SetAllied::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, bool bState) {
    auto* action = new (Platform::GetMemBlockType(),
        kSourceFile,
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
