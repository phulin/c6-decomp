#pragma once
#include "GameCore/Exports/WorldBuilder.hpp"
#include "GameCore/WorldBuilder/SerializationDatabase.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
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
