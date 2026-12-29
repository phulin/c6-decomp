#pragma once
#include "Civ6/Src/GameCore/Shared/DatabaseLoader.h"
#include "Civ6/Src/GameCore/Shared/TempReaders.parts/UTF8TextReader.inl"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/src/String/Buffer.inl"
namespace GameCore::Serializer {
inline bool DatabaseLoader::LoadDatabaseSQL(const ::Types::IOPath* path) {
    if (!m_TextReader.Open(path)) return false;
    return m_Connection.ExecuteMultiple(m_TextReader.GetText(), -1);
}
}
