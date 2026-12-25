#include "AutoVariableString.hpp"
#include "GameCore/City/BuildQueueType.hpp"

namespace GameCore::City {

// Linux XP2 RVA 0x28607e0
AutoVariableString BuildQueueType::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("size=%i", GetSize());
    return text;
}

} // namespace GameCore::City
