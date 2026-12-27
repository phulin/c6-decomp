#pragma once

#include "Libraries.hpp"

class FAutoVariableBase;

#include "fastdelegate/FastDelegate1.hpp"

using desyncCallbackFunction = fastdelegate::FastDelegate1<FAutoVariableBase *, void>;
