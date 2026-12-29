#include "Civ6/Src/GameCore/Interfaces/GameCore_IUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_WorldBuilder.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IWorldBuilder.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"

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

// Linux XP2 RVA 0x2c94580
WorldBuilder::WorldBuilder(GameCore::WorldBuilder::Manager * pkManager) {
    m_pkManager = pkManager;
    m_uiRefCount = 1;
    if (pkManager && GameCore::Context::Globals::GetEngineUtility()) GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
}

void WorldBuilder::operator delete(void* p) { Context::Free(p); }

::Database::IDatabaseConnection1 * WorldBuilder::CreateSerializationDatabase(const ::Types::IOPath * pszPath) {
    GameCore::WorldBuilder::SerializationDatabase::ErrorCode errorCode;
    return m_pkManager->CreateSerializationDatabase(pszPath, &errorCode);
}

::Database::IDatabaseConnection1 * WorldBuilder::OpenSerializationDatabase(const ::Types::IOPath * pszPath) {
    GameCore::WorldBuilder::SerializationDatabase::ErrorCode errorCode;
    return m_pkManager->OpenSerializationDatabase(pszPath, &errorCode);
}

WorldBuilder::~WorldBuilder() = default;

} // namespace GameCore::Exports
