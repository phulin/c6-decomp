#pragma once

#include "Reconstruction/inc/Libraries.hpp"

class FAutoVariableBase;

#include "CivTech/Libs/Types/Types_FastDelegate.h"

using desyncCallbackFunction = fastdelegate::FastDelegate1<FAutoVariableBase *, void>;
