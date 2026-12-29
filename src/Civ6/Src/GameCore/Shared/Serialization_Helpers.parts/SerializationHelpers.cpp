#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "au/SerializationHelpers.cpp.h"

// Linux XP2 RVA 0x2d4e340
::Serialization::OStream& operator<<(::Serialization::OStream& saveTo, const GameAttribute& readFrom) {
    readFrom.save(saveTo);
    return saveTo;
}

// Linux XP2 RVA 0x2d4e360
::Serialization::IStream& operator>>(::Serialization::IStream& loadFrom, GameAttribute& writeTo) {
    writeTo.load(loadFrom);
    return loadFrom;
}

// Linux XP2 RVA 0x2d4e380
::Serialization::OStream& operator<<(::Serialization::OStream& saveTo, const TrackedValue& readFrom) {
    readFrom.save(saveTo);
    return saveTo;
}

// Linux XP2 RVA 0x2d4e3a0
::Serialization::IStream& operator>>(::Serialization::IStream& loadFrom, TrackedValue& writeTo) {
    writeTo.load(loadFrom);
    return loadFrom;
}
