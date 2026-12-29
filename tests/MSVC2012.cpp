#include "WIP/ASL.Shared/Public/Emu/MSVC/ASL.MSVCXhash2012.h"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_map"
#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

#include <cassert>
#include <vector>

namespace {

// Keys that share a tens digit share a bucket.
struct TensHash {
    std::size_t operator()(int key) const { return static_cast<std::size_t>(key / 10); }
};

using Set = std::MSVC2012::unordered_set<int, TensHash, std::equal_to<int>, std::allocator<int>>;
using Map = std::MSVC2012::unordered_map<int, int, TensHash, std::equal_to<int>,
                                         std::allocator<std::pair<const int, int>>>;

} // namespace

int main() {
    // A colliding key goes in front of its bucket, a new bucket after the rest.
    Set set;
    Map map;
    for (const int key : {10, 20, 11, 21, 12, 11}) {
        set.insert(key);
        map.insert(std::make_pair(key, key));
    }
    const std::vector<int> expected{12, 11, 10, 21, 20};
    assert((std::vector<int>(set.begin(), set.end()) == expected));
    std::vector<int> keys;
    for (auto it = map.begin(); it != map.end(); ++it) keys.push_back(it->first);
    assert(keys == expected);
    for (const int key : expected) assert(set.find(key) != set.end());
    assert(set.find(13) == set.end());
}
