#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace hks {

using HksGcCost = int;

} // namespace hks

namespace hks {

struct HksGcWeights {
    hks::HksGcCost m_removeString;
    hks::HksGcCost m_finalizeUserdataNoMM;
    hks::HksGcCost m_finalizeUserdataGcMM;
    hks::HksGcCost m_cleanCoroutine;
    hks::HksGcCost m_removeWeak;
    hks::HksGcCost m_markObject;
    hks::HksGcCost m_traverseString;
    hks::HksGcCost m_traverseUserdata;
    hks::HksGcCost m_traverseCoroutine;
    hks::HksGcCost m_traverseWeakTable;
    hks::HksGcCost m_freeChunk;
    hks::HksGcCost m_sweepTraverse;
    void initialize();
    hks::HksGcCost calculateScale();
};

} // namespace hks
