#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_WorldBuilder.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_SerializationDatabase.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Exports/Export_Context.h"
namespace GameCore::Exports {
inline void WorldBuilder::operator delete(void* p) { Context::Free(p); }
}
namespace GameCore::Exports {
inline ::Database::IDatabaseConnection1 * WorldBuilder::CreateSerializationDatabase(const ::Types::IOPath * pszPath) {
    GameCore::WorldBuilder::SerializationDatabase::ErrorCode errorCode;
    return m_pkManager->CreateSerializationDatabase(pszPath, &errorCode);
}
}
namespace GameCore::Exports {
inline ::Database::IDatabaseConnection1 * WorldBuilder::OpenSerializationDatabase(const ::Types::IOPath * pszPath) {
    GameCore::WorldBuilder::SerializationDatabase::ErrorCode errorCode;
    return m_pkManager->OpenSerializationDatabase(pszPath, &errorCode);
}
}
namespace GameCore::Exports {
inline unsigned int WorldBuilder::DecrementReference() {
    if (m_uiRefCount == 1) {
        delete this;
        return 0;
    }
    return --m_uiRefCount;
}
}
namespace GameCore::Exports {
inline WorldBuilder::~WorldBuilder() = default;
}
