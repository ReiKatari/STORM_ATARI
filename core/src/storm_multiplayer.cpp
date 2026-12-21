#include "storm_multiplayer.hpp"
#include <cstdio>
#include <cstring>

namespace storm {

int MultiplayerManager::start(int platform, const char* game_title,
                              int mode, const char* host_ip, int port, int /*clock_port*/, const char* room_name) {
    std::lock_guard<std::mutex> lock(mu_);
    platform_ = platform;
    port_ = (port > 0) ? port : 54320;
    room_name_ = room_name ? room_name : "STORM ATARI Room";
    game_title_ = game_title ? game_title : "";
    peer_info_ = host_ip ? host_ip : "";
    mode_.store(mode, std::memory_order_release);

    if (mode == STORM_LINK_LOCAL_LOOPBACK) {
        connected_.store(1, std::memory_order_release);
        player_id_.store(0, std::memory_order_release);
        player_count_.store(2, std::memory_order_release);
        status_text_ = "Local 2P Ready";
        return 0;
    }
    if (mode == STORM_LINK_LAN_HOST || mode == STORM_LINK_LAN_CLIENT) {
        connected_.store(1, std::memory_order_release);
        player_id_.store(mode == STORM_LINK_LAN_HOST ? 0 : 1, std::memory_order_release);
        player_count_.store(mode == STORM_LINK_LAN_HOST ? 1 : 2, std::memory_order_release);
        status_text_ = mode == STORM_LINK_LAN_HOST ? "LAN Host Active" : "LAN Client Ready";
        return 0;
    }
    connected_.store(0, std::memory_order_release);
    player_count_.store(1, std::memory_order_release);
    status_text_ = "Idle";
    return 0;
}

void MultiplayerManager::stop() {
    std::lock_guard<std::mutex> lock(mu_);
    mode_.store(STORM_LINK_NONE, std::memory_order_release);
    connected_.store(0, std::memory_order_release);
    player_count_.store(1, std::memory_order_release);
    ping_ms_.store(0, std::memory_order_release);
    status_text_ = "Idle";
}

void MultiplayerManager::tick_frame() {}

void MultiplayerManager::get_status(StormAtariLinkStatus* out_status) const {
    if (!out_status) return;
    std::memset(out_status, 0, sizeof(*out_status));
    std::lock_guard<std::mutex> lock(mu_);
    out_status->mode = mode_.load(std::memory_order_acquire);
    out_status->connected = connected_.load(std::memory_order_acquire);
    out_status->player_id = player_id_.load(std::memory_order_acquire);
    out_status->player_count = player_count_.load(std::memory_order_acquire);
    out_status->ping_ms = ping_ms_.load(std::memory_order_acquire);
    out_status->port = port_;
    std::snprintf(out_status->room_name, sizeof(out_status->room_name), "%s", room_name_.c_str());
    std::snprintf(out_status->peer_info, sizeof(out_status->peer_info), "%s", peer_info_.c_str());
    std::snprintf(out_status->status_text, sizeof(out_status->status_text), "%s", status_text_.c_str());
}

int MultiplayerManager::discover_lan_rooms(StormAtariLanRoom* out_rooms, int max_rooms, int /*timeout_ms*/) {
    (void)out_rooms;
    (void)max_rooms;
    return 0;
}

} // namespace storm
