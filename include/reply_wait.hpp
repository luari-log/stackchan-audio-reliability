// SPDX-License-Identifier: BSL-1.0
#pragma once
#include <cstdint>
#include <string_view>
namespace stackchan::app {
inline std::uint32_t spoken_characters(std::string_view text){
    std::uint32_t count=0;
    for(unsigned char c:text)if(c>32&&c!=127&&(c&192)!=128)++count;
    return count;
}
inline std::uint32_t listening_budget_ms(std::uint32_t characters){return 15000+characters*3000;}
inline bool awaiting_tool_response(bool pending,bool has_audio){return pending&&!has_audio;}
class ReplyWait {
public:
    static constexpr std::uint32_t idle_ms=15000, response_ms=45000;
    void progress(std::uint32_t now) { pending_=true; recognized_=true; since_=now; }
    void model_progress(std::uint32_t now) { if (!pending_) since_=now; pending_=true; }
    void clear() { pending_=false; recognized_=false; }
    bool pending() const { return pending_; }
    bool recognized() const { return recognized_; }
    bool expired(std::uint32_t now,std::uint32_t budget=response_ms) const { return pending_ && now-since_>=budget; }
    bool idle_due(std::uint32_t now,std::uint32_t last_voice,bool speaking,std::uint32_t budget=idle_ms) const {
        return !pending_ && !speaking && now-last_voice>=budget;
    }
private:
    bool pending_{false},recognized_{false};
    std::uint32_t since_{0};
};
// Empty completion can precede a delayed real model turn. Give it a grace
// period and allow only one automatic retry until audio succeeds or the user
// explicitly starts a new conversation. Background noise never resets this.
class EmptyReplyRetry {
public:
    void reset() { pending_=false;used_=false;answered_=false; }
    bool schedule(std::uint32_t now) {
        if (used_ || answered_) return false;
        if (!pending_) { pending_=true;since_=now; }
        return true;
    }
    void response_started() { pending_=false; }
    bool has_response_content() const { return answered_; }
    void response_content() { pending_=false;answered_=true; }
    void new_transcript(std::uint32_t last_voice) {
        if (pending_ && static_cast<std::int32_t>(last_voice-since_)>0) pending_=false;
    }
    bool due(std::uint32_t now,bool quiet_enough) const { return pending_ && !answered_ && quiet_enough && now-since_>=5000; }
    void take() { pending_=false;used_=true; }
    bool take_once(){if(used_||answered_)return false;take();return true;}
private:
    bool pending_{false},used_{false},answered_{false};
    std::uint32_t since_{0};
};
}
