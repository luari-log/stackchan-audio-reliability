// SPDX-License-Identifier: BSL-1.0
#include "audio_stream_buffer.hpp"
#include "reply_wait.hpp"

#include <cassert>
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    using namespace stackchan::app;
    struct Marker { std::size_t end_sample_offset; };
    std::vector<int> samples{10, 20, 30, 40, 50, 60};
    std::vector<Marker> pending{{5}, {6}};
    std::size_t cursor = 4;
    assert(prune_played_audio(samples, cursor, pending, 2) == 2);
    assert((samples == std::vector<int>{30, 40, 50, 60}));
    assert(cursor == 2);
    assert(pending[0].end_sample_offset == 3 && pending[1].end_sample_offset == 4);
    assert(prune_played_audio(samples, cursor, pending, 2) == 0);

    ReplyWait wait;
    wait.model_progress(10);
    wait.model_progress(40);
    assert(!wait.recognized() && !wait.expired(109, 100) && wait.expired(110, 100));
    wait.progress(UINT32_MAX - 10);
    assert(wait.recognized() && !wait.expired(8, 20) && wait.expired(9, 20));
    wait.clear();
    assert(!wait.idle_due(15000, 0, true) && wait.idle_due(15000, 0, false));
    assert(spoken_characters("a b") == 2 && listening_budget_ms(2) == 21000);

    EmptyReplyRetry retry;
    assert(retry.schedule(100) && retry.schedule(130));
    assert(!retry.due(5099, true) && !retry.due(5100, false) && retry.due(5100, true));
    assert(retry.take_once() && !retry.take_once() && !retry.schedule(5200));
    retry.reset();
    assert(retry.schedule(100));
    retry.new_transcript(110);
    assert(!retry.due(5100, true));
    assert(retry.schedule(5200));
    retry.response_content();
    assert(retry.has_response_content() && !retry.due(10200, true) && !retry.schedule(10300));
    std::cout << "All audio reliability checks passed.\n";
}
