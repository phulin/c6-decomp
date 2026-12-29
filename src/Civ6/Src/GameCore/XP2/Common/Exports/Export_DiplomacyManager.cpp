#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Diplomacy/Session/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_DiplomacyManager.inl"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85560
DiplomacyManager::DiplomacyManager()
    : m_uiRefCount(1) {}

// Linux XP2 RVA 0x2c855f0
void DiplomacyManager::Destroy() {
    DecrementReference();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85540
void DiplomacyManager::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c85550
void * DiplomacyManager::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}

// Linux XP2 RVA 0x2c85590
void * DiplomacyManager::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == Interfaces::ICvUnknown::GetInterfaceId() ||
        guidInterface == Interfaces::IDiplomacyManager1::GetInterfaceId()) {
        IncrementReference();
        return static_cast<Interfaces::IDiplomacyManager1*>(this);
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85670
bool DiplomacyManager::AddCommand(GameCore::Diplomacy::SessionID sessionID, GameCore::Diplomacy::Session::CommandTypes::Type eCommand, GameCore::PlayerTypes eFromPlayer, const ::Data::TypedVariantVectorMap * pkValues) {
    return GameCore::Diplomacy::Manager::AddCommand(sessionID, eCommand, eFromPlayer, pkValues);
}

// Linux XP2 RVA 0x2c85660
bool DiplomacyManager::AddResponse(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, uint uiResponseKey, const ::Data::TypedVariantVectorMap * pkValues) {
    return GameCore::Diplomacy::Manager::AddResponse(sessionID, eFromPlayer, uiResponseKey, pkValues);
}

// Linux XP2 RVA 0x2c85650
bool DiplomacyManager::AddStatement(GameCore::Diplomacy::SessionID sessionID, GameCore::PlayerTypes eFromPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const ::Data::TypedVariantVectorMap * pkValues) {
    return GameCore::Diplomacy::Manager::AddStatement(sessionID, eFromPlayer, eType, pkValues);
}

// Linux XP2 RVA 0x2c85600
const char * DiplomacyManager::GetKeyName(uint uiKey) {
    return GameCore::Diplomacy::Manager::GetKeyName(uiKey);
}

// Linux XP2 RVA 0x2c856b0
bool DiplomacyManager::HasOpenSession(GameCore::PlayerTypes ePlayer, GameCore::PlayerTypes eOtherPlayer) {
    return GameCore::Diplomacy::Manager::HasOpenSession(ePlayer, eOtherPlayer);
}

// Linux XP2 RVA 0x2c856c0
bool DiplomacyManager::HasPendingAction(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) {
    return GameCore::Diplomacy::Manager::HasPendingAction(ePlayer, eDirection);
}

// Linux XP2 RVA 0x2c856d0
bool DiplomacyManager::HasPendingDeal(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) {
    return GameCore::Diplomacy::Manager::HasPendingDeal(ePlayer, eDirection);
}

// Linux XP2 RVA 0x2c856a0
bool DiplomacyManager::HasPendingSessionStatements(GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::DiplomacyDirection eDirection) {
    return GameCore::Diplomacy::Manager::HasPendingSessionStatements(ePlayer, eDirection);
}

// Linux XP2 RVA 0x2c85680
bool DiplomacyManager::RequestSession(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Statement::Types::Type eType, const ::Data::TypedVariantVectorMap * pkValues) {
    return GameCore::Diplomacy::Manager::RequestSession(eFromPlayer, eToPlayer, eType, pkValues);
}

// Linux XP2 RVA 0x2c85690
bool DiplomacyManager::SendAction(GameCore::PlayerTypes eFromPlayer, GameCore::PlayerTypes eToPlayer, GameCore::Diplomacy::Action::Types::Type eType, const ::Data::TypedVariantMap * pkValues) {
    return GameCore::Diplomacy::Manager::SendAction(eFromPlayer, eToPlayer, eType, pkValues);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c85630
bool DiplomacyManager::FindReasonTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::AI::AiReasonTypes::Type eReason, GameCore::IDType eSubReason) {
    return GameCore::Diplomacy::Manager::FindReasonTextKey(pszOutputBuffer, uiOutputLength, pszKey, ePlayer, eReason, eSubReason);
}

// Linux XP2 RVA 0x2c85610
bool DiplomacyManager::FindTextKey(char * pszOutputBuffer, uint uiOutputLength, const char * pszKey, GameCore::PlayerTypes ePlayer, GameCore::Diplomacy::MoodTypes::Type eMood, GameCore::PlayerTypes toPlayer) {
    return GameCore::Diplomacy::Manager::FindTextKey(pszOutputBuffer, uiOutputLength, pszKey, ePlayer, eMood, toPlayer);
}

} // namespace GameCore::Exports
