#pragma once
#include "GameCore/City/SimpleScoring.hpp"
#include "GameCore/City/SimpleScoring.inl"
namespace GameCore::City {
inline GameCore::City::SimpleScoring SimpleScoring::operator+(
    const GameCore::City::SimpleScoring& rhs) const {
    SimpleScoring newScore;
    newScore.NumFood = NumFood + rhs.NumFood;
    newScore.NumDesiredYields = NumDesiredYields + rhs.NumDesiredYields;
    newScore.NumOtherYields = NumOtherYields + rhs.NumOtherYields;
    return newScore;
}
}
namespace GameCore::City {
inline bool SimpleScoring::operator>(const GameCore::City::SimpleScoring& rhs) const {
    if (NumDesiredYields != rhs.NumDesiredYields)
        return NumDesiredYields > rhs.NumDesiredYields;
    return NumOtherYields > rhs.NumOtherYields;
}
}
