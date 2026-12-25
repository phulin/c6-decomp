#include "Trace.hpp"

#include "GameCore/Random.hpp"

#include <mutex>
#include <thread>

std::FILE* g_trace;

extern "C" {
unsigned short __real__ZN8GameCore6Random3GetEtPKc(GameCore::Random* random, unsigned short bound, const char* label);

unsigned short __wrap__ZN8GameCore6Random3GetEtPKc(GameCore::Random* random, unsigned short bound, const char* label) {
    static const std::thread::id mainThread = std::this_thread::get_id();
    static std::mutex mutex;
    const unsigned short result = __real__ZN8GameCore6Random3GetEtPKc(random, bound, label);
    if (g_trace) {
        // The seed and call count follow the vtable pointer in Random.
        const auto* state = reinterpret_cast<const unsigned*>(random);
        std::lock_guard<std::mutex> lock(mutex);
        std::fprintf(g_trace, "random %u %u %u %u %s%s\n", state[2], state[3], bound, result, label ? label : "",
                     std::this_thread::get_id() == mainThread ? "" : " (another thread)");
    }
    return result;
}
}
