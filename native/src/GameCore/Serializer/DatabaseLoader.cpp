#include "GameCore/Serializer/DatabaseLoader.hpp"
#include "GameCore/UTF8TextReader.inl"

namespace GameCore::Serializer {

// Linux XP2 RVA 0x2d32300
DatabaseLoader::DatabaseLoader(::Database::IDatabaseConnection1 & connection,
                               ::Platform::Allocator & textAllocator)
    : m_Connection(connection), m_QueryCache(connection), m_XMLSerializer(connection, true),
      m_TextReader(textAllocator) {}

} // namespace GameCore::Serializer
