#include "GameCore/CivicTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a8a7e0
// Linux XP2 RVA 0x2b8f680
template<class T>
OStream& operator<<(OStream& stream, const GameCore::Utilities::Queue<T, 4>& queue) {
    stream << queue.GetSize();
    for (auto it = queue.Begin(); it != queue.End(); ++it) stream << *it;
    return stream;
}

// Linux XP2 RVA 0x2a8a770
// Linux XP2 RVA 0x2b8f610
template<class T>
IStream& operator>>(IStream& stream, GameCore::Utilities::Queue<T, 4>& queue) {
    queue.Clear();
    unsigned count = 0;
    stream >> count;
    for (unsigned i = 0; i < count; ++i) {
        T item;
        stream >> item;
        queue.PushBack(item);
    }
    return stream;
}

template OStream& operator<<(OStream&, const GameCore::Utilities::Queue<GameCore::CivicTypes, 4>&);
template IStream& operator>>(IStream&, GameCore::Utilities::Queue<GameCore::CivicTypes, 4>&);
template OStream& operator<<(OStream&, const GameCore::Utilities::Queue<GameCore::TechTypes, 4>&);
template IStream& operator>>(IStream&, GameCore::Utilities::Queue<GameCore::TechTypes, 4>&);

} // namespace Serialization
