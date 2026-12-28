#pragma once
#include "GameCore/Exports/WorldBuilder.hpp"
#include "GameCore/WorldBuilder/SerializationDatabase.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Exports/Context.hpp"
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
