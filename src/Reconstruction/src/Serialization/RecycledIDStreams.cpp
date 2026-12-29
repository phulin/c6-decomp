#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDStreams.inl"
#include "au/Serialization/RecycledIDStreams.cpp.h"

namespace Serialization {

template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::City::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::City::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::District::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::District::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::Formation::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::Formation::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::Governor::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::Governor::Instance, 8, 16>&);
template OStream& operator<<(OStream&, const RecycledIDContainer<GameCore::Unit::Instance, 8, 16>&);
template IStream& operator>>(IStream&, RecycledIDContainer<GameCore::Unit::Instance, 8, 16>&);

} // namespace Serialization
