#include "GameCore/Unit/MovementNodeArray.hpp"

namespace GameCore::Unit {

// Linux XP2 RVA 0x26aec30
const MovementNode* MovementNodeArray::GetTurnDest(int iTurn) const {
    for (auto i = static_cast<unsigned int>(size()); i > 0; --i) {
        if (at(i - 1).result.data2 == iTurn && (i == 1 || at(i - 2).result.data2 > iTurn)) {
            return &at(i - 1);
        }
    }
    return nullptr;
}

// Linux XP2 RVA 0x2ce59b0
MovementNodeArray::MovementNodeArray() = default;

} // namespace GameCore::Unit
