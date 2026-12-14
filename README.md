# Stack-chan Audio Reliability

Two small C++ helpers extracted from a Stack-chan firmware customization based on [ciniml/stackchan-idf](https://github.com/ciniml/stackchan-idf), with host tests that do not require the robot.

- `audio_stream_buffer.hpp`: discards audio already handed to the playback ring while keeping a short tail for mouth animation and adjusting pending playback markers. The caller supplies a valid playback cursor and markers for unplayed chunks.
- `reply_wait.hpp`: tracks response and idle deadlines, and permits one retry after an empty response if no fresh input or reply content supersedes it.

## Run the tests

Requirements: a C++17 compiler. From the repository root:

```sh
mkdir -p build
c++ -std=c++17 -Wall -Wextra -Werror -Iinclude tests/audio_reliability_test.cpp -o build/audio_reliability_test
./build/audio_reliability_test
```

These tests exercise the helper logic on a host computer. They do not validate on-device audio output, networking, or a firmware build. This repository is a standalone source excerpt, not a flashable firmware.

## License

Boost Software License 1.0 ([LICENSE](LICENSE)). Original source notices are preserved. This is an independent excerpt, not an official Stack-chan release.
