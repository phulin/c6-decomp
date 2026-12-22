#include "GameEffects/ArgumentDefinition.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x23f8720
OStream& operator<<(OStream& saveTo, const GameEffects::ArgumentDefinition& readFrom) {
    GameEffects::ArgumentString version = "a";
    saveTo << version;
    saveTo << readFrom.Name;
    saveTo << readFrom.Value;
    saveTo << readFrom.Function;
    saveTo << readFrom.Extra;
    saveTo << readFrom.SecondExtra;
    return saveTo;
}

// Linux XP2 RVA 0x23f87e0
IStream& operator>>(IStream& loadFrom, GameEffects::ArgumentDefinition& writeTo) {
    GameEffects::ArgumentString charVersion;
    loadFrom >> charVersion;

    int version;
    if (charVersion.length() == 1) {
        version = charVersion.at(0) - 'a' + 1;
        loadFrom >> writeTo.Name;
    } else {
        version = 0;
        writeTo.Name = charVersion;
    }

    loadFrom >> writeTo.Value;
    loadFrom >> writeTo.Function;
    loadFrom >> writeTo.Extra;
    if (version > 0) {
        loadFrom >> writeTo.SecondExtra;
    }
    return loadFrom;
}

} // namespace Serialization
