#pragma once
#include "GameCore/Serializer/DatabaseLoader.hpp"
#include "GameCore/UTF8TextReader.inl"
#include "Database/IDatabaseConnection1.hpp"
#include "String/Buffer.inl"
namespace GameCore::Serializer {
inline bool DatabaseLoader::LoadDatabaseSQL(const Types::IOPath* path) {
    if (!m_TextReader.Open(path)) return false;
    return m_Connection.ExecuteMultiple(m_TextReader.GetText(), -1);
}
}
