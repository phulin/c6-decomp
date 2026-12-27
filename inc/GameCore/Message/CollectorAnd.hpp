#pragma once

#include "Libraries.hpp"

#include "CollectorResult.hpp"

namespace GameCore::Message {

template<class TResult>
struct CollectorAnd {
    using CollectorResult = TResult;
private:
    CollectorResult m_result;
public:
    CollectorAnd();
    TResult operator()(TResult);
    CollectorResult Result();
};

} // namespace GameCore::Message
