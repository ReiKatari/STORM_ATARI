#ifndef STORM_MULTIPLAYER_HPP
#define STORM_MULTIPLAYER_HPP

#include "storm_atari_core.h"

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>

namespace storm {

class MultiplayerManager {
public:
    MultiplayerManager() = default;
    ~MultiplayerManager() = default;

    int start(int platform, const char* game_title,
              int mode, const char* host_ip, int port, int clock_port, const char* room_name);
    void stop();
    void tick_frame();
    void get_status(StormAtariLinkStatus* out_status) const;
    static int discover_lan_rooms(StormAtariLanRoom* out_rooms, int max_rooms, int timeout_ms);
    int active_mode() const { return mode_.load(std::memory_order_acquire); }

private:
    mutable std::mutex mu_;
    std::atomic<int> mode_{STORM_LINK_NONE};
    std::atomic<int> connected_{0};
    std::atomic<int> player_id_{0};
    std::atomic<int> player_count_{1};
    std::atomic<int> ping_ms_{0};
    int platform_ = STORM_PLATFORM_NONE;
    int port_ = 54320;
    std::string room_name_;
    std::string game_title_;
    std::string peer_info_;
    std::string status_text_;
};

} // namespace storm

#endif // STORM_MULTIPLAYER_HPP
