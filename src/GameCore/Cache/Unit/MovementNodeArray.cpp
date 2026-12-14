#include "GameCore/Cache/Unit/MovementNodeArray.hpp"

namespace GameCore::Cache::Unit {

// Linux XP2 RVA 0x27b3a90
MovementNodeArray::MovementNodeArray() = default;

// Linux XP2 RVA 0x2805f20
const MovementNode* MovementNodeArray::GetTurnDest(int iTurn) const {
    for (auto i = static_cast<unsigned int>(size()); i > 0; --i) {
        if (at(i - 1).data2 == iTurn && (i == 1 || at(i - 2).data2 > iTurn)) {
            return &at(i - 1);
        }
    }
    return nullptr;
}

} // namespace GameCore::Cache::Unit
