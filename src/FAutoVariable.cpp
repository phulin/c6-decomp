#include "FAutoArchive.hpp"

// Members unwind in reverse registration order, including a failed owner
// constructor. Some owners also release bindings explicitly before teardown.
void FAutoVariableBase::Release(FAutoArchive& archive, const void* value) noexcept {
    if (!archive.variables.empty() && archive.variables.back().value == value)
        archive.ReleaseLast();
}
