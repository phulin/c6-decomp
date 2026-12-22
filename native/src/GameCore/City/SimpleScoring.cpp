#include "GameCore/City/SimpleScoring.inl"
#include "GameCore/City/SimpleScoring.hpp"
#include "GameCore/Definitions/GetYieldDefinitions.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/Vector.hpp"

namespace GameCore {
extern YieldTypes YIELD_FOOD;
extern YieldTypes YIELD_GOLD;
}

namespace GameCore::City {

// Linux XP2 RVA 0x286fb70
GameCore::City::SimpleScoring SimpleScoring::operator+(
    const GameCore::City::SimpleScoring& rhs) const {
    SimpleScoring newScore;
    newScore.NumFood = NumFood + rhs.NumFood;
    newScore.NumDesiredYields = NumDesiredYields + rhs.NumDesiredYields;
    newScore.NumOtherYields = NumOtherYields + rhs.NumOtherYields;
    return newScore;
}

// Linux XP2 RVA 0x286fbb0
bool SimpleScoring::operator>(const GameCore::City::SimpleScoring& rhs) const {
    if (NumDesiredYields != rhs.NumDesiredYields)
        return NumDesiredYields > rhs.NumDesiredYields;
    return NumOtherYields > rhs.NumOtherYields;
}

// Linux XP2 RVA 0x286fbd0
void SimpleScoring::Initialize(
    const GameCore::Map::Plot::Instance* plot,
    const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& favoredYields,
    const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>& disfavoredYields) {
    Plot = plot;
    const auto& yields = GameCore::Definitions::GetYieldDefinitions();
    for (const auto* yieldDef : yields) {
        const auto yieldType = static_cast<GameCore::YieldTypes>(yieldDef->GetCollectionIndex());
        const int numYields = plot->GetYield(yieldType, static_cast<GameCore::PlayerTypes>(-1), false);
        if (yieldType == GameCore::YIELD_FOOD) NumFood += numYields;
        const auto yieldIndex = static_cast<std::size_t>(static_cast<int>(yieldType));
        if (!disfavoredYields[yieldIndex]) {
            const int weightedYields = numYields << (yieldType != GameCore::YIELD_GOLD);
            if (favoredYields[yieldIndex])
                NumDesiredYields += weightedYields;
            else
                NumOtherYields += weightedYields;
        }
    }
}

} // namespace GameCore::City
