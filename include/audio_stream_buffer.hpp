// SPDX-License-Identifier: BSL-1.0
#pragma once
#include <cstddef>
namespace stackchan::app {
// Drop only samples already copied into the independent internal speaker ring.
// Retain the small tail needed by mouth-envelope sampling. Pending timestamps
// retain their identity by rebasing their unplayed chunk-end offsets.
template<class Samples,class Pending>
std::size_t prune_played_audio(Samples& samples,std::size_t& cursor,Pending& pending,std::size_t keep) {
    if (cursor<=keep) return 0;
    const auto drop=cursor-keep;
    samples.erase(samples.begin(),samples.begin()+drop);
    cursor-=drop;
    for (auto& p:pending) p.end_sample_offset-=drop;
    return drop;
}
}
