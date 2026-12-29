#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "auto/GameCore/Exports/WorldBuilder.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "auto/Types/Functions.inl"
#include "auto/GameCore/Interfaces/ICvUnknown.inl"
#include "GameCore/Interfaces/ICvUnknown.hpp"
#include "GameCore/Interfaces/IWorldBuilder1.hpp"
#include "GameCore/WorldBuilder/SerializationDatabase.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Exports/WorldBuilder.hpp"
#include "au/GameCore/Exports/WorldBuilder.cpp.h"

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94730
void WorldBuilder::CloseSerializationDatabase() {
    m_pkManager->CloseSerializationDatabase();
}

// Linux XP2 RVA 0x2c94690
bool WorldBuilder::IsActive() const {
    return m_pkManager->IsActive();
}

// Linux XP2 RVA 0x2c946b0
bool WorldBuilder::IsGenerating() const {
    return m_pkManager->IsGenerating();
}

// Linux XP2 RVA 0x2c946a0
bool WorldBuilder::IsUnserializing() const {
    return m_pkManager->IsUnserializing();
}

// Linux XP2 RVA 0x2c94700
bool WorldBuilder::ReadFromSerializationDatabase() {
    return m_pkManager->ReadFromSerializationDatabase();
}

// Linux XP2 RVA 0x2c94710
bool WorldBuilder::WriteToSerializationDatabase() {
    m_pkManager->PreSave();
    return m_pkManager->WriteToSerializationDatabase();
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

} // namespace GameCore::Exports

namespace GameCore::Exports {





} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94680
void WorldBuilder::Destroy() {
    DecrementReference();
}

// Linux XP2 RVA 0x2c94620
void * WorldBuilder::QueryInterface(::Types::GUID guidInterface) {
    if (guidInterface == GameCore::Interfaces::ICvUnknown::GetInterfaceId() || guidInterface == GameCore::Interfaces::IWorldBuilder1::GetInterfaceId()) {
        IncrementReference();
        return this;
    }
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c94780
unsigned int WorldBuilder::IncrementReference() {
    m_uiRefCount = m_uiRefCount + 1;
    return m_uiRefCount + 1;
}

// Linux XP2 RVA 0x2c94580
WorldBuilder::WorldBuilder(GameCore::WorldBuilder::Manager * pkManager) {
    m_pkManager = pkManager;
    m_uiRefCount = 1;
    if (pkManager && GameCore::Context::Globals::GetEngineUtility()) GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
}

} // namespace GameCore::Exports
