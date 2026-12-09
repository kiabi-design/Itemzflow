/*
 * Minimal IPC Client implementation for Itemzflow daemon
 */

#ifndef IPC_CLIENT_HPP
#define IPC_CLIENT_HPP

#include <stddef.h>
#include <stdint.h>
#include <string>
#include <mutex>

enum class IPC_Commands {
    DEAMON_UPDATE = 1,
    GET_STATUS = 2,
    REFRESH_LIST = 3
};

class IPC_Client {
private:
    IPC_Client() = default;
    ~IPC_Client() = default;

    static IPC_Client* instance;
    static std::mutex instance_mutex;

public:
    // Singleton pattern
    static IPC_Client& getInstance() {
        std::lock_guard<std::mutex> lock(instance_mutex);
        if (instance == nullptr) {
            instance = new IPC_Client();
        }
        return *instance;
    }

    // Delete copy constructor and assignment
    IPC_Client(const IPC_Client&) = delete;
    IPC_Client& operator=(const IPC_Client&) = delete;

    // Send IPC command
    int IPCSendCommand(IPC_Commands cmd, std::string& response) {
        // Stub implementation - in real implementation this would
        // communicate with the daemon via socket/IPC
        (void)cmd;
        response = "OK";
        return 0;
    }

    // Initialize connection
    int Initialize() {
        return 0;
    }

    // Cleanup
    void Shutdown() {
        // Cleanup resources
    }
};

// Static member initialization
IPC_Client* IPC_Client::instance = nullptr;
std::mutex IPC_Client::instance_mutex;

#endif // IPC_CLIENT_HPP