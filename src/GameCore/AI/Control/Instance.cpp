#include "GameCore/AI/Control/Instance.hpp"
#include "Serialization/MessageStream.hpp"
#include "Serialization/TradeGraphStream.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201ce00
void Instance::Write(Serialization::OStream& stream) const {
    using Simulation::MessageStream::Write;
    Write(stream.bytes, 2u);
    Write(stream.bytes, id);
    Write(stream.bytes, run_priority);
    Write(stream.bytes, recruit_priority);
}

// Linux XP2 RVA 0x201ce70
void Instance::Read(Serialization::IStream& stream) {
    using Simulation::MessageStream::Read;
    unsigned version;
    Read(stream.bytes, version);
    if (version != 2) throw std::invalid_argument("unsupported XP2 controller version");
    Read(stream.bytes, id);
    Read(stream.bytes, run_priority);
    Read(stream.bytes, recruit_priority);
}

} // namespace GameCore::AI::Control
